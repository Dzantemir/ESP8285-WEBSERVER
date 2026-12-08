/*
 * SPDX-FileCopyrightText: 2020-2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdint.h>
#include <esp_log.h>
#include <esp_err.h>
#include <mbedtls/sha1.h>
#include <mbedtls/base64.h>

#include <esp_http_server.h>
#include "esp_httpd_priv.h"
#include "freertos/event_groups.h"
#include "sdkconfig.h"

#ifdef CONFIG_HTTPD_WS_SUPPORT

#define WS_SEND_OK                      (1 << 0)
#define WS_SEND_FAILED                  (1 << 1)

#define SEC_WEBSOCKET_VERSION_HDR_MAX_LEN   255
#define SEC_WEBSOCKET_KEY_HDR_MAX_LEN       255
#define SEC_WEBSOCKET_VERSION               "13"

/*
 * Bit masks for WebSocket frames.
 * Please refer to RFC6455 Section 5.2 for more details.
 */
#define HTTPD_WS_CONTINUE               0x00U
#define HTTPD_WS_FIN_BIT                0x80U
#define HTTPD_WS_RSV1_BIT               0x40U
#define HTTPD_WS_RSV2_BIT               0x20U
#define HTTPD_WS_RSV3_BIT               0x10U
#define HTTPD_WS_OPCODE_BITS            0x0fU
#define HTTPD_WS_MASK_BIT               0x80U
#define HTTPD_WS_LENGTH_BITS            0x7fU

/* RFC 6455 §5.5: a control frame payload is at most 125 bytes, so a CLOSE
 * reason gets whatever is left after the 2-byte status code. */
#define HTTPD_WS_CONTROL_PAYLOAD_MAX    125U
#define HTTPD_WS_CLOSE_REASON_MAX       (HTTPD_WS_CONTROL_PAYLOAD_MAX - 2U)

/* RFC 6455 §7.4 close status codes used for protocol-error Close frames */
#define HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR 1002U
#define HTTPD_WS_CLOSE_CODE_INVALID_UTF8   1007U
#define HTTPD_WS_CLOSE_CODE_TOO_BIG        1009U

/*
 * The magic GUID string used for handshake.
 * Please refer to RFC6455 Section 1.3 for more details.
 */
static const char ws_magic_uuid[] = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";

/*
 * We reuse ws_handshake_detect as an internal per-request flag:
 * "WebSocket frame header has already been read".
 *
 * ws_handshake_detect is used during HTTP upgrade detection, but after
 * the handshake is done it is no longer needed for normal WS frame processing
 * and init_req_aux() resets it to false on each httpd_req_new().
 */
#define HTTPD_WS_HDR_READ_FLAG(aux)     ((aux)->ws_handshake_detect)

typedef struct {
    httpd_ws_frame_t frame;
    httpd_handle_t handle;
    int socket;
    transfer_complete_cb callback;
    void *arg;
    bool blocking;
    EventGroupHandle_t transfer_done;
} async_transfer_t;

static const char *TAG = "httpd_ws";

static esp_err_t httpd_ws_send_all_req(httpd_req_t *req, const char *buf, size_t len)
{
    while (len > 0) {
        int ret = httpd_send(req, buf, len);
        if (ret <= 0) {
            ESP_LOGW(TAG, LOG_FMT("Failed to send all WS handshake bytes"));
            return ESP_FAIL;
        }

        if ((size_t)ret > len) {
            ESP_LOGE(TAG, LOG_FMT("httpd_send returned more bytes than requested"));
            return ESP_FAIL;
        }

        buf += ret;
        len -= ret;
    }

    return ESP_OK;
}

static esp_err_t httpd_ws_send_all_fn(httpd_send_func_t fn,
                                      httpd_handle_t hd,
                                      int fd,
                                      const char *buf,
                                      size_t len)
{
    if (fn == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    while (len > 0) {
        int ret = fn(hd, fd, buf, len, 0);
        if (ret <= 0) {
            return ESP_FAIL;
        }

        if ((size_t)ret > len) {
            ESP_LOGE(TAG, LOG_FMT("send_fn returned more bytes than requested"));
            return ESP_FAIL;
        }

        buf += ret;
        len -= ret;
    }

    return ESP_OK;
}

/**
 * @brief Checks if any subprotocols from the comma separated list matches the supported one
 *
 * @param supported_subprotocol[in] The subprotocol supported by the URI
 * @param subprotocol[in]           A comma separated list of subprotocols requested
 * @param buf_len                   Length of the buffer
 * @return true                     Found a matching subprotocol
 * @return false                    No match
 */
static bool httpd_ws_get_response_subprotocol(const char *supported_subprotocol,
                                              char *subprotocol,
                                              size_t buf_len)
{
    /* Request didn't contain any subprotocols */
    if (subprotocol == NULL || strnlen(subprotocol, buf_len) == 0) {
        return false;
    }

    if (supported_subprotocol == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Client requested subprotocol, but URI does not support any"));
        return false;
    }

    char *rest = NULL;
    char *s = strtok_r(subprotocol, ", ", &rest);
    size_t supported_subprotocol_len = strlen(supported_subprotocol);

    while (s != NULL) {
        if (strlen(s) == supported_subprotocol_len &&
            strncmp(s, supported_subprotocol, supported_subprotocol_len) == 0) {
            ESP_LOGD(TAG, LOG_FMT("Requested subprotocol supported: %s"), s);
            return true;
        }

        s = strtok_r(NULL, ", ", &rest);
    }

    ESP_LOGW(TAG, LOG_FMT("Requested subprotocol list not supported, supported subprotocol is %s"),
             supported_subprotocol);

    return false;
}

/*
 * Send an HTTP error response for a rejected WS handshake.
 * Optionally adds a Sec-WebSocket-Version header (RFC 6455 §4.4).
 * Returns ESP_FAIL so callers can write: return httpd_ws_send_handshake_error(...).
 */
static esp_err_t httpd_ws_send_handshake_error(httpd_req_t *req,
                                               const char *status,
                                               const char *message,
                                               const char *supported_version)
{
    if (req == NULL || status == NULL || message == NULL) {
        return ESP_FAIL;
    }

    if (supported_version != NULL) {
        if (httpd_resp_set_hdr(req, "Sec-WebSocket-Version", supported_version) != ESP_OK) {
            ESP_LOGE(TAG, LOG_FMT("Failed to set Sec-WebSocket-Version header"));
            return ESP_FAIL;
        }
    }

    esp_err_t ret = httpd_resp_send_custom_err(req, status, message);
    return (ret == ESP_OK) ? ESP_FAIL : ret;
}

esp_err_t httpd_ws_respond_server_handshake(httpd_req_t *req, const char *supported_subprotocol)
{
    if (!req || !req->aux) {
        ESP_LOGW(TAG, LOG_FMT("Argument is invalid"));
        return ESP_ERR_INVALID_ARG;
    }

    struct httpd_req_aux *req_aux = req->aux;
    if (req_aux->sd == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Invalid socket database pointer"));
        return ESP_ERR_INVALID_ARG;
    }

    /* Reject if handshake was ALREADY performed */
    if (req_aux->sd->ws_handshake_done) {
        ESP_LOGW(TAG, LOG_FMT("State is invalid - Handshake has been performed"));
        return ESP_ERR_INVALID_STATE;
    }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    /* RFC 6455 §4.2.1: Host header MUST be present */
    size_t host_hdr_len = httpd_req_get_hdr_value_len(req, "Host");
    if (host_hdr_len == 0) {
        ESP_LOGW(TAG, LOG_FMT("Host header is not found"));
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Missing Host header",
                                             NULL);
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    /* RFC 6455 §4.2.1: Sec-WebSocket-Version must be present and equal "13" */
    size_t version_hdr_len = httpd_req_get_hdr_value_len(req, "Sec-WebSocket-Version");
    if (version_hdr_len == 0) {
        ESP_LOGW(TAG, LOG_FMT("Sec-WebSocket-Version is not found"));
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Missing Sec-WebSocket-Version header",
                                             NULL);
    }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    if (version_hdr_len > SEC_WEBSOCKET_VERSION_HDR_MAX_LEN) {
        ESP_LOGW(TAG, LOG_FMT("Sec-WebSocket-Version header is too long (%" NEWLIB_NANO_COMPAT_FORMAT ")"),
                 NEWLIB_NANO_COMPAT_CAST(version_hdr_len));
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Invalid Sec-WebSocket-Version header",
                                             NULL);
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    char *version_val = calloc(1, version_hdr_len + 1);
    if (version_val == NULL) {
        ESP_LOGE(TAG, LOG_FMT("Failed to allocate version header buffer"));
        return ESP_FAIL;
    }

    if (httpd_req_get_hdr_value_str(req,
                                    "Sec-WebSocket-Version",
                                    version_val,
                                    version_hdr_len + 1) != ESP_OK) {
        free(version_val);
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Invalid Sec-WebSocket-Version header",
                                             NULL);
    }

    /* WS version must be 13. Please refer to RFC6455 Section 4.1 */
    if (strcasecmp(version_val, SEC_WEBSOCKET_VERSION) != 0) {
        ESP_LOGW(TAG, LOG_FMT("Sec-WebSocket-Version is not \"%s\", it is: %s"),
                 SEC_WEBSOCKET_VERSION, version_val);
        free(version_val);
        return httpd_ws_send_handshake_error(req,
                                             "426 Upgrade Required",
                                             "WebSocket version not supported",
                                             SEC_WEBSOCKET_VERSION);
    }

    free(version_val);

    /* RFC 6455 §4.2.1 / §4.3: Sec-WebSocket-Key must be present */
    size_t sec_key_hdr_len = httpd_req_get_hdr_value_len(req, "Sec-WebSocket-Key");
    if (sec_key_hdr_len == 0) {
        ESP_LOGW(TAG, LOG_FMT("Cannot find client key"));
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Missing Sec-WebSocket-Key header",
                                             NULL);
    }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    if (sec_key_hdr_len > SEC_WEBSOCKET_KEY_HDR_MAX_LEN) {
        ESP_LOGW(TAG, LOG_FMT("Sec-WebSocket-Key header is too long (%" NEWLIB_NANO_COMPAT_FORMAT ")"),
                 NEWLIB_NANO_COMPAT_CAST(sec_key_hdr_len));
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Invalid Sec-WebSocket-Key header",
                                             NULL);
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    char *sec_key_encoded = calloc(1, sec_key_hdr_len + 1);
    if (sec_key_encoded == NULL) {
        ESP_LOGE(TAG, LOG_FMT("Failed to allocate Sec-WebSocket-Key buffer"));
        return ESP_FAIL;
    }

    if (httpd_req_get_hdr_value_str(req,
                                    "Sec-WebSocket-Key",
                                    sec_key_encoded,
                                    sec_key_hdr_len + 1) != ESP_OK) {
        free(sec_key_encoded);
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Invalid Sec-WebSocket-Key header",
                                             NULL);
    }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    /*
     * Strict mode additionally validates that the key is a valid
     * base64-encoded 16-byte nonce.
     */
    unsigned char decoded_key[16] = { 0 };
    size_t decoded_key_len = 0;

    if (mbedtls_base64_decode(decoded_key,
                              sizeof(decoded_key),
                              &decoded_key_len,
                              (const unsigned char *)sec_key_encoded,
                              strlen(sec_key_encoded)) != 0 ||
        decoded_key_len != sizeof(decoded_key)) {
        free(sec_key_encoded);
        ESP_LOGW(TAG, LOG_FMT("Sec-WebSocket-Key is not a valid base64-encoded 16-byte nonce"));
        return httpd_ws_send_handshake_error(req,
                                             "400 Bad Request",
                                             "Invalid Sec-WebSocket-Key header",
                                             NULL);
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    /* Prepare server key (Sec-WebSocket-Accept), concat the string */
    char server_key_encoded[33] = { '\0' };
    unsigned char server_key_hash[20] = { 0 };

    size_t server_raw_text_len = strlen(sec_key_encoded) + sizeof(ws_magic_uuid);
    char *server_raw_text = calloc(1, server_raw_text_len);
    if (server_raw_text == NULL) {
        free(sec_key_encoded);
        ESP_LOGE(TAG, LOG_FMT("Failed to allocate handshake hash input buffer"));
        return ESP_FAIL;
    }

    strcpy(server_raw_text, sec_key_encoded);
    strcat(server_raw_text, ws_magic_uuid);

    ESP_LOGD(TAG, LOG_FMT("Server key before encoding: %s"), server_raw_text);

    free(sec_key_encoded);
    sec_key_encoded = NULL;

    /* Generate SHA-1 hash using mbedtls (ESP8266 compatible) */
    int sha_ret = mbedtls_sha1_ret((const unsigned char *)server_raw_text,
                                   strlen(server_raw_text),
                                   server_key_hash);

    free(server_raw_text);
    server_raw_text = NULL;

    if (sha_ret != 0) {
        ESP_LOGE(TAG, LOG_FMT("Failed to calculate SHA-1 hash (mbedtls error: -0x%04x)"), -sha_ret);
        return ESP_FAIL;
    }

    /* Encode to Base64 */
    size_t encoded_len = 0;
    int b64_ret = mbedtls_base64_encode((unsigned char *)server_key_encoded,
                                        sizeof(server_key_encoded),
                                        &encoded_len,
                                        server_key_hash,
                                        sizeof(server_key_hash));

    if (b64_ret != 0 || encoded_len == 0 || encoded_len >= sizeof(server_key_encoded)) {
        ESP_LOGE(TAG, LOG_FMT("Failed to base64-encode SHA-1 hash"));
        return ESP_FAIL;
    }

    ESP_LOGD(TAG, LOG_FMT("Generated server key: %s"), server_key_encoded);

    char subprotocol[50] = { '\0' };
    esp_err_t sub_ret = httpd_req_get_hdr_value_str(req,
                                                    "Sec-WebSocket-Protocol",
                                                    subprotocol,
                                                    sizeof(subprotocol));

    if (sub_ret == ESP_ERR_HTTPD_RESULT_TRUNC) {
        ESP_LOGW(TAG, "Sec-WebSocket-Protocol length exceeded buffer size of %" NEWLIB_NANO_COMPAT_FORMAT ", was truncated",
                 NEWLIB_NANO_COMPAT_CAST(sizeof(subprotocol)));
    } else if (sub_ret != ESP_OK) {
        subprotocol[0] = '\0';
    }

    /* Prepare the Switching Protocol response */
    char tx_buf[256] = { '\0' };

    int fmt_len = snprintf(tx_buf, sizeof(tx_buf),
                           "HTTP/1.1 101 Switching Protocols\r\n"
                           "Upgrade: websocket\r\n"
                           "Connection: Upgrade\r\n"
                           "Sec-WebSocket-Accept: %s\r\n",
                           server_key_encoded);

    if (fmt_len < 0 || fmt_len >= (int)sizeof(tx_buf)) {
        ESP_LOGW(TAG, LOG_FMT("Failed to prepare Tx buffer"));
        return ESP_FAIL;
    }

    if (httpd_ws_get_response_subprotocol(supported_subprotocol, subprotocol, sizeof(subprotocol))) {
        ESP_LOGD(TAG, LOG_FMT("Adding subprotocol: %s"), supported_subprotocol);

        int remaining = (int)sizeof(tx_buf) - fmt_len;
        if (remaining <= 0) {
            ESP_LOGE(TAG, LOG_FMT("Tx buffer too small for subprotocol"));
            return ESP_FAIL;
        }

        int r = snprintf(tx_buf + fmt_len, remaining,
                         "Sec-WebSocket-Protocol: %s\r\n",
                         supported_subprotocol);

        if (r < 0 || r >= remaining) {
            ESP_LOGE(TAG, LOG_FMT("Error in response generation "
                                  "(snprintf of subprotocol returned %d, remaining buffer: %d)"),
                     r, remaining);
            return ESP_FAIL;
        }

        fmt_len += r;
    }

    int remaining = (int)sizeof(tx_buf) - fmt_len;
    if (remaining <= 0) {
        ESP_LOGE(TAG, LOG_FMT("Tx buffer too small for final CRLF"));
        return ESP_FAIL;
    }

    int r = snprintf(tx_buf + fmt_len, remaining, "\r\n");
    if (r < 0 || r >= remaining) {
        ESP_LOGE(TAG, LOG_FMT("Error in response generation "
                              "(snprintf of header terminal returned %d, remaining buffer: %d)"),
                 r, remaining);
        return ESP_FAIL;
    }

    fmt_len += r;

    /* Send off the response completely */
    if (httpd_ws_send_all_req(req, tx_buf, (size_t)fmt_len) != ESP_OK) {
        ESP_LOGW(TAG, LOG_FMT("Failed to send the response"));
        return ESP_FAIL;
    }

    return ESP_OK;
}

static esp_err_t httpd_ws_check_req(httpd_req_t *req)
{
    if (!req || !req->aux) {
        ESP_LOGW(TAG, LOG_FMT("Argument is null"));
        return ESP_ERR_INVALID_ARG;
    }

    struct httpd_req_aux *req_aux = req->aux;
    if (req_aux->sd == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Invalid socket database pointer"));
        return ESP_ERR_INVALID_ARG;
    }

    /* Reject if handshake was NOT YET performed */
    if (!req_aux->sd->ws_handshake_done) {
        ESP_LOGW(TAG, LOG_FMT("State is invalid - No handshake performed"));
        return ESP_ERR_INVALID_STATE;
    }

    return ESP_OK;
}

/* RFC 6455 §5.5: opcodes 0x8-0xA (CLOSE, PING, PONG) are control frames.
 * Reserved control opcodes 0xB-0xF are rejected earlier in httpd_ws_get_frame_type,
 * so an explicit whitelist is used here instead of a `>= CLOSE` range compare. */
static inline bool httpd_ws_is_control_opcode(httpd_ws_type_t type)
{
    return type == HTTPD_WS_TYPE_CLOSE ||
           type == HTTPD_WS_TYPE_PING  ||
           type == HTTPD_WS_TYPE_PONG;
}

/* Mark the session's pending frame as a CLOSE so the request layer tears the
 * socket down after the current request completes. */
static inline void httpd_ws_mark_closing(struct httpd_req_aux *aux)
{
    aux->ws_final = true;
    aux->ws_type = HTTPD_WS_TYPE_CLOSE;
}

/* Record that this endpoint has put its own CLOSE frame on the wire. Called from
 * the single send path, so an application that replies to a CLOSE itself is
 * tracked as well. */
static inline void httpd_ws_mark_close_sent(struct sock_db *sess, httpd_ws_type_t type)
{
    if (type == HTTPD_WS_TYPE_CLOSE) {
        sess->ws_close_sent = true;
    }
}

/* Send a Close frame with the given status code and mark the session as closing.
 * Always returns ESP_FAIL so callers can write: return httpd_ws_fail_connection(...).
 * RFC 6455 §7.1.7 */
static esp_err_t httpd_ws_fail_connection(httpd_req_t *req, uint16_t close_code)
{
    if (!req || !req->aux) {
        return ESP_FAIL;
    }
    struct httpd_req_aux *aux = req->aux;
    if (!aux->sd) {
        return ESP_FAIL;
    }

    httpd_ws_mark_closing(aux);
    bool close_already_sent = aux->sd->ws_close_sent;
    aux->sd->ws_close = true;

    if (aux->sd->ws_handshake_done && !close_already_sent) {
        uint8_t close_payload[2] = {
            (uint8_t)(close_code >> 8U),
            (uint8_t)(close_code & 0xffU),
        };
        httpd_ws_frame_t close_frame = {
            .final = true,
            .fragmented = false,
            .type = HTTPD_WS_TYPE_CLOSE,
            .payload = close_payload,
            .len = sizeof(close_payload),
        };
        esp_err_t send_ret = httpd_ws_send_frame(req, &close_frame);
        if (send_ret != ESP_OK) {
            ESP_LOGW(TAG, LOG_FMT("Failed to send CLOSE frame with code %u"), close_code);
        }
    }

    return ESP_FAIL;
}

esp_err_t httpd_ws_validate_utf8(const uint8_t *data, size_t len)
{
    if (data == NULL && len != 0) {
        return ESP_ERR_INVALID_ARG;
    }

    size_t idx = 0;
    while (idx < len) {
        uint8_t c = data[idx++];
        if (c <= 0x7F) {
            continue;
        }
        uint8_t trail = 0;
        uint8_t lo = 0x80, hi = 0xBF;
        if (c >= 0xC2 && c <= 0xDF) {
            trail = 1;
        } else if (c == 0xE0) {
            trail = 2;
            lo = 0xA0;
        } else if (c == 0xED) {
            trail = 2;
            hi = 0x9F;
        } else if (c >= 0xE1 && c <= 0xEF) {
            trail = 2;
        } else if (c == 0xF0) {
            trail = 3;
            lo = 0x90;
        } else if (c == 0xF4) {
            trail = 3;
            hi = 0x8F;
        } else if (c >= 0xF1 && c <= 0xF3) {
            trail = 3;
        } else {
            return ESP_ERR_INVALID_ARG;
        }
        for (uint8_t i = 0; i < trail; i++) {
            if (idx >= len || data[idx] < lo || data[idx] > hi) {
                return ESP_ERR_INVALID_ARG;
            }
            idx++;
            lo = 0x80;
            hi = 0xBF;
        }
    }
    return ESP_OK;
}

static bool httpd_ws_is_valid_close_code(uint16_t code)
{
    if (code >= 1000 && code <= 1014 && code != 1004 && code != 1005 && code != 1006) {
        return true;
    }
    return code >= 3000 && code <= 4999;
}

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
/* Validates the payload of a CLOSE frame (RFC 6455 §5.5.1 / §7.4 / §8.1). */
static esp_err_t httpd_ws_validate_close_frame(httpd_req_t *req, const httpd_ws_frame_t *frame)
{
    if (frame->type != HTTPD_WS_TYPE_CLOSE) {
        return ESP_OK;
    }
    /* A one-byte body is never valid. */
    if (frame->len == 1) {
        ESP_LOGE(TAG, LOG_FMT("Invalid CLOSE frame payload length"));
        return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
    }
    if (frame->len >= 2) {
        uint16_t close_code = ((uint16_t)frame->payload[0] << 8U) | frame->payload[1];
        if (!httpd_ws_is_valid_close_code(close_code)) {
            ESP_LOGE(TAG, LOG_FMT("Invalid CLOSE frame code: %u"), close_code);
            return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
        }
        if (frame->len > 2 && httpd_ws_validate_utf8(frame->payload + 2, frame->len - 2) != ESP_OK) {
            ESP_LOGE(TAG, LOG_FMT("Invalid CLOSE frame UTF-8 reason"));
            return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_INVALID_UTF8);
        }
    }
    return ESP_OK;
}
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

static esp_err_t httpd_ws_unmask_payload(uint8_t *payload,
                                         size_t len,
                                         const uint8_t *mask_key,
                                         size_t mask_offset)
{
    if (len < 1 || payload == NULL || mask_key == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Invalid payload provided"));
        return ESP_ERR_INVALID_ARG;
    }

    for (size_t idx = 0; idx < len; idx++) {
        payload[idx] = (payload[idx] ^ mask_key[(idx + mask_offset) % 4]);
    }

    return ESP_OK;
}

/* Short reads inside a frame leave the WS stream desynchronized, so fail the
 * connection per RFC 6455 §7.1.7 to mark the session closing and let the
 * dispatcher tear down the TCP socket cleanly. */
static inline esp_err_t httpd_ws_recv_short_read_fail(httpd_req_t *req)
{
#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
#else
    (void)req;
    return ESP_FAIL;
#endif
}

static esp_err_t httpd_ws_recv_frame_internal(httpd_req_t *req,
                                              httpd_ws_frame_t *frame,
                                              size_t max_len,
                                              bool partial)
{
    esp_err_t ret = httpd_ws_check_req(req);
    if (ret != ESP_OK) {
        return ret;
    }

    struct httpd_req_aux *aux = req->aux;
    if (aux == NULL || aux->sd == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Invalid Aux pointer"));
        return ESP_ERR_INVALID_ARG;
    }

    if (!frame) {
        ESP_LOGW(TAG, LOG_FMT("Frame pointer is invalid"));
        return ESP_ERR_INVALID_ARG;
    }

    /*
     * If frame len is 0 and header-read flag is not set, read frame header now.
     * Otherwise assume header was already obtained by an earlier call.
     */
    if (frame->len == 0 && !HTTPD_WS_HDR_READ_FLAG(aux)) {
        /* Assign the frame info from the previous reading */
        frame->type = aux->ws_type;
        frame->final = aux->ws_final;

        /* Grab the second byte */
        uint8_t second_byte = 0;
        int recv_ret = httpd_recv_with_opt(req,
                                           (char *)&second_byte,
                                           sizeof(second_byte),
                                           HTTPD_RECV_OPT_BLOCKING);

        if (recv_ret != (int)sizeof(second_byte)) {
            ESP_LOGW(TAG, LOG_FMT("Failed to receive the second byte"));
            return httpd_ws_recv_short_read_fail(req);
        }

        /* Parse the second byte. Please refer to RFC6455 Section 5.2 */
        bool masked = (second_byte & HTTPD_WS_MASK_BIT) != 0;
        uint8_t init_len = second_byte & HTTPD_WS_LENGTH_BITS;

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
        /* RFC 6455 §5.5: control frames MUST have payload <= 125 bytes and
         * therefore MUST NOT use the 16- or 64-bit extended length encodings. */
        if (httpd_ws_is_control_opcode(frame->type) && init_len > 125) {
            ESP_LOGE(TAG, LOG_FMT("Invalid control frame length encoding"));
            return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
        }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

        if (init_len < 126) {
            /* Case 1: length is 0-125 */
            frame->len = init_len;
        } else if (init_len == 126) {
            /* Case 2: length is 16 bits */
            uint8_t length_bytes[2] = { 0 };
            recv_ret = httpd_recv_with_opt(req,
                                           (char *)length_bytes,
                                           sizeof(length_bytes),
                                           HTTPD_RECV_OPT_BLOCKING);

            if (recv_ret != (int)sizeof(length_bytes)) {
                ESP_LOGW(TAG, LOG_FMT("Failed to receive 2 bytes length"));
                return httpd_ws_recv_short_read_fail(req);
            }

            uint16_t len16 = (uint16_t)(((uint16_t)length_bytes[0] << 8U) |
                                        ((uint16_t)length_bytes[1]));

            /* RFC 6455 §5.2: if 126, the actual length must be >= 126 */
            if (len16 < 126) {
                ESP_LOGW(TAG, LOG_FMT("Invalid 16-bit payload length"));
#if CONFIG_HTTPD_WS_STRICTER_RFC6455
                return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
#else
                aux->sd->ws_close = true;
                return ESP_ERR_INVALID_STATE;
#endif
            }

            frame->len = len16;
        } else {
            /* Case 3: length is 64 bits */
            uint8_t length_bytes[8] = { 0 };
            recv_ret = httpd_recv_with_opt(req,
                                           (char *)length_bytes,
                                           sizeof(length_bytes),
                                           HTTPD_RECV_OPT_BLOCKING);

            if (recv_ret != (int)sizeof(length_bytes)) {
                ESP_LOGW(TAG, LOG_FMT("Failed to receive 8 bytes length"));
                return httpd_ws_recv_short_read_fail(req);
            }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
            /* RFC 6455 §5.2: MSB must be 0 */
            if (length_bytes[0] & 0x80U) {
                ESP_LOGE(TAG, LOG_FMT("Invalid WS frame length: MSB must be 0"));
                return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
            }
#endif

            uint64_t len64 = (((uint64_t)length_bytes[0] << 56U) |
                              ((uint64_t)length_bytes[1] << 48U) |
                              ((uint64_t)length_bytes[2] << 40U) |
                              ((uint64_t)length_bytes[3] << 32U) |
                              ((uint64_t)length_bytes[4] << 24U) |
                              ((uint64_t)length_bytes[5] << 16U) |
                              ((uint64_t)length_bytes[6] <<  8U) |
                              ((uint64_t)length_bytes[7]));

            /* Most significant bit must be 0 */
            if ((len64 >> 63U) != 0) {
                ESP_LOGW(TAG, LOG_FMT("Invalid 64-bit payload length"));
                aux->sd->ws_close = true;
                return ESP_ERR_INVALID_STATE;
            }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
            /* Encoding must be minimal; values <= UINT16_MAX MUST use 16-bit form */
            if (len64 <= UINT16_MAX) {
                ESP_LOGE(TAG, LOG_FMT("Invalid WS frame length: non-minimal 64-bit encoding"));
                return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
            }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

            if (len64 > (uint64_t)SIZE_MAX) {
                ESP_LOGE(TAG, LOG_FMT("Payload length is too large for this platform"));
                return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_TOO_BIG);
            }

            frame->len = (size_t)len64;
        }

        frame->left_len = frame->len;
        HTTPD_WS_HDR_READ_FLAG(aux) = true;

        /* Control frames have additional RFC restrictions */
        if (frame->type >= HTTPD_WS_TYPE_CLOSE) {
            if (!frame->final || frame->len > HTTPD_WS_CONTROL_PAYLOAD_MAX) {
                ESP_LOGW(TAG, LOG_FMT("Invalid control frame"));
#if CONFIG_HTTPD_WS_STRICTER_RFC6455
                return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
#else
                aux->sd->ws_close = true;
                return ESP_ERR_INVALID_STATE;
#endif
            }
        }

        /* If this frame is masked, read the 4-byte mask key */
        if (masked) {
            recv_ret = httpd_recv_with_opt(req,
                                           (char *)aux->mask_key,
                                           sizeof(aux->mask_key),
                                           HTTPD_RECV_OPT_BLOCKING);

            if (recv_ret != (int)sizeof(aux->mask_key)) {
                ESP_LOGW(TAG, LOG_FMT("Failed to receive mask key"));
                return httpd_ws_recv_short_read_fail(req);
            }
        } else {
            /*
             * If the WS frame from client to server is not masked,
             * it should be rejected. Please refer to RFC6455 Section 5.2.
             */
            ESP_LOGE(TAG, LOG_FMT("WS frame is not properly masked."));
#if CONFIG_HTTPD_WS_STRICTER_RFC6455
            httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
#else
            aux->sd->ws_close = true;
#endif
            return ESP_ERR_INVALID_STATE;
        }
    }

    /* Defensive sanity check */
    if (frame->len == 0 && frame->left_len != 0) {
        ESP_LOGW(TAG, LOG_FMT("Inconsistent frame length state"));
        return ESP_ERR_INVALID_STATE;
    }

    /* If max_len is 0, allow userspace to get frame len */
    if (max_len == 0) {
        ESP_LOGD(TAG, LOG_FMT("max_len == 0, returning frame length only"));
        return ESP_OK;
    }

    if (frame->len > max_len) {
        /*
         * When reading entire packet at once, we only accept incoming packet
         * length that is smaller than or equal to max_len.
         */
        if (!partial) {
            ESP_LOGW(TAG, LOG_FMT("WS Message too long"));
            /* Fail the connection (RFC 6455 §7.4.1, close code 1009) so the session is torn down. */
            httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_TOO_BIG);
            return ESP_ERR_INVALID_SIZE;
        }

        ESP_LOGD(TAG, LOG_FMT("WS Message too long. User will have to call read again"));
    }

    /* If there's nothing to receive, validate (if CLOSE) and stop here. */
    if (frame->left_len == 0) {
        HTTPD_WS_HDR_READ_FLAG(aux) = false;
#if CONFIG_HTTPD_WS_STRICTER_RFC6455
        return httpd_ws_validate_close_frame(req, frame);
#else
        return ESP_OK;
#endif
    }

    if (frame->payload == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Payload buffer is null"));
        return ESP_FAIL;
    }

    size_t left_len = (max_len < frame->left_len) ? max_len : frame->left_len;
    size_t offset = 0;

    while (left_len > 0) {
        int read_len = httpd_recv_with_opt(req,
                                           (char *)frame->payload + offset,
                                           left_len,
                                           HTTPD_RECV_OPT_NONE);

        if (read_len <= 0) {
            ESP_LOGW(TAG, LOG_FMT("Failed to receive payload"));
            return httpd_ws_recv_short_read_fail(req);
        }

        if ((size_t)read_len > left_len) {
            ESP_LOGE(TAG, LOG_FMT("recv returned more bytes than requested"));
            return ESP_FAIL;
        }

        offset += (size_t)read_len;
        left_len -= (size_t)read_len;

        ESP_LOGD(TAG, LOG_FMT("Frame length: %" NEWLIB_NANO_COMPAT_FORMAT ", Bytes Read: %" NEWLIB_NANO_COMPAT_FORMAT),
                 NEWLIB_NANO_COMPAT_CAST(frame->len),
                 NEWLIB_NANO_COMPAT_CAST(offset));
    }

    size_t mask_offset = frame->len - frame->left_len;
    frame->left_len -= offset;

    if (frame->left_len == 0) {
        HTTPD_WS_HDR_READ_FLAG(aux) = false;
    }

    /* Unmask payload */
    if (httpd_ws_unmask_payload(frame->payload, offset, aux->mask_key, mask_offset) != ESP_OK) {
        return ESP_FAIL;
    }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    /* Validate complete frames (left_len == 0 and all bytes unmasked). */
    if (frame->left_len == 0 && offset == frame->len) {
        /* RFC 6455 §8.1: text frames must carry valid UTF-8. */
        if (frame->type == HTTPD_WS_TYPE_TEXT && frame->final &&
            httpd_ws_validate_utf8(frame->payload, frame->len) != ESP_OK) {
            ESP_LOGE(TAG, LOG_FMT("Invalid WS text payload UTF-8"));
            return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_INVALID_UTF8);
        }
        /* Validate CLOSE frame payload and UTF-8 reason. */
        return httpd_ws_validate_close_frame(req, frame);
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    return ESP_OK;
}

esp_err_t httpd_ws_recv_frame(httpd_req_t *req, httpd_ws_frame_t *frame, size_t max_len)
{
    return httpd_ws_recv_frame_internal(req, frame, max_len, false);
}

esp_err_t httpd_ws_recv_frame_part(httpd_req_t *req, httpd_ws_frame_t *frame, size_t max_len)
{
    return httpd_ws_recv_frame_internal(req, frame, max_len, true);
}

esp_err_t httpd_ws_send_frame(httpd_req_t *req, httpd_ws_frame_t *frame)
{
    esp_err_t ret = httpd_ws_check_req(req);
    if (ret != ESP_OK) {
        return ret;
    }

    return httpd_ws_send_frame_async(req->handle, httpd_req_to_sockfd(req), frame);
}

esp_err_t httpd_ws_send_frame_async(httpd_handle_t hd, int fd, httpd_ws_frame_t *frame)
{
    if (!frame) {
        ESP_LOGW(TAG, LOG_FMT("Argument is invalid"));
        return ESP_ERR_INVALID_ARG;
    }

    if (frame->len > 0 && frame->payload == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Payload is NULL while len > 0"));
        return ESP_ERR_INVALID_ARG;
    }

    if ((uint8_t)frame->type > 0x0FU) {
        ESP_LOGW(TAG, LOG_FMT("Invalid WS frame type"));
        return ESP_ERR_INVALID_ARG;
    }

    struct sock_db *sess = httpd_sess_get(hd, fd);
    if (!sess || !sess->send_fn) {
        return ESP_ERR_INVALID_ARG;
    }

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    /* RFC 6455 §1.4 / §5.5.1: once a CLOSE has been sent or received the
     * endpoint MUST NOT transmit any further data frames. Only the CLOSE
     * frame itself is permitted so that an in-progress fail-the-connection
     * or close-handshake response can still be emitted. */
    if (sess->ws_close && frame->type != HTTPD_WS_TYPE_CLOSE) {
        ESP_LOGW(TAG, LOG_FMT("Session is closing; refusing non-CLOSE frame (type=0x%02X)"), frame->type);
        return ESP_ERR_INVALID_STATE;
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    /*
     * Prepare Tx buffer.
     * Maximum server header length is 10 bytes:
     * 2 bytes basic header + 8 bytes extended length.
     * Server does not send mask key.
     */
    uint8_t tx_len = 0;
    uint8_t header_buf[10] = { 0 };

    /*
     * Set the FIN bit by default if message is not fragmented.
     * Else, set it as per the final field.
     */
    header_buf[0] |= (!frame->fragmented) ? HTTPD_WS_FIN_BIT :
                                            (frame->final ? HTTPD_WS_FIN_BIT : HTTPD_WS_CONTINUE);

    header_buf[0] |= (uint8_t)frame->type; /* Opcode: 4 bits */

    if (frame->len <= 125) {
        header_buf[1] = (uint8_t)(frame->len & 0x7fU);
        tx_len = 2;
    } else if (frame->len <= UINT16_MAX) {
        header_buf[1] = 126;
        header_buf[2] = (uint8_t)((frame->len >> 8U) & 0xffU);
        header_buf[3] = (uint8_t)(frame->len & 0xffU);
        tx_len = 4;
    } else {
        header_buf[1] = 127;

        uint8_t shift_idx = sizeof(uint64_t) - 1;
        uint64_t len64 = (uint64_t)frame->len;

        for (int8_t idx = 2; idx <= 9; idx++) {
            header_buf[idx] = (uint8_t)((len64 >> (shift_idx * 8U)) & 0xffU);
            shift_idx--;
        }

        tx_len = 10;
    }

    /* WebSocket server is not required to mask response payload. */
    header_buf[1] &= (~HTTPD_WS_MASK_BIT);

    /* Send a short frame as a single write. A CLOSE reply is followed at once by
     * the socket teardown, and if unread request data is still pending the stack
     * aborts the connection with an RST. That RST can discard a second, separate
     * write, so the peer sees a header that promises a payload it never gets. */
    if (frame->len > 0 && frame->payload != NULL && frame->len <= HTTPD_WS_CONTROL_PAYLOAD_MAX) {
        uint8_t frame_out[sizeof(header_buf) + HTTPD_WS_CONTROL_PAYLOAD_MAX];
        memcpy(frame_out, header_buf, tx_len);
        memcpy(frame_out + tx_len, frame->payload, frame->len);
        if (httpd_ws_send_all_fn(sess->send_fn,
                                 hd,
                                 fd,
                                 (const char *)frame_out,
                                 tx_len + frame->len) != ESP_OK) {
            ESP_LOGW(TAG, LOG_FMT("Failed to send WS frame"));
            return ESP_FAIL;
        }
        httpd_ws_mark_close_sent(sess, frame->type);
        return ESP_OK;
    }

    /* Send off header completely */
    if (httpd_ws_send_all_fn(sess->send_fn,
                             hd,
                             fd,
                             (const char *)header_buf,
                             tx_len) != ESP_OK) {
        ESP_LOGW(TAG, LOG_FMT("Failed to send WS header"));
        return ESP_FAIL;
    }

    /* Send off payload completely */
    if (frame->len > 0) {
        if (httpd_ws_send_all_fn(sess->send_fn,
                                 hd,
                                 fd,
                                 (const char *)frame->payload,
                                 frame->len) != ESP_OK) {
            ESP_LOGW(TAG, LOG_FMT("Failed to send WS payload"));
            return ESP_FAIL;
        }
    }

    httpd_ws_mark_close_sent(sess, frame->type);
    return ESP_OK;
}

esp_err_t httpd_ws_recv_control_frame(httpd_req_t *req, httpd_ws_frame_t *frame,
                                      uint8_t *buf, size_t max_len)
{
    /* The opcode/FIN were already decoded by httpd_ws_get_frame_type(); a zeroed
     * frame (len == 0) makes httpd_ws_recv_frame() read the remaining header and
     * payload. Control payloads are <= 125 bytes (RFC 6455 §5.5). */
    memset(frame, 0, sizeof(*frame));
    frame->payload = buf;
    if (httpd_ws_recv_frame(req, frame, max_len) != ESP_OK) {
        ESP_LOGD(TAG, LOG_FMT("Cannot receive the full control frame"));
        return ESP_ERR_INVALID_STATE;
    }
    return ESP_OK;
}

esp_err_t httpd_ws_reply_to_control_frame(httpd_req_t *req, httpd_ws_frame_t *frame)
{
    switch (frame->type) {
    case HTTPD_WS_TYPE_PING:
        /* Reply to a PING with a PONG echoing the payload (RFC 6455 §5.5.2/5.5.3) */
        ESP_LOGD(TAG, LOG_FMT("Got a WS PING frame, replying PONG..."));
        frame->type = HTTPD_WS_TYPE_PONG;
        return httpd_ws_send_frame(req, frame);
    case HTTPD_WS_TYPE_CLOSE:
        /* Reply to a CLOSE with a CLOSE (RFC 6455 §5.5.1). Strict mode echoes the
         * received status code and reason, as §5.5.1 recommends. Lenient
         * (pre-strict) behavior replies with an empty CLOSE. */
        ESP_LOGD(TAG, LOG_FMT("Got a WS CLOSE frame, replying CLOSE..."));
#if !CONFIG_HTTPD_WS_STRICTER_RFC6455
        frame->len = 0;
        frame->payload = NULL;
#endif /* !CONFIG_HTTPD_WS_STRICTER_RFC6455 */
        return httpd_ws_send_frame(req, frame);
    default:
        /* PONG and any other control frame require no reply */
        return ESP_OK;
    }
}

esp_err_t httpd_ws_handle_control_frame(httpd_req_t *req)
{
    struct httpd_req_aux *aux = req->aux;
    if (aux == NULL || aux->sd == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    struct sock_db *sd = aux->sd;
    if (sd->ws_control_handler == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    /* The server receives the control-frame body itself. Oversized or malformed
     * frames are rejected by the max_len cap (zero-trust on client input). */
    httpd_ws_frame_t frame;
    uint8_t frame_buf[HTTPD_WS_CTRL_FRAME_BUF_LEN] = { 0 };
    esp_err_t ret = httpd_ws_recv_control_frame(req, &frame, frame_buf, HTTPD_WS_CTRL_FRAME_MAX_LEN);
    if (ret != ESP_OK) {
        return ret;
    }

    /* Hand the frame over. The server deliberately does not reply: with
     * handle_ws_control_frames true the application owns the protocol reply */
    return sd->ws_control_handler(req, &frame);
}

esp_err_t httpd_ws_get_frame_type(httpd_req_t *req)
{
    esp_err_t ret = httpd_ws_check_req(req);
    if (ret != ESP_OK) {
        return ret;
    }

    struct httpd_req_aux *aux = req->aux;
    if (aux == NULL || aux->sd == NULL) {
        ESP_LOGW(TAG, LOG_FMT("Invalid Aux pointer"));
        return ESP_ERR_INVALID_ARG;
    }

    struct sock_db *sd = aux->sd;

    /*
     * Read the first byte from the frame to get the FIN flag and Opcode.
     * Please refer to RFC6455 Section 5.2.
     */
    uint8_t first_byte = 0;
    int recv_ret = httpd_recv_with_opt(req,
                                       (char *)&first_byte,
                                       sizeof(first_byte),
                                       HTTPD_RECV_OPT_BLOCKING);

    if (recv_ret != (int)sizeof(first_byte)) {
        /*
         * If we fail to read exactly one byte, this socket FD is invalid
         * or the frame header is incomplete. Mark it as CLOSE and close later.
         */
        ESP_LOGW(TAG, LOG_FMT("Failed to read header byte (socket FD invalid), closing socket now"));
        httpd_ws_mark_closing(aux);
        return ESP_OK;
    }

    ESP_LOGD(TAG, LOG_FMT("First byte received: 0x%02X"), first_byte);

    /* Decode the FIN flag and Opcode from the byte */
    aux->ws_final = (first_byte & HTTPD_WS_FIN_BIT) != 0;
    aux->ws_type = (first_byte & HTTPD_WS_OPCODE_BITS);

#if CONFIG_HTTPD_WS_STRICTER_RFC6455
    /* RFC 6455 §5.2: RSV bits MUST be 0 unless an extension has been negotiated. */
    if (first_byte & (HTTPD_WS_RSV1_BIT | HTTPD_WS_RSV2_BIT | HTTPD_WS_RSV3_BIT)) {
        ESP_LOGE(TAG, LOG_FMT("RSV1, RSV2 or RSV3 bits are set, closing connection"));
        return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
    }

    /* RFC 6455 §5.2: opcodes 0x3-0x7 and 0xB-0xF are reserved and must not be used. */
    switch (aux->ws_type) {
    case HTTPD_WS_TYPE_CONTINUE:
    case HTTPD_WS_TYPE_TEXT:
    case HTTPD_WS_TYPE_BINARY:
    case HTTPD_WS_TYPE_CLOSE:
    case HTTPD_WS_TYPE_PING:
    case HTTPD_WS_TYPE_PONG:
        break;
    default:
        ESP_LOGE(TAG, LOG_FMT("Invalid WS frame type: 0x%02X"), aux->ws_type);
        return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
    }

    /* RFC 6455 §5.5: control frames MUST NOT be fragmented (FIN bit must be set). */
    if (httpd_ws_is_control_opcode(aux->ws_type) && !aux->ws_final) {
        ESP_LOGE(TAG, LOG_FMT("Invalid fragmented control frame: 0x%02X"), aux->ws_type);
        return httpd_ws_fail_connection(req, HTTPD_WS_CLOSE_CODE_PROTOCOL_ERROR);
    }
#else
    /* Reject reserved opcodes in lenient mode as well */
    if ((aux->ws_type > HTTPD_WS_TYPE_BINARY && aux->ws_type < HTTPD_WS_TYPE_CLOSE) ||
        (aux->ws_type > HTTPD_WS_TYPE_PONG)) {
        ESP_LOGW(TAG, LOG_FMT("Reserved WS opcode received: %d"), aux->ws_type);
        sd->ws_close = true;
        return ESP_FAIL;
    }
#endif /* CONFIG_HTTPD_WS_STRICTER_RFC6455 */

    /* If userspace requests control frames, do not deal with the control frames here */
    if (!sd->ws_control_frames) {
        ESP_LOGD(TAG, LOG_FMT("Handler does not request control frames"));

        /* Auto-handle PING and CLOSE: receive the body, then send the reply. PONG is
         * deliberately not consumed here; it is dispatched to the data handler elsewhere. */
        if (aux->ws_type == HTTPD_WS_TYPE_PING || aux->ws_type == HTTPD_WS_TYPE_CLOSE) {
            httpd_ws_frame_t frame;
            uint8_t frame_buf[HTTPD_WS_CTRL_FRAME_BUF_LEN] = { 0 };
            esp_err_t recv_frame_ret = httpd_ws_recv_control_frame(req, &frame, frame_buf,
                                                                   HTTPD_WS_CTRL_FRAME_MAX_LEN);
            if (recv_frame_ret != ESP_OK) {
                return recv_frame_ret;
            }
            return httpd_ws_reply_to_control_frame(req, &frame);
        }
    }

    return ESP_OK;
}

httpd_ws_client_info_t httpd_ws_get_fd_info(httpd_handle_t hd, int fd)
{
    struct sock_db *sess = httpd_sess_get(hd, fd);

    if (sess == NULL) {
        return HTTPD_WS_CLIENT_INVALID;
    }

    bool is_active_ws = sess->ws_handshake_done && (!sess->ws_close);
    return is_active_ws ? HTTPD_WS_CLIENT_WEBSOCKET : HTTPD_WS_CLIENT_HTTP;
}

static void httpd_ws_send_cb(void *arg)
{
    if (arg == NULL) {
        return;
    }

    async_transfer_t *trans = arg;

    esp_err_t err = httpd_ws_send_frame_async(trans->handle, trans->socket, &trans->frame);

    if (trans->blocking) {
        if (trans->transfer_done != NULL) {
            xEventGroupSetBits(trans->transfer_done, err ? WS_SEND_FAILED : WS_SEND_OK);
        }
    } else if (trans->callback) {
        trans->callback(err, trans->socket, trans->arg);
    }

    free(trans);
}

esp_err_t httpd_ws_send_data(httpd_handle_t handle, int socket, httpd_ws_frame_t *frame)
{
    if (handle == NULL || frame == NULL || socket < 0) {
        return ESP_ERR_INVALID_ARG;
    }

    struct httpd_data *hd = (struct httpd_data *)handle;

    /*
     * Blocking send from the HTTPD task would deadlock:
     * the task would wait for work that it itself must execute.
     */
    if (httpd_os_thread_handle() == hd->hd_td.handle) {
        ESP_LOGW(TAG, LOG_FMT("Blocking WS send cannot be called from the HTTPD task"));
        return ESP_ERR_INVALID_STATE;
    }

    async_transfer_t *transfer = calloc(1, sizeof(async_transfer_t));
    if (transfer == NULL) {
        return ESP_ERR_NO_MEM;
    }

    EventGroupHandle_t transfer_done = xEventGroupCreate();
    if (!transfer_done) {
        free(transfer);
        return ESP_ERR_NO_MEM;
    }

    transfer->blocking = true;
    transfer->handle = handle;
    transfer->socket = socket;
    transfer->transfer_done = transfer_done;
    memcpy(&transfer->frame, frame, sizeof(httpd_ws_frame_t));

    esp_err_t err = httpd_queue_work(handle, httpd_ws_send_cb, transfer);
    if (err != ESP_OK) {
        vEventGroupDelete(transfer_done);
        free(transfer);
        return err;
    }

    EventBits_t status = xEventGroupWaitBits(transfer_done,
                                             WS_SEND_OK | WS_SEND_FAILED,
                                             pdTRUE,
                                             pdFALSE,
                                             portMAX_DELAY);

    vEventGroupDelete(transfer_done);

    if (status & WS_SEND_FAILED) {
        return ESP_FAIL;
    }

    if (status & WS_SEND_OK) {
        return ESP_OK;
    }

    return ESP_FAIL;
}

esp_err_t httpd_ws_send_data_async(httpd_handle_t handle,
                                   int socket,
                                   httpd_ws_frame_t *frame,
                                   transfer_complete_cb callback,
                                   void *arg)
{
    if (handle == NULL || frame == NULL || socket < 0) {
        return ESP_ERR_INVALID_ARG;
    }

#if CONFIG_HTTPD_QUEUE_WORK_BLOCKING
    struct httpd_data *hd = (struct httpd_data *)handle;

    /*
     * In blocking queue mode, async send from HTTPD task can deadlock
     * if the control mbox is full.
     */
    if (httpd_os_thread_handle() == hd->hd_td.handle) {
        ESP_LOGW(TAG, LOG_FMT("Blocking queue mode: async WS send should not be called from HTTPD task"));
        return ESP_ERR_INVALID_STATE;
    }
#endif

    async_transfer_t *transfer = calloc(1, sizeof(async_transfer_t));
    if (transfer == NULL) {
        return ESP_ERR_NO_MEM;
    }

    transfer->arg = arg;
    transfer->callback = callback;
    transfer->handle = handle;
    transfer->socket = socket;
    memcpy(&transfer->frame, frame, sizeof(httpd_ws_frame_t));

    esp_err_t err = httpd_queue_work(handle, httpd_ws_send_cb, transfer);
    if (err != ESP_OK) {
        free(transfer);
        return err;
    }

    return ESP_OK;
}

esp_err_t httpd_ws_close_session(httpd_handle_t hd, int fd, uint16_t code, const char *reason)
{
    struct sock_db *sess = httpd_sess_get(hd, fd);
    if (!sess) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!sess->ws_handshake_done) {
        return ESP_ERR_INVALID_STATE;
    }

    /* Idempotent: do not emit a second CLOSE if the session is already closing.
     * Checked before argument validation since nothing will be sent. */
    if (sess->ws_close) {
        return ESP_OK;
    }

    if (!httpd_ws_is_valid_close_code(code)) {
        return ESP_ERR_INVALID_ARG;
    }

    /* Reason is optional. Reject anything that would push the control frame
     * payload past the 125-byte cap or that isn't well-formed UTF-8 (§5.5/§8.1). */
    size_t reason_len = (reason != NULL) ? strlen(reason) : 0;
    if (reason_len > HTTPD_WS_CLOSE_REASON_MAX) {
        return ESP_ERR_INVALID_ARG;
    }
    if (reason_len > 0 && httpd_ws_validate_utf8((const uint8_t *)reason, reason_len) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t payload[HTTPD_WS_CONTROL_PAYLOAD_MAX];
    payload[0] = (uint8_t)(code >> 8U);
    payload[1] = (uint8_t)(code & 0xFFU);
    if (reason_len > 0) {
        memcpy(&payload[2], reason, reason_len);
    }

    httpd_ws_frame_t close_frame = {
        .final = true,
        .fragmented = false,
        .type = HTTPD_WS_TYPE_CLOSE,
        .payload = payload,
        .len = 2 + reason_len,
    };

    /* Mark closing before send so the gate in httpd_ws_send_frame_async
     * blocks any data frame a concurrent task tries to emit after this point.
     * If the send fails (transport error), roll back the flag so the caller
     * can retry; otherwise a transient TCP failure would permanently strand
     * the session. */
    sess->ws_close = true;
    esp_err_t ret = httpd_ws_send_frame_async(hd, fd, &close_frame);
    if (ret != ESP_OK) {
        sess->ws_close = false;
    }
    return ret;
}

#endif /* CONFIG_HTTPD_WS_SUPPORT */