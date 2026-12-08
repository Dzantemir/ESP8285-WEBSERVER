#ifndef DISKIO_SD_SPI_H_
#define DISKIO_SD_SPI_H_

#include "ff.h"
#include "diskio.h"
#include "driver/gpio.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SD_PWD_MAX_LEN 16   /* SD спецификация: максимум 16 байт */

/**
 * @brief Конфигурация SD SPI диска
 */
typedef struct {
    gpio_num_t cs_io_num;   /**< CS pin (GPIO5 по умолчанию) */
    const char *password;   /**< Пароль для разблокировки (NULL = не пытаться) */
    uint8_t pwd_len;        /**< Длина пароля (0 = пароль не задан) */
} sd_spi_config_t;

/* ─────────────────────────────────────────────────────────────────
 * Уровень 0: SPI шина
 *
 * Жизненный цикл:  bus_init → ... → bus_deinit
 * bus_init создаёт мьютекс и инициализирует HSPI.
 * Вызывается ДО запуска рабочих задач — без гонок.
 * bus_deinit деинициализирует HSPI и удаляет мьютекс.
 * ───────────────────────────────────────────────────────────────── */

/**
 * @brief Инициализация SPI шины
 *
 * Создаёт мьютекс и инициализирует HSPI.
 * Идемпотентна: повторный вызов (s_spi_mutex != NULL) возвращает ESP_OK.
 *
 * КОНТРАКТ: вызывается ДО запуска рабочих задач (app_main / однопоточный
 * стартап). Параллельные вызовы не защищены.
 *
 * @return ESP_OK
 *         ESP_ERR_NO_MEM
 *         иные ошибки spi_init()
 */
esp_err_t sd_spi_bus_init(void);

/**
 * @brief Деинициализация SPI шины
 *
 * Вызывать ПОСЛЕ sd_spi_diskio_unregister() для всех дисков.
 *
 * @return ESP_OK
 *         ESP_ERR_INVALID_STATE — шина не была инициализирована
 *         ESP_ERR_TIMEOUT — мьютекс занят
 */
esp_err_t sd_spi_bus_deinit(void);

/* ─────────────────────────────────────────────────────────────────
 * Уровень 1: Диск
 *
 * Жизненный цикл:  diskio_register → ... → diskio_unregister
 * Требует предварительно инициализированной шины (bus_init).
 * Поддерживается только pdrv == 0.
 * ───────────────────────────────────────────────────────────────── */

/**
 * @brief Регистрация диска в FatFs (только pdrv == 0)
 */
esp_err_t sd_spi_diskio_register(BYTE pdrv, const sd_spi_config_t *config);

/**
 * @brief Снятие регистрации диска из FatFs
 */
void sd_spi_diskio_unregister(BYTE pdrv);

/* ─────────────────────────────────────────────────────────────────
 * Уровень 2: VFS (удобные обёртки)
 * ───────────────────────────────────────────────────────────────── */

/**
 * @brief Монтирование VFS FatFs с SD SPI
 *
 * Порядок: bus_init → diskio_register → disk_initialize →
 *          [unlock при STA_PROTECT] → VFS register → f_mount.
 *
 * Пароль из config используется ДО f_mount (FatFs R0.13c не возвращает
 * FR_WRITE_PROTECTED из f_mount из‑за STA_PROTECT).
 */
esp_err_t esp_vfs_fat_sd_spi_mount(const char *base_path, BYTE pdrv,
                                   const sd_spi_config_t *config,
                                   size_t max_files);

/**
 * @brief Размонтирование VFS FatFs
 *
 * f_unmount → VFS unregister → diskio_unregister → bus_deinit.
 */
esp_err_t esp_vfs_fat_sd_spi_unmount(const char *base_path, BYTE pdrv);

/* ─────────────────────────────────────────────────────────────────
 * Управление паролем SD карты (CMD42)
 *
 * Все функции потокобезопасны — берут мьютекс SPI шины.
 * ───────────────────────────────────────────────────────────────── */

/** @brief true если карта заблокирована; false при ошибке/таймауте/не init */
bool sd_spi_is_locked(BYTE pdrv);

esp_err_t sd_spi_unlock(BYTE pdrv, const uint8_t *password, uint8_t pwd_len);

/** @brief Заблокировать (пароль уже должен быть установлен на карте) */
esp_err_t sd_spi_lock(BYTE pdrv, const uint8_t *password, uint8_t pwd_len);

/**
 * @brief Установить или сменить пароль
 * @param old_pwd NULL и old_len=0 если пароля ещё нет; иначе оба валидны
 */
esp_err_t sd_spi_set_password(BYTE pdrv,
                              const uint8_t *old_pwd, uint8_t old_len,
                              const uint8_t *new_pwd, uint8_t new_len);

esp_err_t sd_spi_clear_password(BYTE pdrv, const uint8_t *password, uint8_t pwd_len);

/**
 * @brief Принудительное стирание. ВСЕ ДАННЫЕ УНИЧТОЖАЮТСЯ.
 *        Только при утере пароля.
 */
esp_err_t sd_spi_force_erase(BYTE pdrv);

#ifdef __cplusplus
}
#endif

#endif /* DISKIO_SD_SPI_H_ */