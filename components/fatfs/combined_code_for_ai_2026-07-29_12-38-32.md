# Project Source Code Export
This file contains the project structure, source code, and binary hex-dumps generated for AI analysis.

## File: `CMakeLists.txt` (62 tokens)
```txt
idf_component_register(
    SRCS "diskio/diskio.c" "diskio/diskio_rawflash.c" "diskio/diskio_wl.c" "src/ff.c" "src/ffsystem.c" "src/ffunicode.c" "vfs/vfs_fat.c" "vfs/vfs_fat_spiflash.c"
    INCLUDE_DIRS diskio vfs src
    REQUIRES wear_levelling
)

```

## File: `Kconfig.projbuild` (5606 tokens)
```projbuild
menu "FAT Filesystem support"

    # =========================================================================
    #  Function Configurations
    # =========================================================================

    config FATFS_FS_READONLY
        bool "Read-only filesystem"
        default n
        help
            Enable read-only configuration (FF_FS_READONLY = 1).
            This removes writing API functions: f_write(), f_sync(),
            f_unlink(), f_mkdir(), f_chmod(), f_rename(), f_truncate(),
            f_getfree() and optional writing functions as well.
            Enable this option to reduce code size when write access is not needed.

    choice FATFS_MINIMIZE
        prompt "Minimization level"
        default FATFS_MINIMIZE_0
        help
            Select minimization level to remove some basic API functions
            and reduce code size (FF_FS_MINIMIZE).

            0: Basic functions are fully enabled.
            1: f_stat(), f_getfree(), f_unlink(), f_mkdir(), f_truncate()
               and f_rename() are removed.
            2: f_opendir(), f_readdir() and f_closedir() are removed in
               addition to 1.
            3: f_lseek() function is removed in addition to 2.

        config FATFS_MINIMIZE_0
            bool "0: Full function set"
        config FATFS_MINIMIZE_1
            bool "1: Remove f_stat, f_getfree, f_unlink, f_mkdir, f_truncate, f_rename"
        config FATFS_MINIMIZE_2
            bool "2: Remove f_opendir, f_readdir, f_closedir in addition to 1"
        config FATFS_MINIMIZE_3
            bool "3: Remove f_lseek in addition to 2"
    endchoice

    config FATFS_USE_FIND
        bool "Enable filtered directory read functions (f_findfirst, f_findnext)"
        default n
        help
            Enable filtered directory read functions, f_findfirst() and
            f_findnext() (FF_USE_FIND = 1). Useful for pattern-based
            file searching in directories.

    config FATFS_USE_MKFS
        bool "Enable f_mkfs() (format filesystem)"
        default y
        help
            Enable f_mkfs() function to create a FAT volume on the
            logical drive (FF_USE_MKFS = 1). Disable this if you never
            need to format filesystems at runtime to save code size.

    config FATFS_USE_FASTSEEK
        bool "Enable fast seek feature"
        default n
        help
            Enable fast seek feature (FF_USE_FASTSEEK = 1). This enables
            f_lseek() to use a cluster link map table (CLMT) for faster
            file seeking, especially useful for large files. When enabled,
            the application can set fp->cltbl before calling f_lseek().

    config FATFS_USE_EXPAND
        bool "Enable f_expand() (pre-allocate contiguous clusters)"
        default n
        help
            Enable f_expand() function (FF_USE_EXPAND = 1). This function
            allocates a contiguous data area to the file. Useful for
            preventing file fragmentation and ensuring consistent write
            performance. Also FF_FS_READONLY needs to be 0 to enable this.

    config FATFS_USE_CHMOD
        bool "Enable attribute control functions (f_chmod, f_utime)"
        default y
        depends on !FATFS_FS_READONLY
        help
            Enable attribute control API functions, f_chmod() and f_utime()
            (FF_USE_CHMOD = 1). f_chmod() changes file attributes and
            f_utime() changes file timestamps. Disable to save code size
            if these are not needed.

    config FATFS_USE_LABEL
        bool "Enable volume label functions (f_getlabel, f_setlabel)"
        default n
        help
            Enable volume label API functions, f_getlabel() and f_setlabel()
            (FF_USE_LABEL = 1). Disable if you don't need to read or set
            volume labels.

    config FATFS_USE_FORWARD
        bool "Enable f_forward() function"
        default n
        help
            Enable f_forward() function (FF_USE_FORWARD = 1). This function
            forwards file data to the stream directly. Useful when you want
            to stream file data without intermediate buffer.

    choice FATFS_USE_STRFUNC
        prompt "String I/O functions (f_printf, f_puts, f_gets, f_putc)"
        default FATFS_USE_STRFUNC_NONE
        help
            Enable string API functions (FF_USE_STRFUNC).

            0: Disable. No string I/O functions.
            1: Enable without LF-CRLF conversion.
            2: Enable with LF-CRLF conversion.

        config FATFS_USE_STRFUNC_NONE
            bool "Disabled"
        config FATFS_USE_STRFUNC_WITHOUT_CRLF
            bool "Enabled without LF-CRLF conversion"
        config FATFS_USE_STRFUNC_WITH_CRLF
            bool "Enabled with LF-CRLF conversion"
    endchoice

    config FATFS_PRINT_LLI
        bool "Support long long argument in f_printf (%lld, %llu)"
        default n
        depends on FATFS_USE_STRFUNC_WITHOUT_CRLF || FATFS_USE_STRFUNC_WITH_CRLF
        help
            Enable long long integer support in f_printf() (FF_PRINT_LLI = 1).
            This makes f_printf() support %lld and %llu format specifiers.
            Requires C99 or later. Only effective when string I/O functions
            are enabled. Increases code size slightly.

    config FATFS_PRINT_FLOAT
        bool "Support floating point argument in f_printf (%f)"
        default n
        depends on FATFS_USE_STRFUNC_WITHOUT_CRLF || FATFS_USE_STRFUNC_WITH_CRLF
        help
            Enable floating point support in f_printf() (FF_PRINT_FLOAT = 1).
            When enabled, f_printf() supports %f and related format specifiers.
            Requires C99 or later. Only effective when string I/O functions
            are enabled. Increases code size.

    choice FATFS_STRF_ENCODE
        prompt "Character encoding for string I/O functions"
        depends on (FATFS_USE_STRFUNC_WITHOUT_CRLF || FATFS_USE_STRFUNC_WITH_CRLF) && !FATFS_LFN_NONE
        default FATFS_STRF_ENCODE_UTF8
        help
            Select character encoding assumed on the file for string I/O
            functions (FF_STRF_ENCODE). Only effective when both string I/O
            functions and LFN are enabled.

            0: ANSI/OEM in current CP
            1: Unicode in UTF-16LE
            2: Unicode in UTF-16BE
            3: Unicode in UTF-8

        config FATFS_STRF_ENCODE_ANSI
            bool "ANSI/OEM in current CP"
        config FATFS_STRF_ENCODE_UTF16LE
            bool "Unicode in UTF-16LE"
        config FATFS_STRF_ENCODE_UTF16BE
            bool "Unicode in UTF-16BE"
        config FATFS_STRF_ENCODE_UTF8
            bool "Unicode in UTF-8"
    endchoice

    # =========================================================================
    #  Locale and Namespace Configurations
    # =========================================================================

    choice FATFS_CHOOSE_CODEPAGE
        prompt "OEM Code Page"
        default FATFS_CODEPAGE_437
        help
            OEM code page used for file name encodings.

            If "Dynamic" is selected, code page can be chosen at runtime using
            f_setcp function. Note that choosing this option will increase
            application size by ~480kB.

        config FATFS_CODEPAGE_DYNAMIC
            bool "Dynamic (all code pages supported)"
        config FATFS_CODEPAGE_437
            bool "US (CP437)"
        config FATFS_CODEPAGE_720
            bool "Arabic (CP720)"
        config FATFS_CODEPAGE_737
            bool "Greek (CP737)"
        config FATFS_CODEPAGE_771
            bool "KBL (CP771)"
        config FATFS_CODEPAGE_775
            bool "Baltic (CP775)"
        config FATFS_CODEPAGE_850
            bool "Latin 1 (CP850)"
        config FATFS_CODEPAGE_852
            bool "Latin 2 (CP852)"
        config FATFS_CODEPAGE_855
            bool "Cyrillic (CP855)"
        config FATFS_CODEPAGE_857
            bool "Turkish (CP857)"
        config FATFS_CODEPAGE_860
            bool "Portugese (CP860)"
        config FATFS_CODEPAGE_861
            bool "Icelandic (CP861)"
        config FATFS_CODEPAGE_862
            bool "Hebrew (CP862)"
        config FATFS_CODEPAGE_863
            bool "Canadian French (CP863)"
        config FATFS_CODEPAGE_864
            bool "Arabic (CP864)"
        config FATFS_CODEPAGE_865
            bool "Nordic (CP865)"
        config FATFS_CODEPAGE_866
            bool "Russian (CP866)"
        config FATFS_CODEPAGE_869
            bool "Greek 2 (CP869)"
        config FATFS_CODEPAGE_932
            bool "Japanese (DBCS) (CP932)"
        config FATFS_CODEPAGE_936
            bool "Simplified Chinese (DBCS) (CP936)"
        config FATFS_CODEPAGE_949
            bool "Korean (DBCS) (CP949)"
        config FATFS_CODEPAGE_950
            bool "Traditional Chinese (DBCS) (CP950)"

    endchoice

    config FATFS_CODEPAGE
        int
        default 0 if FATFS_CODEPAGE_DYNAMIC
        default 437 if FATFS_CODEPAGE_437
        default 720 if FATFS_CODEPAGE_720
        default 737 if FATFS_CODEPAGE_737
        default 771 if FATFS_CODEPAGE_771
        default 775 if FATFS_CODEPAGE_775
        default 850 if FATFS_CODEPAGE_850
        default 852 if FATFS_CODEPAGE_852
        default 855 if FATFS_CODEPAGE_855
        default 857 if FATFS_CODEPAGE_857
        default 860 if FATFS_CODEPAGE_860
        default 861 if FATFS_CODEPAGE_861
        default 862 if FATFS_CODEPAGE_862
        default 863 if FATFS_CODEPAGE_863
        default 864 if FATFS_CODEPAGE_864
        default 865 if FATFS_CODEPAGE_865
        default 866 if FATFS_CODEPAGE_866
        default 869 if FATFS_CODEPAGE_869
        default 932 if FATFS_CODEPAGE_932
        default 936 if FATFS_CODEPAGE_936
        default 949 if FATFS_CODEPAGE_949
        default 950 if FATFS_CODEPAGE_950
        default 437

    choice FATFS_LONG_FILENAMES
        prompt "Long filename support"
        default FATFS_LFN_NONE
        help
            Support long filenames in FAT. Long filename data increases
            memory usage. FATFS can be configured to store the buffer for
            long filename data in stack or heap.

        config FATFS_LFN_NONE
            bool "No long filenames"
        config FATFS_LFN_HEAP
            bool "Long filename buffer in heap"
        config FATFS_LFN_STACK
            bool "Long filename buffer on stack"
    endchoice

    config FATFS_MAX_LFN
        int "Max long filename length"
        depends on !FATFS_LFN_NONE
        default 255
        range 12 255
        help
            Maximum long filename length (FF_MAX_LFN). Can be reduced to save RAM.
            Recommended value is 255 to fully support the LFN specification.

    choice FATFS_API_ENCODING
        prompt "API character encoding"
        depends on !FATFS_LFN_NONE
        default FATFS_API_ENCODING_ANSI_OEM
        help
            Choose encoding for character and string arguments/returns when using
            FATFS APIs (FF_LFN_UNICODE). The encoding of arguments will usually
            depend on text editor settings.

            0: ANSI/OEM in current CP (TCHAR = char)
            1: Unicode in UTF-16 (TCHAR = WCHAR)
            2: Unicode in UTF-8 (TCHAR = char)
            3: Unicode in UTF-32 (TCHAR = DWORD)

        config FATFS_API_ENCODING_ANSI_OEM
            bool "API uses ANSI/OEM encoding"
        config FATFS_API_ENCODING_UTF_16
            bool "API uses UTF-16 encoding"
        config FATFS_API_ENCODING_UTF_8
            bool "API uses UTF-8 encoding"
        config FATFS_API_ENCODING_UTF_32
            bool "API uses UTF-32 encoding"
    endchoice

    config FATFS_LFN_BUF
        int "Long filename buffer size in FILINFO (FF_LFN_BUF)"
        depends on !FATFS_LFN_NONE
        default 255
        range 12 255
        help
            Size of the file name member (fname[]) in the FILINFO structure
            for long filenames. Reducing this value saves RAM per FILINFO
            instance, but long filenames will be truncated if they exceed
            this length. Only effective when LFN is enabled.

    config FATFS_SFN_BUF
        int "Short filename buffer size in FILINFO (FF_SFN_BUF)"
        depends on !FATFS_LFN_NONE
        default 12
        range 12 255
        help
            Size of the alternative file name member (altname[]) in the
            FILINFO structure for short (8.3) filenames. 12 is the minimum
            for standard 8.3 format. Only effective when LFN is enabled.

    choice FATFS_FS_RPATH
        prompt "Relative path support"
        default FATFS_FS_RPATH_0
        help
            Configure support for relative path feature (FF_FS_RPATH).

            0: Disable relative path and remove related API functions.
            1: Enable relative path and dot names. f_chdir() and f_chdrive()
               are available.
            2: f_getcwd() is available in addition to 1.

        config FATFS_FS_RPATH_0
            bool "0: Disable relative path"
        config FATFS_FS_RPATH_1
            bool "1: Enable f_chdir() and f_chdrive()"
        config FATFS_FS_RPATH_2
            bool "2: Enable f_getcwd() in addition to 1"
    endchoice

    # =========================================================================
    #  Drive/Volume Configurations
    # =========================================================================

    config FATFS_VOLUMES
        int "Number of volumes (logical drives)"
        default 2
        range 1 10
        help
            Number of volumes (logical drives) to be used (FF_VOLUMES).
            Minimum is 1, maximum is 10. Each volume uses a small amount
            of static RAM for internal structures. Set to the minimum
            needed to save RAM on ESP8266.

    config FATFS_STR_VOLUME_ID
        bool "Use string volume IDs in path name"
        default n
        help
            Enable support for volume ID in arbitrary strings
            (FF_STR_VOLUME_ID = 1). When enabled, you can use drive
            number in the path name as arbitrary strings defined by
            "Volume ID strings" option, e.g. "sd:file.txt" instead of
            "0:file.txt".

    # NOTE: FF_VOLUME_STRS is hardcoded in ffconf.h as "RAM","NAND","CF","SD","SD2","USB","USB2","USB3"
    # The Kconfig 'string' type with complex default values causes cmake syntax errors
    # in the ESP8266_RTOS_SDK build system. To change volume ID strings, edit ffconf.h.

    config FATFS_MULTI_PARTITION
        bool "Support multiple partitions on physical drive"
        default n
        help
            Enable support for multiple volumes on the physical drive
            (FF_MULTI_PARTITION = 1). When enabled, each logical drive
            number can be bound to arbitrary physical drive and partition
            listed in the VolToPart[] table. Also f_fdisk() will be
            available. Most ESP8266 configurations use a single partition,
            so this can usually be disabled.

    config FATFS_LBA64
        bool "Support 64-bit LBA (drives > 2TB)"
        default n
        depends on FATFS_FS_EXFAT
        help
            Enable support for 64-bit LBA (FF_LBA64 = 1). This is needed
            for storage devices larger than 2TB. To enable this, exFAT
            must also be enabled. Not typically needed on ESP8266.

    config FATFS_MIN_GPT
        int "Minimum sectors to switch GPT in f_mkfs/f_fdisk (decimal)"
        depends on FATFS_LBA64
        default 268435456
        help
            Minimum number of sectors to switch GPT as partitioning format
            in f_mkfs() and f_fdisk() (FF_MIN_GPT). Maximum 2^32 sectors.
            This option has no effect when FATFS_LBA64 is disabled.
            Default 268435456 (0x10000000 = ~256MB worth of sectors).

    config FATFS_USE_TRIM
        bool "Enable ATA-TRIM support"
        default n
        help
            Enable support for ATA-TRIM (FF_USE_TRIM = 1). When enabled,
            FatFs can send TRIM commands to the storage device to release
            unused data blocks. Useful with wear levelling flash to improve
            wear distribution. To enable this, CTRL_TRIM command should be
            implemented in disk_ioctl().

    # =========================================================================
    #  System Configurations
    # =========================================================================

    config FATFS_FS_EXFAT
        bool "Enable exFAT filesystem support"
        default n
        depends on !FATFS_LFN_NONE
        help
            Enable support for exFAT filesystem (FF_FS_EXFAT = 1).
            To enable exFAT, LFN must also be enabled.
            Note that enabling exFAT discards ANSI C (C89) compatibility
            and increases code size. exFAT is needed for volumes larger
            than 32GB.

    config FATFS_FS_NORTC
        bool "Disable timestamp feature (no RTC)"
        default n
        depends on !FATFS_FS_READONLY
        help
            Disable the timestamp feature (FF_FS_NORTC = 1). If the system
            does not have an RTC or valid timestamp is not needed, enable
            this option. Every object modified by FatFs will have a fixed
            timestamp defined by the NORTC year/month/day options below.
            When disabled (FF_FS_NORTC = 0), get_fattime() must be provided
            by the application to read current time from real-time clock.

    config FATFS_NORTC_YEAR
        int "Fixed timestamp year (when RTC disabled)"
        depends on FATFS_FS_NORTC
        default 2025
        range 1980 2107
        help
            Year value used for fixed timestamp when FATFS_FS_NORTC is enabled
            (FF_NORTC_YEAR). FAT year range is 1980-2107.

    config FATFS_NORTC_MON
        int "Fixed timestamp month (when RTC disabled)"
        depends on FATFS_FS_NORTC
        default 1
        range 1 12
        help
            Month value used for fixed timestamp when FATFS_FS_NORTC is enabled
            (FF_NORTC_MON).

    config FATFS_NORTC_MDAY
        int "Fixed timestamp day (when RTC disabled)"
        depends on FATFS_FS_NORTC
        default 1
        range 1 31
        help
            Day value used for fixed timestamp when FATFS_FS_NORTC is enabled
            (FF_NORTC_MDAY).

    config FATFS_PATH_DEPTH
        int "Maximum directory depth in exFAT (FF_PATH_DEPTH)"
        depends on FATFS_FS_EXFAT
        default 10
        range 1 255
        help
            Maximum depth of directory in the exFAT volume. This option is
            NOT relevant to FAT/FAT32 volumes. Only effective when both
            exFAT and relative path support are enabled.

    config FATFS_FS_CRTIME
        bool "Store file creation time"
        default n
        help
            Enable the timestamp of the file creation (FF_FS_CRTIME = 1).
            When enabled, the file creation time is available in the FILINFO
            structure (crdate and crtime fields). This adds 4 bytes to FILINFO.

    config FATFS_FS_NOFSINFO
        int "FSINFO trust level on FAT32 volume"
        default 0
        range 0 3
        help
            Control use of FSINFO on FAT32 volume (FF_FS_NOFSINFO).

            If you need to know the correct free space on the FAT32 volume,
            set bit 0 of this option, and f_getfree() on the first time after
            volume mount will force a full FAT scan.

            bit0=0: Use free cluster count in the FSINFO if available.
            bit0=1: Do not trust free cluster count in the FSINFO.
            bit1=0: Use last allocated cluster number in the FSINFO if available.
            bit1=1: Do not trust last allocated cluster number in the FSINFO.

    config FATFS_FS_LOCK
        int "Number of simultaneously open files protected by lock function"
        default 0
        range 0 65535
        help
            This option sets the FATFS configuration value FF_FS_LOCK.
            The option FF_FS_LOCK switches file lock function to control duplicated
            file open and illegal operation to open objects.

            * 0: Disable file lock function. To avoid volume corruption, application
            should avoid illegal open, remove and rename to the open objects.

            * >0: Enable file lock function. The value defines how many files/sub-directories
            can be opened simultaneously under file lock control.

            Note that the file lock control is independent of re-entrancy.

    config FATFS_TIMEOUT_MS
        int "Timeout for acquiring a file lock, ms"
        default 10000
        help
            This option sets FATFS configuration value FF_FS_TIMEOUT, scaled to
            milliseconds. Sets the number of milliseconds FATFS will wait to acquire
            a mutex when operating on an open file. For example, if one task is
            performing a lengthy operation, another task will wait for the first
            task to release the lock, and time out after amount of time set by
            this option.

    config FATFS_PER_FILE_CACHE
        bool "Use separate cache for each file"
        default y
        help
            This option affects FATFS configuration value FF_FS_TINY.

            If this option is set, FF_FS_TINY is 0, and each open file has its own
            cache, size of the cache is equal to the FF_MAX_SS variable
            (512 or 4096 bytes). This option uses more RAM if more than 1 file
            is open, but needs less reads and writes to the storage for some
            operations.

            If this option is not set, FF_FS_TINY is 1, and single cache is used
            for all open files, size is also equal to FF_MAX_SS variable. This
            reduces the amount of heap used when multiple files are open, but
            increases the number of read and write operations which FATFS needs
            to make.

    config FATFS_ALLOC_PREFER_EXTRAM
        bool "Prefer external RAM when allocating FATFS buffers"
        default y
        depends on SPIRAM_USE_CAPS_ALLOC || SPIRAM_USE_MALLOC
        help
            When the option is enabled, internal buffers used by FATFS will be
            allocated from external RAM. If the allocation from external RAM fails,
            the buffer will be allocated from the internal RAM.
            Disable this option if optimizing for performance. Enable this option
            if optimizing for internal memory size.

endmenu

```

## File: `diskio\diskio.c` (715 tokens)
```c
/*-----------------------------------------------------------------------*/
/* Low level disk I/O module skeleton for FatFs     (C)ChaN, 2016        */
/* ESP-IDF port Copyright 2016 Espressif Systems (Shanghai) PTE LTD      */
/* Adapted for FatFs R0.16 (LBA_t sector type)                           */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <sys/time.h>
#include "diskio_impl.h"
#include "ffconf.h"
#include "ff.h"

static ff_diskio_impl_t * s_impls[FF_VOLUMES] = { NULL };

#if FF_MULTI_PARTITION          /* Multiple partition configuration */
PARTITION VolToPart[] = {
    {0, 0},    /* Logical drive 0 ==> Physical drive 0, auto detection */
    {1, 0}     /* Logical drive 1 ==> Physical drive 1, auto detection */
};
#endif

esp_err_t ff_diskio_get_drive(BYTE* out_pdrv)
{
    BYTE i;
    for(i=0; i<FF_VOLUMES; i++) {
        if (!s_impls[i]) {
            *out_pdrv = i;
            return ESP_OK;
        }
    }
    return ESP_ERR_NOT_FOUND;
}

void ff_diskio_register(BYTE pdrv, const ff_diskio_impl_t* discio_impl)
{
    assert(pdrv < FF_VOLUMES);

    if (s_impls[pdrv]) {
        ff_diskio_impl_t* im = s_impls[pdrv];
        s_impls[pdrv] = NULL;
        free(im);
    }

    if (!discio_impl) {
        return;
    }

    ff_diskio_impl_t * impl = (ff_diskio_impl_t *)malloc(sizeof(ff_diskio_impl_t));
    assert(impl != NULL);
    memcpy(impl, discio_impl, sizeof(ff_diskio_impl_t));
    s_impls[pdrv] = impl;
}

DSTATUS ff_disk_initialize (BYTE pdrv)
{
    return s_impls[pdrv]->init(pdrv);
}
DSTATUS ff_disk_status (BYTE pdrv)
{
    return s_impls[pdrv]->status(pdrv);
}
DRESULT ff_disk_read (BYTE pdrv, BYTE* buff, LBA_t sector, UINT count)
{
    return s_impls[pdrv]->read(pdrv, buff, sector, count);
}
DRESULT ff_disk_write (BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count)
{
    return s_impls[pdrv]->write(pdrv, buff, sector, count);
}
DRESULT ff_disk_ioctl (BYTE pdrv, BYTE cmd, void* buff)
{
    return s_impls[pdrv]->ioctl(pdrv, cmd, buff);
}

DWORD get_fattime(void)
{
    time_t t = time(NULL);
    struct tm tmr;
    localtime_r(&t, &tmr);
    int year = tmr.tm_year < 80 ? 0 : tmr.tm_year - 80;
    return    ((DWORD)(year) << 25)
            | ((DWORD)(tmr.tm_mon + 1) << 21)
            | ((DWORD)tmr.tm_mday << 16)
            | (WORD)(tmr.tm_hour << 11)
            | (WORD)(tmr.tm_min << 5)
            | (WORD)(tmr.tm_sec >> 1);
}

```

## File: `diskio\diskio_impl.h` (617 tokens)
```cpp
// Copyright 2017-2019 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
typedef unsigned int UINT;
typedef unsigned char BYTE;
typedef uint32_t DWORD;

#include "ff.h"        /* Needed for LBA_t type definition */
#include "diskio.h"
#include "esp_err.h"

/**
 * Structure of pointers to disk IO driver functions.
 *
 * See FatFs documentation for details about these functions
 */
typedef struct {
    DSTATUS (*init) (unsigned char pdrv);    /*!< disk initialization function */
    DSTATUS (*status) (unsigned char pdrv);  /*!< disk status check function */
    DRESULT (*read) (unsigned char pdrv, unsigned char* buff, LBA_t sector, unsigned count);  /*!< sector read function */
    DRESULT (*write) (unsigned char pdrv, const unsigned char* buff, LBA_t sector, unsigned count);   /*!< sector write function */
    DRESULT (*ioctl) (unsigned char pdrv, unsigned char cmd, void* buff); /*!< function to get info about disk and do some misc operations */
} ff_diskio_impl_t;

/**
 * Register or unregister diskio driver for given drive number.
 *
 * When FATFS library calls one of disk_xxx functions for driver number pdrv,
 * corresponding function in discio_impl for given pdrv will be called.
 *
 * @param pdrv drive number
 * @param discio_impl   pointer to ff_diskio_impl_t structure with diskio functions
 *                      or NULL to unregister and free previously registered drive
 */
void ff_diskio_register(BYTE pdrv, const ff_diskio_impl_t* discio_impl);

#define ff_diskio_unregister(pdrv_) ff_diskio_register(pdrv_, NULL)


/**
 * Get next available drive number
 *
 * @param   out_pdrv            pointer to the byte to set if successful
 *
 * @return  ESP_OK              on success
 *          ESP_ERR_NOT_FOUND   if all drives are attached
 */
esp_err_t ff_diskio_get_drive(BYTE* out_pdrv);


#ifdef __cplusplus
}
#endif

```

## File: `diskio\diskio_rawflash.c` (724 tokens)
```c
// Copyright 2015-2018 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <string.h>
#include "diskio_impl.h"
#include "ffconf.h"
#include "ff.h"
#include "esp_log.h"
#include "diskio_rawflash.h"
#include "esp_compiler.h"

static const char* TAG = "diskio_rawflash";

const esp_partition_t* ff_raw_handles[FF_VOLUMES];


DSTATUS ff_raw_initialize (BYTE pdrv)
{
    return 0;
}

DSTATUS ff_raw_status (BYTE pdrv)
{
    return 0;
}

DRESULT ff_raw_read (BYTE pdrv, BYTE *buff, LBA_t sector, UINT count)
{
    ESP_LOGV(TAG, "ff_raw_read - pdrv=%i, sector=%i, count=%in", (unsigned int)pdrv, (unsigned int)sector, (unsigned int)count);
    const esp_partition_t* part = ff_raw_handles[pdrv];
    assert(part);
    esp_err_t err = esp_partition_read(part, sector * SPI_FLASH_SEC_SIZE, buff, count * SPI_FLASH_SEC_SIZE);
    if (unlikely(err != ESP_OK)) {
        ESP_LOGE(TAG, "esp_partition_read failed (0x%x)", err);
        return RES_ERROR;
    }
    return RES_OK;
}


DRESULT ff_raw_write (BYTE pdrv, const BYTE *buff, LBA_t sector, UINT count)
{
    return RES_ERROR;
}

DRESULT ff_raw_ioctl (BYTE pdrv, BYTE cmd, void *buff)
{
    const esp_partition_t* part = ff_raw_handles[pdrv];
    ESP_LOGV(TAG, "ff_raw_ioctl: cmd=%in", cmd);
    assert(part);
    switch (cmd) {
        case CTRL_SYNC:
            return RES_OK;
        case GET_SECTOR_COUNT:
            *((DWORD *) buff) = part->size / SPI_FLASH_SEC_SIZE;
            return RES_OK;
        case GET_SECTOR_SIZE:
            *((WORD *) buff) = SPI_FLASH_SEC_SIZE;
            return RES_OK;
        case GET_BLOCK_SIZE:
            return RES_ERROR;
    }
    return RES_ERROR;
}


esp_err_t ff_diskio_register_raw_partition(BYTE pdrv, const esp_partition_t* part_handle)
{
    if (pdrv >= FF_VOLUMES) {
        return ESP_ERR_INVALID_ARG;
    }
    static const ff_diskio_impl_t raw_impl = {
        .init = &ff_raw_initialize,
        .status = &ff_raw_status,
        .read = &ff_raw_read,
        .write = &ff_raw_write,
        .ioctl = &ff_raw_ioctl
    };
    ff_diskio_register(pdrv, &raw_impl);
    ff_raw_handles[pdrv] = part_handle;
    return ESP_OK;

}


BYTE ff_diskio_get_pdrv_raw(const esp_partition_t* part_handle)
{
    for (int i = 0; i < FF_VOLUMES; i++) {
        if (part_handle == ff_raw_handles[i]) {
            return i;
        }
    }
    return 0xff;
}

```

## File: `diskio\diskio_rawflash.h` (279 tokens)
```cpp
// Copyright 2015-2018 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at

//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef _DISKIO_RAWFLASH_DEFINED
#define _DISKIO_RAWFLASH_DEFINED

#ifdef __cplusplus
extern "C" {
#endif

#include "esp_partition.h"

/**
 * Register spi flash partition
 *
 * @param pdrv  drive number
 * @param part_handle  pointer to raw flash partition.
 */
esp_err_t ff_diskio_register_raw_partition(unsigned char pdrv, const esp_partition_t* part_handle);
unsigned char ff_diskio_get_pdrv_raw(const esp_partition_t* part_handle);

#ifdef __cplusplus
}
#endif

#endif // _DISKIO_RAWFLASH_DEFINED

```

## File: `diskio\diskio_wl.c` (951 tokens)
```c
// Copyright 2015-2017 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <string.h>
#include "diskio_impl.h"
#include "ffconf.h"
#include "ff.h"
#include "esp_log.h"
#include "diskio_wl.h"
#include "wear_levelling.h"
#include "esp_compiler.h"

static const char* TAG = "ff_diskio_spiflash";

wl_handle_t ff_wl_handles[FF_VOLUMES] = {
        WL_INVALID_HANDLE,
        WL_INVALID_HANDLE,
};

DSTATUS ff_wl_initialize (BYTE pdrv)
{
    return 0;
}

DSTATUS ff_wl_status (BYTE pdrv)
{
    return 0;
}

DRESULT ff_wl_read (BYTE pdrv, BYTE *buff, LBA_t sector, UINT count)
{
    ESP_LOGV(TAG, "ff_wl_read - pdrv=%i, sector=%i, count=%i\n", (unsigned int)pdrv, (unsigned int)sector, (unsigned int)count);
    wl_handle_t wl_handle = ff_wl_handles[pdrv];
    assert(wl_handle + 1);
    esp_err_t err = wl_read(wl_handle, sector * wl_sector_size(wl_handle), buff, count * wl_sector_size(wl_handle));
    if (unlikely(err != ESP_OK)) {
        ESP_LOGE(TAG, "wl_read failed (%d)", err);
        return RES_ERROR;
    }
    return RES_OK;
}

DRESULT ff_wl_write (BYTE pdrv, const BYTE *buff, LBA_t sector, UINT count)
{
    ESP_LOGV(TAG, "ff_wl_write - pdrv=%i, sector=%i, count=%i\n", (unsigned int)pdrv, (unsigned int)sector, (unsigned int)count);
    wl_handle_t wl_handle = ff_wl_handles[pdrv];
    assert(wl_handle + 1);
    esp_err_t err = wl_erase_range(wl_handle, sector * wl_sector_size(wl_handle), count * wl_sector_size(wl_handle));
    if (unlikely(err != ESP_OK)) {
        ESP_LOGE(TAG, "wl_erase_range failed (%d)", err);
        return RES_ERROR;
    }
    err = wl_write(wl_handle, sector * wl_sector_size(wl_handle), buff, count * wl_sector_size(wl_handle));
    if (unlikely(err != ESP_OK)) {
        ESP_LOGE(TAG, "wl_write failed (%d)", err);
        return RES_ERROR;
    }
    return RES_OK;
}

DRESULT ff_wl_ioctl (BYTE pdrv, BYTE cmd, void *buff)
{
    wl_handle_t wl_handle = ff_wl_handles[pdrv];
    ESP_LOGV(TAG, "ff_wl_ioctl: cmd=%i\n", cmd);
    assert(wl_handle + 1);
    switch (cmd) {
    case CTRL_SYNC:
        return RES_OK;
    case GET_SECTOR_COUNT:
        *((DWORD *) buff) = wl_size(wl_handle) / wl_sector_size(wl_handle);
        return RES_OK;
    case GET_SECTOR_SIZE:
        *((WORD *) buff) = wl_sector_size(wl_handle);
        return RES_OK;
    case GET_BLOCK_SIZE:
        return RES_ERROR;
    }
    return RES_ERROR;
}


esp_err_t ff_diskio_register_wl_partition(BYTE pdrv, wl_handle_t flash_handle)
{
    if (pdrv >= FF_VOLUMES) {
        return ESP_ERR_INVALID_ARG;
    }
    static const ff_diskio_impl_t wl_impl = {
        .init = &ff_wl_initialize,
        .status = &ff_wl_status,
        .read = &ff_wl_read,
        .write = &ff_wl_write,
        .ioctl = &ff_wl_ioctl
    };
    ff_wl_handles[pdrv] = flash_handle;
    ff_diskio_register(pdrv, &wl_impl);
    return ESP_OK;
}

BYTE ff_diskio_get_pdrv_wl(wl_handle_t flash_handle)
{
    for (int i = 0; i < FF_VOLUMES; i++) {
        if (flash_handle == ff_wl_handles[i]) {
            return i;
        }
    }
    return 0xff;
}

void ff_diskio_clear_pdrv_wl(wl_handle_t flash_handle)
{
    for (int i = 0; i < FF_VOLUMES; i++) {
        if (flash_handle == ff_wl_handles[i]) {
            ff_wl_handles[i] = WL_INVALID_HANDLE;
        }
    }
}

```

## File: `diskio\diskio_wl.h` (286 tokens)
```cpp
// Copyright 2015-2017 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at

//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef _DISKIO_WL_DEFINED
#define _DISKIO_WL_DEFINED

#ifdef __cplusplus
extern "C" {
#endif

#include "wear_levelling.h"


/**
 * Register spi flash partition 
 *
 * @param pdrv  drive number
 * @param flash_handle  handle of the wear levelling partition.
 */
esp_err_t ff_diskio_register_wl_partition(unsigned char pdrv, wl_handle_t flash_handle);
unsigned char ff_diskio_get_pdrv_wl(wl_handle_t flash_handle);
void ff_diskio_clear_pdrv_wl(wl_handle_t flash_handle);

#ifdef __cplusplus
}
#endif

#endif // _DISKIO_WL_DEFINED

```

## File: `src\diskio.h` (683 tokens)
```cpp
/*-----------------------------------------------------------------------/
/  Low level disk interface modlue include file   (C)ChaN, 2025          /
/-----------------------------------------------------------------------*/

#ifndef _DISKIO_DEFINED
#define _DISKIO_DEFINED

#ifdef __cplusplus
extern "C" {
#endif

/* Status of Disk Functions */
typedef BYTE	DSTATUS;

/* Results of Disk Functions */
typedef enum {
	RES_OK = 0,		/* 0: Successful */
	RES_ERROR,		/* 1: R/W Error */
	RES_WRPRT,		/* 2: Write Protected */
	RES_NOTRDY,		/* 3: Not Ready */
	RES_PARERR		/* 4: Invalid Parameter */
} DRESULT;


/*---------------------------------------*/
/* Prototypes for disk control functions */


DSTATUS disk_initialize (BYTE pdrv);
DSTATUS disk_status (BYTE pdrv);
DRESULT disk_read (BYTE pdrv, BYTE* buff, LBA_t sector, UINT count);
DRESULT disk_write (BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count);
DRESULT disk_ioctl (BYTE pdrv, BYTE cmd, void* buff);


/* Disk Status Bits (DSTATUS) */

#define STA_NOINIT		0x01	/* Drive not initialized */
#define STA_NODISK		0x02	/* No medium in the drive */
#define STA_PROTECT		0x04	/* Write protected */


/* Command code for disk_ioctrl fucntion */

/* Generic command (Used by FatFs) */
#define CTRL_SYNC			0	/* Complete pending write process (needed at FF_FS_READONLY == 0) */
#define GET_SECTOR_COUNT	1	/* Get media size (needed at FF_USE_MKFS == 1) */
#define GET_SECTOR_SIZE		2	/* Get sector size (needed at FF_MAX_SS != FF_MIN_SS) */
#define GET_BLOCK_SIZE		3	/* Get erase block size (needed at FF_USE_MKFS == 1) */
#define CTRL_TRIM			4	/* Inform device that the data on the block of sectors is no longer used (needed at FF_USE_TRIM == 1) */

/* Generic command (Not used by FatFs) */
#define CTRL_POWER			5	/* Get/Set power status */
#define CTRL_LOCK			6	/* Lock/Unlock media removal */
#define CTRL_EJECT			7	/* Eject media */
#define CTRL_FORMAT			8	/* Create physical format on the media */

/* MMC/SDC specific ioctl command (Not used by FatFs) */
#define MMC_GET_TYPE		10	/* Get card type */
#define MMC_GET_CSD			11	/* Get CSD */
#define MMC_GET_CID			12	/* Get CID */
#define MMC_GET_OCR			13	/* Get OCR */
#define MMC_GET_SDSTAT		14	/* Get SD status */
#define ISDIO_READ			55	/* Read data form SD iSDIO register */
#define ISDIO_WRITE			56	/* Write data to SD iSDIO register */
#define ISDIO_MRITE			57	/* Masked write data to SD iSDIO register */

/* ATA/CF specific ioctl command (Not used by FatFs) */
#define ATA_GET_REV			20	/* Get F/W revision */
#define ATA_GET_MODEL		21	/* Get model name */
#define ATA_GET_SN			22	/* Get serial number */

#ifdef __cplusplus
}
#endif

#endif

```

## File: `src\ff.c` (92453 tokens)
```c
/*----------------------------------------------------------------------------/
/  FatFs - Generic FAT Filesystem Module  R0.16                               /
/-----------------------------------------------------------------------------/
/
/ Copyright (C) 2025, ChaN, all right reserved.
/
/ FatFs module is an open source software. Redistribution and use of FatFs in
/ source and binary forms, with or without modification, are permitted provided
/ that the following condition is met:
/
/ 1. Redistributions of source code must retain the above copyright notice,
/    this condition and the following disclaimer.
/
/ This software is provided by the copyright holder and contributors "AS IS"
/ and any warranties related to this software are DISCLAIMED.
/ The copyright owner or contributors be NOT LIABLE for any damages caused
/ by use of this software.
/
/----------------------------------------------------------------------------*/


#include <string.h>
#include "ff.h"                 /* Basic definitions and declarations of API */
#include "diskio.h"             /* Declarations of MAI */

/*--------------------------------------------------------------------------

   Module Private Definitions

---------------------------------------------------------------------------*/

#if FF_DEFINED != 80386 /* Revision ID */
#error Wrong include file (ff.h).
#endif


/* Limits and boundaries */
#define MAX_DIR         0x200000                /* Max size of FAT directory (byte) */
#define MAX_DIR_EX      0x10000000              /* Max size of exFAT directory (byte) */
#define MAX_FAT12       0xFF5                   /* Max FAT12 clusters (differs from specs, but right for real DOS/Windows behavior) */
#define MAX_FAT16       0xFFF5                  /* Max FAT16 clusters (differs from specs, but right for real DOS/Windows behavior) */
#define MAX_FAT32       0x0FFFFFF5              /* Max FAT32 clusters (not defined in specs, practical limit) */
#define MAX_EXFAT       0x7FFFFFFD              /* Max exFAT clusters (differs from specs, implementation limit) */
#define MIN_EXFAT	0x00000100		/* Min exFAT clusters (Not defined in specs, implementation limit) */
#define MIN_FAT12	32				/* Min FAT12 clusters (Not defined in specs, implementation limit) */
#define MIN_VOLUME	64				/* Min volume sectors (Not defined in specs, implementation limit) */


/* Character code support macros */
#define IsUpper(c)              ((c) >= 'A' && (c) <= 'Z')
#define IsLower(c)              ((c) >= 'a' && (c) <= 'z')
#define IsDigit(c)              ((c) >= '0' && (c) <= '9')
#define IsSeparator(c)  ((c) == '/' || (c) == '\\')
#define IsTerminator(c) ((UINT)(c) < (FF_USE_LFN ? ' ' : '!'))
#define IsSurrogate(c)  ((c) >= 0xD800 && (c) <= 0xDFFF)
#define IsSurrogateH(c) ((c) >= 0xD800 && (c) <= 0xDBFF)
#define IsSurrogateL(c) ((c) >= 0xDC00 && (c) <= 0xDFFF)


/* Additional file access control and file status flags for internal use */
#define FA_SEEKEND      0x20    /* Seek to end of the file on file open */
#define FA_MODIFIED     0x40    /* File has been modified */
#define FA_DIRTY        0x80    /* FIL.buf[] needs to be written-back */


/* Additional file attribute bits for internal use */
#define AM_VOL          0x08    /* Volume label */
#define AM_LFN          0x0F    /* LFN entry */
#define AM_MASK         0x3F    /* Mask of defined bits in FAT */
#define AM_MASKX        0x37    /* Mask of defined bits in exFAT */


/* Name status flags in fn[11] */
#define NSFLAG          11              /* Index of the name status byte */
#define NS_LOSS         0x01    /* Out of 8.3 format */
#define NS_LFN          0x02    /* Force to create LFN entry */
#define NS_LAST         0x04    /* Last segment */
#define NS_BODY         0x08    /* Lower case flag (body) */
#define NS_EXT          0x10    /* Lower case flag (ext) */
#define NS_DOT          0x20    /* Dot entry */
#define NS_NOLFN        0x40    /* Do not find LFN */
#define NS_NONAME       0x80    /* Not followed */


/* exFAT directory entry types */
#define ET_BITMAP       0x81    /* Allocation bitmap */
#define ET_UPCASE       0x82    /* Up-case table */
#define ET_VLABEL       0x83    /* Volume label */
#define ET_FILEDIR      0x85    /* File and directory */
#define ET_STREAM       0xC0    /* Stream extension */
#define ET_FILENAME     0xC1    /* Name extension */


/* FatFs refers the FAT structures as simple byte array instead of structure member
/ because the C structure is not binary compatible between different platforms */

#define BS_JmpBoot                      0               /* x86 jump instruction (3-byte) */
#define BS_OEMName                      3               /* OEM name (8-byte) */
#define BPB_BytsPerSec          11              /* Sector size [byte] (WORD) */
#define BPB_SecPerClus          13              /* Cluster size [sector] (BYTE) */
#define BPB_RsvdSecCnt          14              /* Size of reserved area [sector] (WORD) */
#define BPB_NumFATs                     16              /* Number of FATs (BYTE) */
#define BPB_RootEntCnt          17              /* Size of root directory area for FAT [entry] (WORD) */
#define BPB_TotSec16            19              /* Volume size (16-bit) [sector] (WORD) */
#define BPB_Media                       21              /* Media descriptor byte (BYTE) */
#define BPB_FATSz16                     22              /* FAT size (16-bit) [sector] (WORD) */
#define BPB_SecPerTrk           24              /* Number of sectors per track for int13h [sector] (WORD) */
#define BPB_NumHeads            26              /* Number of heads for int13h (WORD) */
#define BPB_HiddSec                     28              /* Volume offset from top of the drive (DWORD) */
#define BPB_TotSec32            32              /* Volume size (32-bit) [sector] (DWORD) */
#define BS_DrvNum                       36              /* Physical drive number for int13h (BYTE) */
#define BS_NTres                        37              /* WindowsNT error flag (BYTE) */
#define BS_BootSig                      38              /* Extended boot signature (BYTE) */
#define BS_VolID                        39              /* Volume serial number (DWORD) */
#define BS_VolLab                       43              /* Volume label string (8-byte) */
#define BS_FilSysType           54              /* Filesystem type string (8-byte) */
#define BS_BootCode                     62              /* Boot code (448-byte) */
#define BS_55AA                         510             /* Boot signature (WORD, for VBR and MBR) */

#define BPB_FATSz32                     36              /* FAT32: FAT size [sector] (DWORD) */
#define BPB_ExtFlags32          40              /* FAT32: Extended flags (WORD) */
#define BPB_FSVer32                     42              /* FAT32: Filesystem version (WORD) */
#define BPB_RootClus32          44              /* FAT32: Root directory cluster (DWORD) */
#define BPB_FSInfo32            48              /* FAT32: Offset of FSINFO sector (WORD) */
#define BPB_BkBootSec32         50              /* FAT32: Offset of backup boot sector (WORD) */
#define BS_DrvNum32                     64              /* FAT32: Physical drive number for int13h (BYTE) */
#define BS_NTres32                      65              /* FAT32: Error flag (BYTE) */
#define BS_BootSig32            66              /* FAT32: Extended boot signature (BYTE) */
#define BS_VolID32                      67              /* FAT32: Volume serial number (DWORD) */
#define BS_VolLab32                     71              /* FAT32: Volume label string (8-byte) */
#define BS_FilSysType32         82              /* FAT32: Filesystem type string (8-byte) */
#define BS_BootCode32           90              /* FAT32: Boot code (420-byte) */

#define BPB_ZeroedEx            11              /* exFAT: MBZ field (53-byte) */
#define BPB_VolOfsEx            64              /* exFAT: Volume offset from top of the drive [sector] (QWORD) */
#define BPB_TotSecEx            72              /* exFAT: Volume size [sector] (QWORD) */
#define BPB_FatOfsEx            80              /* exFAT: FAT offset from top of the volume [sector] (DWORD) */
#define BPB_FatSzEx                     84              /* exFAT: FAT size [sector] (DWORD) */
#define BPB_DataOfsEx           88              /* exFAT: Data offset from top of the volume [sector] (DWORD) */
#define BPB_NumClusEx           92              /* exFAT: Number of clusters (DWORD) */
#define BPB_RootClusEx          96              /* exFAT: Root directory start cluster (DWORD) */
#define BPB_VolIDEx                     100             /* exFAT: Volume serial number (DWORD) */
#define BPB_FSVerEx                     104             /* exFAT: Filesystem version (WORD) */
#define BPB_VolFlagEx           106             /* exFAT: Volume flags (WORD, out of check sum calculation) */
#define BPB_BytsPerSecEx        108             /* exFAT: Log2 of sector size in unit of byte (BYTE) */
#define BPB_SecPerClusEx        109             /* exFAT: Log2 of cluster size in unit of sector (BYTE) */
#define BPB_NumFATsEx           110             /* exFAT: Number of FATs (BYTE) */
#define BPB_DrvNumEx            111             /* exFAT: Physical drive number for int13h (BYTE) */
#define BPB_PercInUseEx         112             /* exFAT: Percent in use (BYTE, out of check sum calculation) */
#define BPB_RsvdEx                      113             /* exFAT: Reserved (7-byte) */
#define BS_BootCodeEx           120             /* exFAT: Boot code (390-byte) */

#define DIR_Name                        0               /* Short file name (11-byte) */
#define DIR_Attr                        11              /* Attribute (BYTE) */
#define DIR_NTres                       12              /* Low case flags of SFN (BYTE) */
#define DIR_CrtTime10           13              /* Created time sub-second (BYTE) */
#define DIR_CrtTime                     14              /* Created time (DWORD) */
#define DIR_LstAccDate          18              /* Last accessed date (WORD) */
#define DIR_FstClusHI           20              /* Higher 16-bit of first cluster (WORD) */
#define DIR_ModTime                     22              /* Modified time (DWORD) */
#define DIR_FstClusLO           26              /* Lower 16-bit of first cluster (WORD) */
#define DIR_FileSize            28              /* File size (DWORD) */
#define LDIR_Ord                        0               /* LFN: LFN order and LLE flag (BYTE) */
#define LDIR_Attr                       11              /* LFN: LFN attribute (BYTE) */
#define LDIR_Type                       12              /* LFN: Entry type (BYTE) */
#define LDIR_Chksum                     13              /* LFN: Checksum of the SFN (BYTE) */
#define LDIR_FstClusLO          26              /* LFN: MBZ field (WORD) */
#define XDIR_Type                       0               /* exFAT: Type of exFAT directory entry (BYTE) */
#define XDIR_NumLabel           1               /* exFAT: Number of volume label characters (BYTE) */
#define XDIR_Label                      2               /* exFAT: Volume label (11-WORD) */
#define XDIR_CaseSum            4               /* exFAT: Sum of case conversion table (DWORD) */
#define XDIR_NumSec                     1               /* exFAT: Number of secondary entries (BYTE) */
#define XDIR_SetSum                     2               /* exFAT: Sum of the set of directory entries (WORD) */
#define XDIR_Attr                       4               /* exFAT: File attribute (WORD) */
#define XDIR_CrtTime            8               /* exFAT: Created time (DWORD) */
#define XDIR_ModTime            12              /* exFAT: Modified time (DWORD) */
#define XDIR_AccTime            16              /* exFAT: Last accessed time (DWORD) */
#define XDIR_CrtTime10          20              /* exFAT: Created time subsecond (BYTE) */
#define XDIR_ModTime10          21              /* exFAT: Modified time subsecond (BYTE) */
#define XDIR_CrtTZ                      22              /* exFAT: Created timezone (BYTE) */
#define XDIR_ModTZ                      23              /* exFAT: Modified timezone (BYTE) */
#define XDIR_AccTZ                      24              /* exFAT: Last accessed timezone (BYTE) */
#define XDIR_GenFlags           33              /* exFAT: General secondary flags (BYTE) */
#define XDIR_NumName            35              /* exFAT: Number of file name characters (BYTE) */
#define XDIR_NameHash           36              /* exFAT: Hash of file name (WORD) */
#define XDIR_ValidFileSize      40              /* exFAT: Valid file size (QWORD) */
#define XDIR_FstClus            52              /* exFAT: First cluster of the file data (DWORD) */
#define XDIR_FileSize           56              /* exFAT: File/Directory size (QWORD) */

#define SZDIRE                          32              /* Size of a directory entry */
#define DDEM                            0xE5    /* Deleted directory entry mark set to DIR_Name[0] */
#define RDDEM                           0x05    /* Replacement of the character collides with DDEM */
#define LLEF                            0x40    /* Last long entry flag in LDIR_Ord */

#define FSI_LeadSig                     0               /* FAT32 FSI: Leading signature (DWORD) */
#define FSI_StrucSig            484             /* FAT32 FSI: Structure signature (DWORD) */
#define FSI_Free_Count          488             /* FAT32 FSI: Number of free clusters (DWORD) */
#define FSI_Nxt_Free            492             /* FAT32 FSI: Last allocated cluster (DWORD) */
#define FSI_TrailSig            508             /* FAT32 FSI: Trailing signature (DWORD) */

#define MBR_Table                       446             /* MBR: Offset of partition table in the MBR */
#define SZ_PTE                          16              /* MBR: Size of a partition table entry */
#define PTE_Boot                        0               /* MBR PTE: Boot indicator */
#define PTE_StHead                      1               /* MBR PTE: Start head in CHS */
#define PTE_StSec                       2               /* MBR PTE: Start sector in CHS */
#define PTE_StCyl                       3               /* MBR PTE: Start cylinder in CHS */
#define PTE_System                      4               /* MBR PTE: System ID */
#define PTE_EdHead                      5               /* MBR PTE: End head in CHS */
#define PTE_EdSec                       6               /* MBR PTE: End sector in CHS */
#define PTE_EdCyl                       7               /* MBR PTE: End cylinder in CHS */
#define PTE_StLba                       8               /* MBR PTE: Start in LBA */
#define PTE_SizLba                      12              /* MBR PTE: Size in LBA */

#define GPTH_Sign                       0               /* GPT HDR: Signature (8-byte) */
#define GPTH_Rev                        8               /* GPT HDR: Revision (DWORD) */
#define GPTH_Size                       12              /* GPT HDR: Header size (DWORD) */
#define GPTH_Bcc                        16              /* GPT HDR: Header BCC (DWORD) */
#define GPTH_CurLba                     24              /* GPT HDR: This header LBA (QWORD) */
#define GPTH_BakLba                     32              /* GPT HDR: Another header LBA (QWORD) */
#define GPTH_FstLba                     40              /* GPT HDR: First LBA for partition data (QWORD) */
#define GPTH_LstLba                     48              /* GPT HDR: Last LBA for partition data (QWORD) */
#define GPTH_DskGuid            56              /* GPT HDR: Disk GUID (16-byte) */
#define GPTH_PtOfs                      72              /* GPT HDR: Partition table LBA (QWORD) */
#define GPTH_PtNum                      80              /* GPT HDR: Number of table entries (DWORD) */
#define GPTH_PteSize            84              /* GPT HDR: Size of table entry (DWORD) */
#define GPTH_PtBcc                      88              /* GPT HDR: Partition table BCC (DWORD) */
#define SZ_GPTE                         128             /* GPT PTE: Size of a GPT partition table entry */
#define GPTE_PtGuid                     0               /* GPT PTE: Partition type GUID (16-byte) */
#define GPTE_UpGuid                     16              /* GPT PTE: Partition unique GUID (16-byte) */
#define GPTE_FstLba                     32              /* GPT PTE: First LBA of partition (QWORD) */
#define GPTE_LstLba                     40              /* GPT PTE: Last LBA of partition (QWORD) */
#define GPTE_Flags                      48              /* GPT PTE: Partition flags (QWORD) */
#define GPTE_Name                       56              /* GPT PTE: Partition name */


/* Post process on fatal error in the file operations */
#define ABORT(fs, res)          { fp->err = (BYTE)(res); LEAVE_FF(fs, res); }


/* Re-entrancy related */
#if FF_FS_REENTRANT
#if FF_USE_LFN == 1
#error Static LFN work area cannot be used in thread-safe configuration
#endif
#define LEAVE_FF(fs, res)       { unlock_volume(fs, res); return res; }
#else
#define LEAVE_FF(fs, res)       return res
#endif


/* Definitions of logical drive to physical location conversion */
#if FF_MULTI_PARTITION
#define LD2PD(vol) VolToPart[vol].pd    /* Get physical drive number from the mapping table */
#define LD2PT(vol) VolToPart[vol].pt    /* Get partition number from the mapping table (0:auto search, 1-:forced partition number) */
#else
#define LD2PD(vol) (BYTE)(vol)  /* Each logical drive is associated with the same physical drive number */
#define LD2PT(vol) 0                    /* Auto partition search */
#endif


/* Definitions of sector size */
#if (FF_MAX_SS < FF_MIN_SS) || (FF_MAX_SS != 512 && FF_MAX_SS != 1024 && FF_MAX_SS != 2048 && FF_MAX_SS != 4096) || (FF_MIN_SS != 512 && FF_MIN_SS != 1024 && FF_MIN_SS != 2048 && FF_MIN_SS != 4096)
#error Wrong sector size configuration
#endif
#if FF_MAX_SS == FF_MIN_SS
#define SS(fs)  ((UINT)FF_MAX_SS)       /* Fixed sector size */
#else
#define SS(fs)  ((fs)->ssize)   /* Variable sector size */
#endif


/* Timestamp */
#if FF_FS_NORTC == 1
#if FF_NORTC_YEAR < 1980 || FF_NORTC_YEAR > 2107 || FF_NORTC_MON < 1 || FF_NORTC_MON > 12 || FF_NORTC_MDAY < 1 || FF_NORTC_MDAY > 31
#error Invalid FF_FS_NORTC settings
#endif
#define GET_FATTIME()   ((DWORD)(FF_NORTC_YEAR - 1980) << 25 | (DWORD)FF_NORTC_MON << 21 | (DWORD)FF_NORTC_MDAY << 16)
#else
#define GET_FATTIME()   get_fattime()
#endif


/* File lock controls */
#if FF_FS_LOCK
#if FF_FS_READONLY
#error FF_FS_LOCK must be 0 at read-only configuration
#endif
typedef struct {        /* Open object identifier with status */
        FATFS* fs;              /*  Object ID 1, volume (NULL:blank entry) */
        DWORD clu;              /*  Object ID 2, containing directory (0:root) */
        DWORD ofs;              /*  Object ID 3, offset in the directory */
        UINT ctr;               /*  Object open status, 0:none, 0x01..0xFF:read mode open count, 0x100:write mode */
} FILESEM;
#endif


/* SBCS up-case tables (\x80-\xFF) */
#define TBL_CT437  {0x80,0x9A,0x45,0x41,0x8E,0x41,0x8F,0x80,0x45,0x45,0x45,0x49,0x49,0x49,0x8E,0x8F, \
                                        0x90,0x92,0x92,0x4F,0x99,0x4F,0x55,0x55,0x59,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x41,0x49,0x4F,0x55,0xA5,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT720  {0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0xA0,0xA1,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT737  {0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0x90,0x92,0x92,0x93,0x94,0x95,0x96,0x97,0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87, \
                                        0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F,0x90,0x91,0xAA,0x92,0x93,0x94,0x95,0x96, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0x97,0xEA,0xEB,0xEC,0xE4,0xED,0xEE,0xEF,0xF5,0xF0,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT771  {0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDC,0xDE,0xDE, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0xF0,0xF0,0xF2,0xF2,0xF4,0xF4,0xF6,0xF6,0xF8,0xF8,0xFA,0xFA,0xFC,0xFC,0xFE,0xFF}
#define TBL_CT775  {0x80,0x9A,0x91,0xA0,0x8E,0x95,0x8F,0x80,0xAD,0xED,0x8A,0x8A,0xA1,0x8D,0x8E,0x8F, \
                                        0x90,0x92,0x92,0xE2,0x99,0x95,0x96,0x97,0x97,0x99,0x9A,0x9D,0x9C,0x9D,0x9E,0x9F, \
                                        0xA0,0xA1,0xE0,0xA3,0xA3,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xB5,0xB6,0xB7,0xB8,0xBD,0xBE,0xC6,0xC7,0xA5,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE5,0xE5,0xE6,0xE3,0xE8,0xE8,0xEA,0xEA,0xEE,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT850  {0x43,0x55,0x45,0x41,0x41,0x41,0x41,0x43,0x45,0x45,0x45,0x49,0x49,0x49,0x41,0x41, \
                                        0x45,0x92,0x92,0x4F,0x4F,0x4F,0x55,0x55,0x59,0x4F,0x55,0x4F,0x9C,0x4F,0x9E,0x9F, \
                                        0x41,0x49,0x4F,0x55,0xA5,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0x41,0x41,0x41,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0x41,0x41,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD1,0xD1,0x45,0x45,0x45,0x49,0x49,0x49,0x49,0xD9,0xDA,0xDB,0xDC,0xDD,0x49,0xDF, \
                                        0x4F,0xE1,0x4F,0x4F,0x4F,0x4F,0xE6,0xE8,0xE8,0x55,0x55,0x55,0x59,0x59,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT852  {0x80,0x9A,0x90,0xB6,0x8E,0xDE,0x8F,0x80,0x9D,0xD3,0x8A,0x8A,0xD7,0x8D,0x8E,0x8F, \
                                        0x90,0x91,0x91,0xE2,0x99,0x95,0x95,0x97,0x97,0x99,0x9A,0x9B,0x9B,0x9D,0x9E,0xAC, \
                                        0xB5,0xD6,0xE0,0xE9,0xA4,0xA4,0xA6,0xA6,0xA8,0xA8,0xAA,0x8D,0xAC,0xB8,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBD,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC6,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD1,0xD1,0xD2,0xD3,0xD2,0xD5,0xD6,0xD7,0xB7,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE3,0xD5,0xE6,0xE6,0xE8,0xE9,0xE8,0xEB,0xED,0xED,0xDD,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xEB,0xFC,0xFC,0xFE,0xFF}
#define TBL_CT855  {0x81,0x81,0x83,0x83,0x85,0x85,0x87,0x87,0x89,0x89,0x8B,0x8B,0x8D,0x8D,0x8F,0x8F, \
                                        0x91,0x91,0x93,0x93,0x95,0x95,0x97,0x97,0x99,0x99,0x9B,0x9B,0x9D,0x9D,0x9F,0x9F, \
                                        0xA1,0xA1,0xA3,0xA3,0xA5,0xA5,0xA7,0xA7,0xA9,0xA9,0xAB,0xAB,0xAD,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB6,0xB6,0xB8,0xB8,0xB9,0xBA,0xBB,0xBC,0xBE,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC7,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD1,0xD1,0xD3,0xD3,0xD5,0xD5,0xD7,0xD7,0xDD,0xD9,0xDA,0xDB,0xDC,0xDD,0xE0,0xDF, \
                                        0xE0,0xE2,0xE2,0xE4,0xE4,0xE6,0xE6,0xE8,0xE8,0xEA,0xEA,0xEC,0xEC,0xEE,0xEE,0xEF, \
                                        0xF0,0xF2,0xF2,0xF4,0xF4,0xF6,0xF6,0xF8,0xF8,0xFA,0xFA,0xFC,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT857  {0x80,0x9A,0x90,0xB6,0x8E,0xB7,0x8F,0x80,0xD2,0xD3,0xD4,0xD8,0xD7,0x49,0x8E,0x8F, \
                                        0x90,0x92,0x92,0xE2,0x99,0xE3,0xEA,0xEB,0x98,0x99,0x9A,0x9D,0x9C,0x9D,0x9E,0x9E, \
                                        0xB5,0xD6,0xE0,0xE9,0xA5,0xA5,0xA6,0xA6,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC7,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0x49,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE5,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xDE,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT860  {0x80,0x9A,0x90,0x8F,0x8E,0x91,0x86,0x80,0x89,0x89,0x92,0x8B,0x8C,0x98,0x8E,0x8F, \
                                        0x90,0x91,0x92,0x8C,0x99,0xA9,0x96,0x9D,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x86,0x8B,0x9F,0x96,0xA5,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT861  {0x80,0x9A,0x90,0x41,0x8E,0x41,0x8F,0x80,0x45,0x45,0x45,0x8B,0x8B,0x8D,0x8E,0x8F, \
                                        0x90,0x92,0x92,0x4F,0x99,0x8D,0x55,0x97,0x97,0x99,0x9A,0x9D,0x9C,0x9D,0x9E,0x9F, \
                                        0xA4,0xA5,0xA6,0xA7,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT862  {0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x41,0x49,0x4F,0x55,0xA5,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT863  {0x43,0x55,0x45,0x41,0x41,0x41,0x86,0x43,0x45,0x45,0x45,0x49,0x49,0x8D,0x41,0x8F, \
                                        0x45,0x45,0x45,0x4F,0x45,0x49,0x55,0x55,0x98,0x4F,0x55,0x9B,0x9C,0x55,0x55,0x9F, \
                                        0xA0,0xA1,0x4F,0x55,0xA4,0xA5,0xA6,0xA7,0x49,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT864  {0x80,0x9A,0x45,0x41,0x8E,0x41,0x8F,0x80,0x45,0x45,0x45,0x49,0x49,0x49,0x8E,0x8F, \
                                        0x90,0x92,0x92,0x4F,0x99,0x4F,0x55,0x55,0x59,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x41,0x49,0x4F,0x55,0xA5,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT865  {0x80,0x9A,0x90,0x41,0x8E,0x41,0x8F,0x80,0x45,0x45,0x45,0x49,0x49,0x49,0x8E,0x8F, \
                                        0x90,0x92,0x92,0x4F,0x99,0x4F,0x55,0x55,0x59,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x41,0x49,0x4F,0x55,0xA5,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF, \
                                        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT866  {0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F, \
                                        0xF0,0xF0,0xF2,0xF2,0xF4,0xF4,0xF6,0xF6,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF}
#define TBL_CT869  {0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F, \
                                        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x86,0x9C,0x8D,0x8F,0x90, \
                                        0x91,0x90,0x92,0x95,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF, \
                                        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF, \
                                        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF, \
                                        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xA4,0xA5,0xA6,0xD9,0xDA,0xDB,0xDC,0xA7,0xA8,0xDF, \
                                        0xA9,0xAA,0xAC,0xAD,0xB5,0xB6,0xB7,0xB8,0xBD,0xBE,0xC6,0xC7,0xCF,0xCF,0xD0,0xEF, \
                                        0xF0,0xF1,0xD1,0xD2,0xD3,0xF5,0xD4,0xF7,0xF8,0xF9,0xD5,0x96,0x95,0x98,0xFE,0xFF}


/* DBCS code range |----- 1st byte -----|  |----------- 2nd byte -----------| */
/*                  <------>    <------>    <------>    <------>    <------>  */
#define TBL_DC932 {0x81, 0x9F, 0xE0, 0xFC, 0x40, 0x7E, 0x80, 0xFC, 0x00, 0x00}
#define TBL_DC936 {0x81, 0xFE, 0x00, 0x00, 0x40, 0x7E, 0x80, 0xFE, 0x00, 0x00}
#define TBL_DC949 {0x81, 0xFE, 0x00, 0x00, 0x41, 0x5A, 0x61, 0x7A, 0x81, 0xFE}
#define TBL_DC950 {0x81, 0xFE, 0x00, 0x00, 0x40, 0x7E, 0xA1, 0xFE, 0x00, 0x00}


/* Macros for table definitions */
#define MERGE_2STR(a, b) a ## b
#define MKCVTBL(hd, cp) MERGE_2STR(hd, cp)




/*--------------------------------------------------------------------------

   Module Private Work Area

---------------------------------------------------------------------------*/
/* Remark: Variables defined here without initial value shall be guaranteed
/  zero/null at start-up. If not, the linker option or start-up routine is
/  not compliance with C standard. */

/*--------------------------------*/
/* File/Volume controls           */
/*--------------------------------*/

#if FF_VOLUMES < 1 || FF_VOLUMES > 10
#error Wrong FF_VOLUMES setting
#endif
static FATFS *FatFs[FF_VOLUMES];        /* Pointer to the filesystem objects (logical drives) */
static WORD Fsid;                                       /* Filesystem mount ID */

#if FF_FS_RPATH
static BYTE CurrVol;                            /* Current drive number set by f_chdrive() */
#endif

#if FF_FS_LOCK
static FILESEM Files[FF_FS_LOCK];       /* Open object lock semaphores */
#if FF_FS_REENTRANT
static volatile BYTE SysLock;           /* System lock flag to protect Files[] (0:no mutex, 1:unlocked, 2:locked) */
static volatile BYTE SysLockVolume;     /* Volume id who is locking Files[] */
#endif
#endif

#if FF_STR_VOLUME_ID
#ifdef FF_VOLUME_STRS
static const char *const VolumeStr[FF_VOLUMES] = {FF_VOLUME_STRS};      /* Pre-defined volume ID */
#endif
#endif

#if FF_LBA64
#if FF_MIN_GPT > 0x100000000
#error Wrong FF_MIN_GPT setting
#endif
static const BYTE GUID_MS_Basic[16] = {0xA2,0xA0,0xD0,0xEB,0xE5,0xB9,0x33,0x44,0x87,0xC0,0x68,0xB6,0xB7,0x26,0x99,0xC7};
#endif



/*--------------------------------*/
/* LFN/Directory working buffer   */
/*--------------------------------*/

#if FF_USE_LFN == 0             /* Non-LFN configuration */
#if FF_FS_EXFAT
#error LFN must be enabled when enable exFAT
#endif
#define DEF_NAMEBUFF
#define INIT_NAMEBUFF(fs)
#define FREE_NAMEBUFF()
#define LEAVE_MKFS(res) return res

#else                                   /* LFN configurations */
#if FF_MAX_LFN < 12 || FF_MAX_LFN > 255
#error Wrong setting of FF_MAX_LFN
#endif
#if FF_LFN_BUF < FF_SFN_BUF || FF_SFN_BUF < 12
#error Wrong setting of FF_LFN_BUF or FF_SFN_BUF
#endif
#if FF_LFN_UNICODE < 0 || FF_LFN_UNICODE > 3
#error Wrong setting of FF_LFN_UNICODE
#endif
static const BYTE LfnOfs[] = {1,3,5,7,9,14,16,18,20,22,24,28,30};       /* FAT: Offset of LFN characters in the directory entry */
#define MAXDIRB(nc)     ((nc + 44U) / 15 * SZDIRE)      /* exFAT: Size of directory entry block scratchpad buffer needed for the name length */

#if FF_USE_LFN == 1             /* LFN enabled with static working buffer */
#if FF_FS_EXFAT
static BYTE     DirBuf[MAXDIRB(FF_MAX_LFN)];    /* Directory entry block scratchpad buffer */
#endif
static WCHAR LfnBuf[FF_MAX_LFN + 1];            /* LFN working buffer */
#define DEF_NAMEBUFF
#define INIT_NAMEBUFF(fs)
#define FREE_NAMEBUFF()
#define LEAVE_MKFS(res) return res

#elif FF_USE_LFN == 2   /* LFN enabled with dynamic working buffer on the stack */
#if FF_FS_EXFAT
#define DEF_NAMEBUFF            WCHAR lbuf[FF_MAX_LFN+1]; BYTE dbuf[MAXDIRB(FF_MAX_LFN)];       /* LFN working buffer and directory entry block scratchpad buffer */
#define INIT_NAMEBUFF(fs)       { (fs)->lfnbuf = lbuf; (fs)->dirbuf = dbuf; }
#define FREE_NAMEBUFF()
#else
#define DEF_NAMEBUFF            WCHAR lbuf[FF_MAX_LFN+1];       /* LFN working buffer */
#define INIT_NAMEBUFF(fs)       { (fs)->lfnbuf = lbuf; }
#define FREE_NAMEBUFF()
#endif
#define LEAVE_MKFS(res) return res

#elif FF_USE_LFN == 3   /* LFN enabled with dynamic working buffer on the heap */
#if FF_FS_EXFAT
#define DEF_NAMEBUFF            WCHAR *lfn;     /* Pointer to LFN working buffer and directory entry block scratchpad buffer */
#define INIT_NAMEBUFF(fs)       { lfn = ff_memalloc((FF_MAX_LFN+1)*2 + MAXDIRB(FF_MAX_LFN)); if (!lfn) LEAVE_FF(fs, FR_NOT_ENOUGH_CORE); (fs)->lfnbuf = lfn; (fs)->dirbuf = (BYTE*)(lfn+FF_MAX_LFN+1); }
#define FREE_NAMEBUFF() ff_memfree(lfn)
#else
#define DEF_NAMEBUFF            WCHAR *lfn;     /* Pointer to LFN working buffer */
#define INIT_NAMEBUFF(fs)       { lfn = ff_memalloc((FF_MAX_LFN+1)*2); if (!lfn) LEAVE_FF(fs, FR_NOT_ENOUGH_CORE); (fs)->lfnbuf = lfn; }
#define FREE_NAMEBUFF() ff_memfree(lfn)
#endif
#define LEAVE_MKFS(res) { if (!work) ff_memfree(buf); return res; }
#define MAX_MALLOC      0x8000  /* Must be >=FF_MAX_SS */

#else
#error Wrong setting of FF_USE_LFN

#endif  /* FF_USE_LFN == 1 */
#endif  /* FF_USE_LFN == 0 */



/*--------------------------------*/
/* Code conversion tables         */
/*--------------------------------*/

#if FF_CODE_PAGE == 0   /* Run-time code page configuration */
#define CODEPAGE CodePage
static WORD CodePage;   /* Current code page */
static const BYTE* ExCvt;       /* Pointer to SBCS up-case table Ct???[] (null:disabled) */
static const BYTE* DbcTbl;      /* Pointer to DBCS code range table Dc???[] (null:disabled) */

static const BYTE Ct437[] = TBL_CT437;
static const BYTE Ct720[] = TBL_CT720;
static const BYTE Ct737[] = TBL_CT737;
static const BYTE Ct771[] = TBL_CT771;
static const BYTE Ct775[] = TBL_CT775;
static const BYTE Ct850[] = TBL_CT850;
static const BYTE Ct852[] = TBL_CT852;
static const BYTE Ct855[] = TBL_CT855;
static const BYTE Ct857[] = TBL_CT857;
static const BYTE Ct860[] = TBL_CT860;
static const BYTE Ct861[] = TBL_CT861;
static const BYTE Ct862[] = TBL_CT862;
static const BYTE Ct863[] = TBL_CT863;
static const BYTE Ct864[] = TBL_CT864;
static const BYTE Ct865[] = TBL_CT865;
static const BYTE Ct866[] = TBL_CT866;
static const BYTE Ct869[] = TBL_CT869;
static const BYTE Dc932[] = TBL_DC932;
static const BYTE Dc936[] = TBL_DC936;
static const BYTE Dc949[] = TBL_DC949;
static const BYTE Dc950[] = TBL_DC950;

#elif FF_CODE_PAGE < 900        /* Static code page configuration (SBCS) */
#define CODEPAGE FF_CODE_PAGE
static const BYTE ExCvt[] = MKCVTBL(TBL_CT, FF_CODE_PAGE);

#else                                   /* Static code page configuration (DBCS) */
#define CODEPAGE FF_CODE_PAGE
static const BYTE DbcTbl[] = MKCVTBL(TBL_DC, FF_CODE_PAGE);

#endif




/*--------------------------------------------------------------------------

   Module Private Functions

---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------*/
/* Load/Store multi-byte word in the FAT structure                       */
/*-----------------------------------------------------------------------*/

static WORD ld_16 (const BYTE* ptr)     /*       Load a 2-byte little-endian word */
{
        WORD rv;

        rv = ptr[1];
        rv = rv << 8 | ptr[0];
        return rv;
}

static DWORD ld_32 (const BYTE* ptr)    /* Load a 4-byte little-endian word */
{
        DWORD rv;

        rv = ptr[3];
        rv = rv << 8 | ptr[2];
        rv = rv << 8 | ptr[1];
        rv = rv << 8 | ptr[0];
        return rv;
}

#if FF_FS_EXFAT
static QWORD ld_64 (const BYTE* ptr)    /* Load an 8-byte little-endian word */
{
        QWORD rv;

        rv = ptr[7];
        rv = rv << 8 | ptr[6];
        rv = rv << 8 | ptr[5];
        rv = rv << 8 | ptr[4];
        rv = rv << 8 | ptr[3];
        rv = rv << 8 | ptr[2];
        rv = rv << 8 | ptr[1];
        rv = rv << 8 | ptr[0];
        return rv;
}
#endif

#if !FF_FS_READONLY
static void st_16 (BYTE* ptr, WORD val) /* Store a 2-byte word in little-endian */
{
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val;
}

static void st_32 (BYTE* ptr, DWORD val)        /* Store a 4-byte word in little-endian */
{
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val;
}

#if FF_FS_EXFAT
static void st_64 (BYTE* ptr, QWORD val)        /* Store an 8-byte word in little-endian */
{
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val; val >>= 8;
        *ptr++ = (BYTE)val;
}
#endif
#endif  /* !FF_FS_READONLY */



/*-----------------------------------------------------------------------*/
/* String functions                                                      */
/*-----------------------------------------------------------------------*/

/* Test if the byte is DBC 1st byte */
static int dbc_1st (BYTE c)
{
#if FF_CODE_PAGE == 0           /* Variable code page */
        if (DbcTbl && c >= DbcTbl[0]) {
                if (c <= DbcTbl[1]) return 1;                                   /* 1st byte range 1 */
                if (c >= DbcTbl[2] && c <= DbcTbl[3]) return 1; /* 1st byte range 2 */
        }
#elif FF_CODE_PAGE >= 900       /* DBCS fixed code page */
        if (c >= DbcTbl[0]) {
                if (c <= DbcTbl[1]) return 1;
                if (c >= DbcTbl[2] && c <= DbcTbl[3]) return 1;
        }
#else                                           /* SBCS fixed code page */
        if (c != 0) return 0;   /* Always false */
#endif
        return 0;
}


/* Test if the byte is DBC 2nd byte */
static int dbc_2nd (BYTE c)
{
#if FF_CODE_PAGE == 0           /* Variable code page */
        if (DbcTbl && c >= DbcTbl[4]) {
                if (c <= DbcTbl[5]) return 1;                                   /* 2nd byte range 1 */
                if (c >= DbcTbl[6] && c <= DbcTbl[7]) return 1; /* 2nd byte range 2 */
                if (c >= DbcTbl[8] && c <= DbcTbl[9]) return 1; /* 2nd byte range 3 */
        }
#elif FF_CODE_PAGE >= 900       /* DBCS fixed code page */
        if (c >= DbcTbl[4]) {
                if (c <= DbcTbl[5]) return 1;
                if (c >= DbcTbl[6] && c <= DbcTbl[7]) return 1;
                if (c >= DbcTbl[8] && c <= DbcTbl[9]) return 1;
        }
#else                                           /* SBCS fixed code page */
        if (c != 0) return 0;   /* Always false */
#endif
        return 0;
}


#if FF_USE_LFN

/* Get a Unicode code point from the TCHAR string in defined API encodeing */
static DWORD tchar2uni (        /* Returns a character in UTF-16 encoding (>=0x10000 on surrogate pair, 0xFFFFFFFF on decode error) */
        const TCHAR** str               /* Pointer to pointer to TCHAR string in configured encoding */
)
{
        DWORD uc;
        const TCHAR *p = *str;

#if FF_LFN_UNICODE == 1         /* UTF-16 input */
        WCHAR wc;

        uc = *p++;      /* Get an encoding unit */
        if (IsSurrogate(uc)) {  /* Surrogate? */
                wc = *p++;              /* Get low surrogate */
                if (!IsSurrogateH(uc) || !IsSurrogateL(wc)) return 0xFFFFFFFF;  /* Wrong surrogate? */
                uc = uc << 16 | wc;
        }

#elif FF_LFN_UNICODE == 2       /* UTF-8 input */
        BYTE tb;
        int nf;

        uc = (BYTE)*p++;        /* Get an encoding unit */
        if (uc & 0x80) {        /* Multiple byte code? */
                if        ((uc & 0xE0) == 0xC0) {       /* 2-byte sequence? */
                        uc &= 0x1F; nf = 1;
                } else if ((uc & 0xF0) == 0xE0) {       /* 3-byte sequence? */
                        uc &= 0x0F; nf = 2;
                } else if ((uc & 0xF8) == 0xF0) {       /* 4-byte sequence? */
                        uc &= 0x07; nf = 3;
                } else {                                                        /* Wrong sequence */
                        return 0xFFFFFFFF;
                }
                do {    /* Get and merge trailing bytes */
                        tb = (BYTE)*p++;
                        if ((tb & 0xC0) != 0x80) return 0xFFFFFFFF;     /* Wrong sequence? */
                        uc = uc << 6 | (tb & 0x3F);
                } while (--nf != 0);
                if (uc < 0x80 || IsSurrogate(uc) || uc >= 0x110000) return 0xFFFFFFFF;  /* Wrong code? */
                if (uc >= 0x010000) uc = 0xD800DC00 | ((uc - 0x10000) << 6 & 0x3FF0000) | (uc & 0x3FF); /* Make a surrogate pair if needed */
        }

#elif FF_LFN_UNICODE == 3       /* UTF-32 input */
        uc = (TCHAR)*p++;       /* Get a unit */
        if (uc >= 0x110000 || IsSurrogate(uc)) return 0xFFFFFFFF;       /* Wrong code? */
        if (uc >= 0x010000) uc = 0xD800DC00 | ((uc - 0x10000) << 6 & 0x3FF0000) | (uc & 0x3FF); /* Make a surrogate pair if needed */

#else           /* ANSI/OEM input */
        BYTE sb;
        WCHAR wc;

        wc = (BYTE)*p++;                        /* Get a byte */
        if (dbc_1st((BYTE)wc)) {        /* Is it a DBC 1st byte? */
                sb = (BYTE)*p++;                /* Get 2nd byte */
                if (!dbc_2nd(sb)) return 0xFFFFFFFF;    /* Invalid code? */
                wc = (wc << 8) + sb;    /* Make a DBC */
        }
        if (wc != 0) {
                wc = ff_oem2uni(wc, CODEPAGE);  /* ANSI/OEM ==> Unicode */
                if (wc == 0) return 0xFFFFFFFF; /* Invalid code? */
        }
        uc = wc;

#endif
        *str = p;       /* Next read pointer */
        return uc;
}


/* Store a Unicode char in defined API encoding */
static UINT put_utf (   /* Returns number of encoding units written (0:buffer overflow or wrong encoding) */
        DWORD chr,      /* UTF-16 encoded character (Surrogate pair if >=0x10000) */
        TCHAR* buf,     /* Output buffer */
        UINT szb        /* Size of the buffer */
)
{
#if FF_LFN_UNICODE == 1 /* UTF-16 output */
        WCHAR hs, wc;

        hs = (WCHAR)(chr >> 16);
        wc = (WCHAR)chr;
        if (hs == 0) {  /* Single encoding unit? */
                if (szb < 1 || IsSurrogate(wc)) return 0;       /* Buffer overflow or wrong code? */
                *buf = wc;
                return 1;
        }
        if (szb < 2 || !IsSurrogateH(hs) || !IsSurrogateL(wc)) return 0;        /* Buffer overflow or wrong surrogate? */
        *buf++ = hs;
        *buf++ = wc;
        return 2;

#elif FF_LFN_UNICODE == 2       /* UTF-8 output */
        DWORD hc;

        if (chr < 0x80) {       /* Single byte code? */
                if (szb < 1) return 0;  /* Buffer overflow? */
                *buf = (TCHAR)chr;
                return 1;
        }
        if (chr < 0x800) {      /* 2-byte sequence? */
                if (szb < 2) return 0;  /* Buffer overflow? */
                *buf++ = (TCHAR)(0xC0 | (chr >> 6 & 0x1F));
                *buf++ = (TCHAR)(0x80 | (chr >> 0 & 0x3F));
                return 2;
        }
        if (chr < 0x10000) {    /* 3-byte sequence? */
                if (szb < 3 || IsSurrogate(chr)) return 0;      /* Buffer overflow or wrong code? */
                *buf++ = (TCHAR)(0xE0 | (chr >> 12 & 0x0F));
                *buf++ = (TCHAR)(0x80 | (chr >> 6 & 0x3F));
                *buf++ = (TCHAR)(0x80 | (chr >> 0 & 0x3F));
                return 3;
        }
        /* 4-byte sequence */
        if (szb < 4) return 0;  /* Buffer overflow? */
        hc = ((chr & 0xFFFF0000) - 0xD8000000) >> 6;    /* Get high 10 bits */
        chr = (chr & 0xFFFF) - 0xDC00;                                  /* Get low 10 bits */
        if (hc >= 0x100000 || chr >= 0x400) return 0;   /* Wrong surrogate? */
        chr = (hc | chr) + 0x10000;
        *buf++ = (TCHAR)(0xF0 | (chr >> 18 & 0x07));
        *buf++ = (TCHAR)(0x80 | (chr >> 12 & 0x3F));
        *buf++ = (TCHAR)(0x80 | (chr >> 6 & 0x3F));
        *buf++ = (TCHAR)(0x80 | (chr >> 0 & 0x3F));
        return 4;

#elif FF_LFN_UNICODE == 3       /* UTF-32 output */
        DWORD hc;

        if (szb < 1) return 0;  /* Buffer overflow? */
        if (chr >= 0x10000) {   /* Out of BMP? */
                hc = ((chr & 0xFFFF0000) - 0xD8000000) >> 6;    /* Get high 10 bits */
                chr = (chr & 0xFFFF) - 0xDC00;                                  /* Get low 10 bits */
                if (hc >= 0x100000 || chr >= 0x400) return 0;   /* Wrong surrogate? */
                chr = (hc | chr) + 0x10000;
        }
        *buf++ = (TCHAR)chr;
        return 1;

#else                                           /* ANSI/OEM output */
        WCHAR wc;

        wc = ff_uni2oem(chr, CODEPAGE);
        if (wc >= 0x100) {      /* Is this a DBC? */
                if (szb < 2) return 0;
                *buf++ = (char)(wc >> 8);       /* Store DBC 1st byte */
                *buf++ = (TCHAR)wc;                     /* Store DBC 2nd byte */
                return 2;
        }
        if (wc == 0 || szb < 1) return 0;       /* Invalid character or buffer overflow? */
        *buf++ = (TCHAR)wc;                                     /* Store the character */
        return 1;
#endif
}
#endif  /* FF_USE_LFN */


#if FF_FS_REENTRANT
/*-----------------------------------------------------------------------*/
/* Request/Release grant to access the volume                            */
/*-----------------------------------------------------------------------*/

static int lock_volume (        /* 1:Ok, 0:timeout */
        FATFS* fs,                              /* Filesystem object to lock */
        int syslock                             /* System lock required */
)
{
        int rv;


#if FF_FS_LOCK
        rv = ff_mutex_take(fs->ldrv);   /* Lock the volume */
        if (rv && syslock) {                    /* System lock reqiered? */
                rv = ff_mutex_take(FF_VOLUMES); /* Lock the system */
                if (rv) {
                        SysLockVolume = fs->ldrv;
                        SysLock = 2;                            /* System lock succeeded */
                } else {
                        ff_mutex_give(fs->ldrv);        /* Failed system lock */
                }
        }
#else
        rv = syslock ? ff_mutex_take(fs->ldrv) : ff_mutex_take(fs->ldrv);       /* Lock the volume (this is to prevent compiler warning) */
#endif
        return rv;
}


static void unlock_volume (
        FATFS* fs,              /* Filesystem object */
        FRESULT res             /* Result code to be returned */
)
{
        if (fs && res != FR_NOT_ENABLED && res != FR_INVALID_DRIVE && res != FR_TIMEOUT) {
#if FF_FS_LOCK
                if (SysLock == 2 && SysLockVolume == fs->ldrv) {        /* Unlock system if it has been locked by this task */
                        SysLock = 1;
                        ff_mutex_give(FF_VOLUMES);
                }
#endif
                ff_mutex_give(fs->ldrv);        /* Unlock the volume */
        }
}

#endif



#if FF_FS_LOCK
/*-----------------------------------------------------------------------*/
/* File sharing control functions                                       */
/*-----------------------------------------------------------------------*/

static FRESULT chk_share (      /* Check if the file can be accessed */
        FF_DIR* dp,             /* Directory object pointing the file to be checked */
        int acc                 /* Desired access type (0:Read mode open, 1:Write mode open, 2:Delete or rename) */
)
{
        UINT i, be;

        /* Search open object table for the object */
        be = 0;
        for (i = 0; i < FF_FS_LOCK; i++) {
                if (Files[i].fs) {      /* Existing entry */
                        if (Files[i].fs == dp->obj.fs &&                /* Check if the object matches with an open object */
                                Files[i].clu == dp->obj.sclust &&
                                Files[i].ofs == dp->dptr) break;
                } else {                        /* Blank entry */
                        be = 1;
                }
        }
        if (i == FF_FS_LOCK) {  /* The object has not been opened */
                return (!be && acc != 2) ? FR_TOO_MANY_OPEN_FILES : FR_OK;      /* Is there a blank entry for new object? */
        }

        /* The object was opened. Reject any open against writing file and all write mode open */
        return (acc != 0 || Files[i].ctr == 0x100) ? FR_LOCKED : FR_OK;
}


static int enq_share (void)     /* Check if an entry is available for a new object */
{
        UINT i;

        for (i = 0; i < FF_FS_LOCK && Files[i].fs; i++) ;       /* Find a free entry */
        return (i == FF_FS_LOCK) ? 0 : 1;
}


static UINT inc_share ( /* Increment object open counter and returns its index (0:Internal error) */
        FF_DIR* dp,     /* Directory object pointing the file to register or increment */
        int acc         /* Desired access (0:Read, 1:Write, 2:Delete/Rename) */
)
{
        UINT i;


        for (i = 0; i < FF_FS_LOCK; i++) {      /* Find the object */
                if (Files[i].fs == dp->obj.fs
                 && Files[i].clu == dp->obj.sclust
                 && Files[i].ofs == dp->dptr) break;
        }

        if (i == FF_FS_LOCK) {                  /* Not opened. Register it as new. */
                for (i = 0; i < FF_FS_LOCK && Files[i].fs; i++) ;       /* Find a free entry */
                if (i == FF_FS_LOCK) return 0;  /* No free entry to register (int err) */
                Files[i].fs = dp->obj.fs;
                Files[i].clu = dp->obj.sclust;
                Files[i].ofs = dp->dptr;
                Files[i].ctr = 0;
        }

        if (acc >= 1 && Files[i].ctr) return 0; /* Access violation (int err) */

        Files[i].ctr = acc ? 0x100 : Files[i].ctr + 1;  /* Set semaphore value */

        return i + 1;   /* Index number origin from 1 */
}


static FRESULT dec_share (      /* Decrement object open counter */
        UINT i                  /* Semaphore index (1..) */
)
{
        UINT n;
        FRESULT res;


        if (--i < FF_FS_LOCK) { /* Index number origin from 0 */
                n = Files[i].ctr;
                if (n == 0x100) n = 0;  /* If write mode open, delete the object semaphore */
                if (n > 0) n--;                 /* Decrement read mode open count */
                Files[i].ctr = n;
                if (n == 0) {                   /* Delete the object semaphore if open count becomes zero */
                        Files[i].fs = 0;        /* Free the entry <<<If this memory write operation is not in atomic, FF_FS_REENTRANT == 1 and FF_VOLUMES > 1, there is a potential error in this process >>> */
                }
                res = FR_OK;
        } else {
                res = FR_INT_ERR;               /* Invalid index number */
        }
        return res;
}


static void clear_share (       /* Clear all lock entries of the volume */
        FATFS* fs
)
{
        UINT i;

        for (i = 0; i < FF_FS_LOCK; i++) {
                if (Files[i].fs == fs) Files[i].fs = 0;
        }
}

#endif  /* FF_FS_LOCK */



/*-----------------------------------------------------------------------*/
/* Move/Flush disk access window in the filesystem object                */
/*-----------------------------------------------------------------------*/
#if !FF_FS_READONLY
static FRESULT sync_window (    /* Returns FR_OK or FR_DISK_ERR */
        FATFS* fs                       /* Filesystem object */
)
{
        FRESULT res = FR_OK;


        if (fs->wflag) {        /* Is the disk access window dirty? */
                if (disk_write(fs->pdrv, fs->win, fs->winsect, 1) == RES_OK) {  /* Write it back into the volume */
                        fs->wflag = 0;  /* Clear window dirty flag */
                        if (fs->winsect - fs->fatbase < fs->fsize) {    /* Is it in the 1st FAT? */
                                if (fs->n_fats == 2) disk_write(fs->pdrv, fs->win, fs->winsect + fs->fsize, 1); /* Reflect it to 2nd FAT if needed */
                        }
                } else {
                        res = FR_DISK_ERR;
                }
        }
        return res;
}
#endif


static FRESULT move_window (    /* Returns FR_OK or FR_DISK_ERR */
        FATFS* fs,              /* Filesystem object */
        LBA_t sect              /* Sector LBA to make appearance in the fs->win[] */
)
{
        FRESULT res = FR_OK;


        if (sect != fs->winsect) {      /* Window offset changed? */
#if !FF_FS_READONLY
                res = sync_window(fs);          /* Flush the window */
#endif
                if (res == FR_OK) {                     /* Fill sector window with new data */
                        if (disk_read(fs->pdrv, fs->win, sect, 1) != RES_OK) {
                                sect = (LBA_t)0 - 1;    /* Invalidate window if read data is not valid */
                                res = FR_DISK_ERR;
                        }
                        fs->winsect = sect;
                }
        }
        return res;
}




#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* Synchronize filesystem and data on the storage                        */
/*-----------------------------------------------------------------------*/

static FRESULT sync_fs (        /* Returns FR_OK or FR_DISK_ERR */
        FATFS* fs               /* Filesystem object */
)
{
        FRESULT res;


        res = sync_window(fs);
        if (res == FR_OK) {
                if (fs->fsi_flag == 1) {        /* Allocation changed? */
                        fs->fsi_flag = 0;
                        if (fs->fs_type == FS_FAT32) {  /* FAT32: Update FSInfo sector */
                                /* Create FSInfo structure */
                                memset(fs->win, 0, sizeof fs->win);
                                st_32(fs->win + FSI_LeadSig, 0x41615252);               /* Leading signature */
                                st_32(fs->win + FSI_StrucSig, 0x61417272);              /* Structure signature */
                                st_32(fs->win + FSI_Free_Count, fs->free_clst); /* Number of free clusters */
                                st_32(fs->win + FSI_Nxt_Free, fs->last_clst);   /* Last allocated culuster */
                                st_32(fs->win + FSI_TrailSig, 0xAA550000);              /* Trailing signature */
                                disk_write(fs->pdrv, fs->win, fs->winsect = fs->volbase + 1, 1);        /* Write it into the FSInfo sector (Next to VBR) */
                        }
#if FF_FS_EXFAT
                        else if (fs->fs_type == FS_EXFAT) {     /* exFAT: Update PercInUse field in BPB */
                                if (disk_read(fs->pdrv, fs->win, fs->winsect = fs->volbase, 1) == RES_OK) {     /* Load VBR */
                                        BYTE perc_inuse = (fs->free_clst <= fs->n_fatent - 2) ? (BYTE)((QWORD)(fs->n_fatent - 2 - fs->free_clst) * 100 / (fs->n_fatent - 2)) : 0xFF;    /* Precent in use 0-100 or 0xFF(unknown) */

                                        if (fs->win[BPB_PercInUseEx] != perc_inuse) {   /* Write it back into VBR if needed */
                                                fs->win[BPB_PercInUseEx] = perc_inuse;
                                                disk_write(fs->pdrv, fs->win, fs->winsect, 1);
                                        }
                                }
                        }
#endif
                }
                /* Make sure that no pending write process in the lower layer */
                if (disk_ioctl(fs->pdrv, CTRL_SYNC, 0) != RES_OK) res = FR_DISK_ERR;
        }

        return res;
}

#endif



/*-----------------------------------------------------------------------*/
/* Get physical sector number from cluster number                        */
/*-----------------------------------------------------------------------*/

static LBA_t clst2sect (        /* !=0:Sector number, 0:Failed (invalid cluster#) */
        FATFS* fs,              /* Filesystem object */
        DWORD clst              /* Cluster# to be converted */
)
{
        clst -= 2;              /* Cluster number is origin from 2 */
        if (clst >= fs->n_fatent - 2) return 0;         /* Is it invalid cluster number? */
        return fs->database + (LBA_t)fs->csize * clst;  /* Start sector number of the cluster */
}




/*-----------------------------------------------------------------------*/
/* FAT access - Read value of an FAT entry                               */
/*-----------------------------------------------------------------------*/

static DWORD get_fat (          /* 0xFFFFFFFF:Disk error, 1:Internal error, 2..0x7FFFFFFF:Cluster status */
        FFOBJID* obj,   /* Corresponding object */
        DWORD clst              /* Cluster number to get the value */
)
{
        UINT wc, bc;
        DWORD val;
        FATFS *fs = obj->fs;


        if (clst < 2 || clst >= fs->n_fatent) { /* Check if in valid range */
                val = 1;        /* Internal error */

        } else {
                val = 0xFFFFFFFF;       /* Default value falls on disk error */

                switch (fs->fs_type) {
                case FS_FAT12 :
                        bc = (UINT)clst; bc += bc / 2;
                        if (move_window(fs, fs->fatbase + (bc / SS(fs))) != FR_OK) break;
                        wc = fs->win[bc++ % SS(fs)];            /* Get 1st byte of the entry */
                        if (move_window(fs, fs->fatbase + (bc / SS(fs))) != FR_OK) break;
                        wc |= fs->win[bc % SS(fs)] << 8;        /* Merge 2nd byte of the entry */
                        val = (clst & 1) ? (wc >> 4) : (wc & 0xFFF);    /* Adjust bit position */
                        break;

                case FS_FAT16 :
                        if (move_window(fs, fs->fatbase + (clst / (SS(fs) / 2))) != FR_OK) break;
                        val = ld_16(fs->win + clst * 2 % SS(fs));               /* Simple WORD array */
                        break;

                case FS_FAT32 :
                        if (move_window(fs, fs->fatbase + (clst / (SS(fs) / 4))) != FR_OK) break;
                        val = ld_32(fs->win + clst * 4 % SS(fs)) & 0x0FFFFFFF;  /* Simple DWORD array but mask out upper 4 bits */
                        break;
#if FF_FS_EXFAT
                case FS_EXFAT :
                        if ((obj->objsize != 0 && obj->sclust != 0) || obj->stat == 0) {        /* Object except root dir must have valid data length */
                                DWORD cofs = clst - obj->sclust;        /* Offset from start cluster */
                                DWORD clen = (DWORD)((LBA_t)((obj->objsize - 1) / SS(fs)) / fs->csize); /* Number of clusters - 1 */

                                if (obj->stat == 2 && cofs <= clen) {   /* Is it a contiguous chain? */
                                        val = (cofs == clen) ? 0x7FFFFFFF : clst + 1;   /* No data on the FAT, generate the value */
                                        break;
                                }
                                if (obj->stat == 3 && cofs < obj->n_cont) {     /* Is it in the 1st fragment? */
                                        val = clst + 1;         /* Generate the value */
                                        break;
                                }
                                if (obj->stat != 2) {   /* Get value from FAT if FAT chain is valid */
                                        if (obj->n_frag != 0) { /* Is it on the growing edge? */
                                                val = 0x7FFFFFFF;       /* Generate EOC */
                                        } else {
                                                if (move_window(fs, fs->fatbase + (clst / (SS(fs) / 4))) != FR_OK) break;
                                                val = ld_32(fs->win + clst * 4 % SS(fs)) & 0x7FFFFFFF;
                                        }
                                        break;
                                }
                        }
                        val = 1;        /* Internal error */
                        break;
#endif
                default:
                        val = 1;        /* Internal error */
                }
        }

        return val;
}




#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* FAT access - Change value of an FAT entry                             */
/*-----------------------------------------------------------------------*/

static FRESULT put_fat (        /* FR_OK(0):succeeded, !=0:error */
        FATFS* fs,              /* Corresponding filesystem object */
        DWORD clst,             /* FAT index number (cluster number) to be changed */
        DWORD val               /* New value to be set to the entry */
)
{
        UINT bc;
        BYTE *p;
        FRESULT res = FR_INT_ERR;


        if (clst >= 2 && clst < fs->n_fatent) { /* Check if in valid range */
                switch (fs->fs_type) {
                case FS_FAT12:
                        bc = (UINT)clst; bc += bc / 2;  /* bc: byte offset of the entry */
                        res = move_window(fs, fs->fatbase + (bc / SS(fs)));
                        if (res != FR_OK) break;
                        p = fs->win + bc++ % SS(fs);
                        *p = (clst & 1) ? ((*p & 0x0F) | ((BYTE)val << 4)) : (BYTE)val; /* Update 1st byte */
                        fs->wflag = 1;
                        res = move_window(fs, fs->fatbase + (bc / SS(fs)));
                        if (res != FR_OK) break;
                        p = fs->win + bc % SS(fs);
                        *p = (clst & 1) ? (BYTE)(val >> 4) : ((*p & 0xF0) | ((BYTE)(val >> 8) & 0x0F)); /* Update 2nd byte */
                        fs->wflag = 1;
                        break;

                case FS_FAT16:
                        res = move_window(fs, fs->fatbase + (clst / (SS(fs) / 2)));
                        if (res != FR_OK) break;
                        st_16(fs->win + clst * 2 % SS(fs), (WORD)val);  /* Simple WORD array */
                        fs->wflag = 1;
                        break;

                case FS_FAT32:
#if FF_FS_EXFAT
                case FS_EXFAT:
#endif
                        res = move_window(fs, fs->fatbase + (clst / (SS(fs) / 4)));
                        if (res != FR_OK) break;
                        if (!FF_FS_EXFAT || fs->fs_type != FS_EXFAT) {
                                val = (val & 0x0FFFFFFF) | (ld_32(fs->win + clst * 4 % SS(fs)) & 0xF0000000);
                        }
                        st_32(fs->win + clst * 4 % SS(fs), val);
                        fs->wflag = 1;
                        break;
                }
        }
        return res;
}

#endif /* !FF_FS_READONLY */




#if FF_FS_EXFAT && !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* exFAT: Accessing FAT and Allocation Bitmap                            */
/*-----------------------------------------------------------------------*/

/*--------------------------------------*/
/* Find a contiguous free cluster block */
/*--------------------------------------*/

static DWORD find_bitmap (      /* 0:Not found, 2..:Cluster block found, 0xFFFFFFFF:Disk error */
        FATFS* fs,      /* Filesystem object */
        DWORD clst,     /* Cluster number to scan from */
        DWORD ncl       /* Number of contiguous clusters to find (1..) */
)
{
        BYTE bm, bv;
        UINT i;
        DWORD val, scl, ctr;


        clst -= 2;      /* The first bit in the bitmap corresponds to cluster #2 */
        if (clst >= fs->n_fatent - 2) clst = 0;
        scl = val = clst; ctr = 0;
        for (;;) {
                if (move_window(fs, fs->bitbase + val / 8 / SS(fs)) != FR_OK) return 0xFFFFFFFF;
                i = val / 8 % SS(fs); bm = 1 << (val % 8);
                do {
                        do {
                                bv = fs->win[i] & bm; bm <<= 1;         /* Get bit value */
                                if (++val >= fs->n_fatent - 2) {        /* Next cluster (with wrap-around) */
                                        val = 0; bm = 0; i = SS(fs);
                                }
                                if (bv == 0) {  /* Is it a free cluster? */
                                        if (++ctr == ncl) return scl + 2;       /* Check if run length is sufficient for required */
                                } else {
                                        scl = val; ctr = 0;             /* Encountered a cluster in-use, restart to scan */
                                }
                                if (val == clst) return 0;      /* All cluster scanned? */
                        } while (bm != 0);
                        bm = 1;
                } while (++i < SS(fs));
        }
}


/*----------------------------------------*/
/* Set/Clear a block of allocation bitmap */
/*----------------------------------------*/

static FRESULT change_bitmap (
        FATFS* fs,      /* Filesystem object */
        DWORD clst,     /* Cluster number to change from */
        DWORD ncl,      /* Number of clusters to be changed */
        int bv          /* bit value to be set (0 or 1) */
)
{
        BYTE bm;
        UINT i;
        LBA_t sect;


        clst -= 2;      /* The first bit corresponds to cluster #2 */
        sect = fs->bitbase + clst / 8 / SS(fs); /* Sector address */
        i = clst / 8 % SS(fs);                                  /* Byte offset in the sector */
        bm = 1 << (clst % 8);                                   /* Bit mask in the byte */
        for (;;) {
                if (move_window(fs, sect++) != FR_OK) return FR_DISK_ERR;
                do {
                        do {
                                if (bv == (int)((fs->win[i] & bm) != 0)) return FR_INT_ERR;     /* Is the bit expected value? */
                                fs->win[i] ^= bm;       /* Flip the bit */
                                fs->wflag = 1;
                                if (--ncl == 0) return FR_OK;   /* All bits processed? */
                        } while (bm <<= 1);             /* Next bit */
                        bm = 1;
                } while (++i < SS(fs));         /* Next byte */
                i = 0;
        }
}


/*---------------------------------------------*/
/* Fill the first fragment of the FAT chain    */
/*---------------------------------------------*/

static FRESULT fill_first_frag (
        FFOBJID* obj    /* Pointer to the corresponding object */
)
{
        FRESULT res;
        DWORD cl, n;


        if (obj->stat == 3) {   /* Has the object been changed 'fragmented' in this session? */
                for (cl = obj->sclust, n = obj->n_cont; n; cl++, n--) { /* Create cluster chain on the FAT */
                        res = put_fat(obj->fs, cl, cl + 1);
                        if (res != FR_OK) return res;
                }
                obj->stat = 0;  /* Change status 'FAT chain is valid' */
        }
        return FR_OK;
}


/*---------------------------------------------*/
/* Fill the last fragment of the FAT chain     */
/*---------------------------------------------*/

static FRESULT fill_last_frag (
        FFOBJID* obj,   /* Pointer to the corresponding object */
        DWORD lcl,              /* Last cluster of the fragment */
        DWORD term              /* Value to set the last FAT entry */
)
{
        FRESULT res;


        while (obj->n_frag > 0) {       /* Create the chain of last fragment */
                res = put_fat(obj->fs, lcl - obj->n_frag + 1, (obj->n_frag > 1) ? lcl - obj->n_frag + 2 : term);
                if (res != FR_OK) return res;
                obj->n_frag--;
        }
        return FR_OK;
}

#endif  /* FF_FS_EXFAT && !FF_FS_READONLY */



#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* FAT handling - Remove a cluster chain                                 */
/*-----------------------------------------------------------------------*/

static FRESULT remove_chain (   /* FR_OK(0):succeeded, !=0:error */
        FFOBJID* obj,           /* Corresponding object */
        DWORD clst,                     /* Cluster to remove a chain from */
        DWORD pclst                     /* Previous cluster of clst (0 if entire chain) */
)
{
        FRESULT res = FR_OK;
        DWORD nxt;
        FATFS *fs = obj->fs;
#if FF_FS_EXFAT || FF_USE_TRIM
        DWORD scl = clst, ecl = clst;
#endif
#if FF_USE_TRIM
        LBA_t rt[2];
#endif

        if (clst < 2 || clst >= fs->n_fatent) return FR_INT_ERR;        /* Check if in valid range */

        /* Mark the previous cluster 'EOC' on the FAT if it exists */
        if (pclst != 0 && (!FF_FS_EXFAT || fs->fs_type != FS_EXFAT || obj->stat != 2)) {
                res = put_fat(fs, pclst, 0xFFFFFFFF);
                if (res != FR_OK) return res;
        }

        /* Remove the chain */
        do {
                nxt = get_fat(obj, clst);                       /* Get cluster status */
                if (nxt == 0) break;                            /* Empty cluster? */
                if (nxt == 1) return FR_INT_ERR;        /* Internal error? */
                if (nxt == 0xFFFFFFFF) return FR_DISK_ERR;      /* Disk error? */
                if (!FF_FS_EXFAT || fs->fs_type != FS_EXFAT) {
                        res = put_fat(fs, clst, 0);             /* Mark the cluster 'free' on the FAT */
                        if (res != FR_OK) return res;
                }
                if (fs->free_clst < fs->n_fatent - 2) { /* Update allocation information if it is valid */
                        fs->free_clst++;
                        fs->fsi_flag |= 1;
                }
#if FF_FS_EXFAT || FF_USE_TRIM
                if (ecl + 1 == nxt) {   /* Is next cluster contiguous? */
                        ecl = nxt;
                } else {                                /* End of contiguous cluster block */
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {
                                res = change_bitmap(fs, scl, ecl - scl + 1, 0); /* Mark the cluster block 'free' on the bitmap */
                                if (res != FR_OK) return res;
                        }
#endif
#if FF_USE_TRIM
                        rt[0] = clst2sect(fs, scl);                                     /* Start of data area to be freed */
                        rt[1] = clst2sect(fs, ecl) + fs->csize - 1;     /* End of data area to be freed */
                        disk_ioctl(fs->pdrv, CTRL_TRIM, rt);            /* Inform storage device that the data in the block may be erased */
#endif
                        scl = ecl = nxt;
                }
#endif
                clst = nxt;                                     /* Next cluster */
        } while (clst < fs->n_fatent);  /* Repeat until the last link */

#if FF_FS_EXFAT
        /* Some post processes for chain status */
        if (fs->fs_type == FS_EXFAT) {
                if (pclst == 0) {       /* Has the entire chain been removed? */
                        obj->stat = 0;          /* Change the chain status 'initial' */
                } else {
                        if (obj->stat == 0) {   /* Is it a fragmented chain from the beginning of this session? */
                                clst = obj->sclust;             /* Follow the chain to check if it gets contiguous */
                                while (clst != pclst) {
                                        nxt = get_fat(obj, clst);
                                        if (nxt < 2) return FR_INT_ERR;
                                        if (nxt == 0xFFFFFFFF) return FR_DISK_ERR;
                                        if (nxt != clst + 1) break;     /* Not contiguous? */
                                        clst++;
                                }
                                if (clst == pclst) {    /* Has the chain got contiguous again? */
                                        obj->stat = 2;          /* Change the chain status 'contiguous' */
                                }
                        } else {
                                if (obj->stat == 3 && pclst >= obj->sclust && pclst <= obj->sclust + obj->n_cont) {     /* Was the chain fragmented in this session and got contiguous again? */
                                        obj->stat = 2;  /* Change the chain status 'contiguous' */
                                }
                        }
                }
        }
#endif
        return FR_OK;
}




/*-----------------------------------------------------------------------*/
/* FAT handling - Stretch a chain or Create a new chain                  */
/*-----------------------------------------------------------------------*/

static DWORD create_chain (     /* 0:No free cluster, 1:Internal error, 0xFFFFFFFF:Disk error, >=2:New cluster# */
        FFOBJID* obj,           /* Corresponding object */
        DWORD clst                      /* Cluster# to stretch, 0:Create a new chain */
)
{
        DWORD cs, ncl, scl;
        FRESULT res;
        FATFS *fs = obj->fs;


        if (clst == 0) {        /* Create a new chain */
                scl = fs->last_clst;                            /* Suggested cluster to start to find */
                if (scl == 0 || scl >= fs->n_fatent) scl = 1;
        }
        else {                          /* Stretch a chain */
                cs = get_fat(obj, clst);                        /* Check the cluster status */
                if (cs < 2) return 1;                           /* Test for insanity */
                if (cs == 0xFFFFFFFF) return cs;        /* Test for disk error */
                if (cs < fs->n_fatent) return cs;       /* It is already followed by next cluster */
                scl = clst;                                                     /* Cluster to start to find */
        }
        if (fs->free_clst == 0) return 0;               /* No free cluster */

#if FF_FS_EXFAT
        if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                ncl = find_bitmap(fs, scl, 1);                          /* Find a free cluster */
                if (ncl == 0 || ncl == 0xFFFFFFFF) return ncl;  /* No free cluster or hard error? */
                res = change_bitmap(fs, ncl, 1, 1);                     /* Mark the cluster 'in use' */
                if (res == FR_INT_ERR) return 1;
                if (res == FR_DISK_ERR) return 0xFFFFFFFF;
                if (clst == 0) {                                                        /* Is it a new chain? */
                        obj->stat = 2;                                                  /* Set status 'contiguous' */
                } else {                                                                        /* It is a stretched chain */
                        if (obj->stat == 2 && ncl != scl + 1) { /* Is the chain got fragmented? */
                                obj->n_cont = scl - obj->sclust;        /* Set size of the contiguous part */
                                obj->stat = 3;                                          /* Change status 'just fragmented' */
                        }
                }
                if (obj->stat != 2) {   /* Is the file non-contiguous? */
                        if (ncl == clst + 1) {  /* Is the cluster next to previous one? */
                                obj->n_frag = obj->n_frag ? obj->n_frag + 1 : 2;        /* Increment size of last framgent */
                        } else {                                /* New fragment */
                                if (obj->n_frag == 0) obj->n_frag = 1;
                                res = fill_last_frag(obj, clst, ncl);   /* Fill last fragment on the FAT and link it to new one */
                                if (res == FR_OK) obj->n_frag = 1;
                        }
                }
        } else
#endif
        {       /* On the FAT/FAT32 volume */
                ncl = 0;
                if (scl == clst) {                                              /* Stretching an existing chain? */
                        ncl = scl + 1;                                          /* Test if next cluster is free */
                        if (ncl >= fs->n_fatent) ncl = 2;
                        cs = get_fat(obj, ncl);                         /* Get next cluster status */
                        if (cs == 1 || cs == 0xFFFFFFFF) return cs;     /* Test for error */
                        if (cs != 0) {                                          /* Not free? */
                                cs = fs->last_clst;                             /* Start at suggested cluster if it is valid */
                                if (cs >= 2 && cs < fs->n_fatent) scl = cs;
                                ncl = 0;
                        }
                }
                if (ncl == 0) { /* The new cluster cannot be contiguous and find another fragment */
                        ncl = scl;      /* Start cluster */
                        for (;;) {
                                ncl++;                                                  /* Next cluster */
                                if (ncl >= fs->n_fatent) {              /* Check wrap-around */
                                        ncl = 2;
                                        if (ncl > scl) return 0;        /* No free cluster found? */
                                }
                                cs = get_fat(obj, ncl);                 /* Get the cluster status */
                                if (cs == 0) break;                             /* Found a free cluster? */
                                if (cs == 1 || cs == 0xFFFFFFFF) return cs;     /* Test for error */
                                if (ncl == scl) return 0;               /* No free cluster found? */
                        }
                }
                res = put_fat(fs, ncl, 0xFFFFFFFF);             /* Mark the new cluster 'EOC' */
                if (res == FR_OK && clst != 0) {
                        res = put_fat(fs, clst, ncl);           /* Link it from the previous one if needed */
                }
        }

        if (res == FR_OK) {                     /* Update allocation information if the function succeeded */
                fs->last_clst = ncl;
                if (fs->free_clst > 0 && fs->free_clst <= fs->n_fatent - 2) {
                        fs->free_clst--;
                        fs->fsi_flag |= 1;
                }
        } else {
                ncl = (res == FR_DISK_ERR) ? 0xFFFFFFFF : 1;    /* Failed. Generate error status */
        }

        return ncl;             /* Return new cluster number or error status */
}

#endif /* !FF_FS_READONLY */




#if FF_USE_FASTSEEK
/*-----------------------------------------------------------------------*/
/* FAT handling - Convert offset into cluster with link map table        */
/*-----------------------------------------------------------------------*/

static DWORD clmt_clust (       /* <2:Error, >=2:Cluster number */
        FIL* fp,                /* Pointer to the file object */
        FSIZE_t ofs             /* File offset to be converted to cluster# */
)
{
        DWORD cl, ncl;
        DWORD *tbl;
        FATFS *fs = fp->obj.fs;


        tbl = fp->cltbl + 1;    /* Top of CLMT */
        cl = (DWORD)(ofs / SS(fs) / fs->csize); /* Cluster order from top of the file */
        for (;;) {
                ncl = *tbl++;                   /* Number of cluters in the fragment */
                if (ncl == 0) return 0; /* End of table? (error) */
                if (cl < ncl) break;    /* In this fragment? */
                cl -= ncl; tbl++;               /* Next fragment */
        }
        return cl + *tbl;       /* Return the cluster number */
}

#endif  /* FF_USE_FASTSEEK */




/*-----------------------------------------------------------------------*/
/* Directory handling - Fill a cluster with zeros                        */
/*-----------------------------------------------------------------------*/

#if !FF_FS_READONLY
static FRESULT dir_clear (      /* Returns FR_OK or FR_DISK_ERR */
        FATFS *fs,              /* Filesystem object */
        DWORD clst              /* Directory table to clear */
)
{
        LBA_t sect;
        UINT n, szb;
        BYTE *ibuf;


        if (sync_window(fs) != FR_OK) return FR_DISK_ERR;       /* Flush disk access window */
        sect = clst2sect(fs, clst);             /* Top of the cluster */
        fs->winsect = sect;                             /* Set window to top of the cluster */
        memset(fs->win, 0, sizeof fs->win);     /* Clear window buffer */
#if FF_USE_LFN == 3             /* Quick table clear by using multi-secter write */
        /* Allocate a temporary buffer */
        for (szb = ((DWORD)fs->csize * SS(fs) >= MAX_MALLOC) ? MAX_MALLOC : fs->csize * SS(fs), ibuf = 0; szb > SS(fs) && (ibuf = ff_memalloc(szb)) == 0; szb /= 2) ;
        if (szb > SS(fs)) {             /* Buffer allocated? */
                memset(ibuf, 0, szb);
                szb /= SS(fs);          /* Bytes -> Sectors */
                for (n = 0; n < fs->csize && disk_write(fs->pdrv, ibuf, sect + n, szb) == RES_OK; n += szb) ;   /* Fill the cluster with 0 */
                ff_memfree(ibuf);
        } else
#endif
        {
                ibuf = fs->win; szb = 1;        /* Use window buffer (many single-sector writes may take a time) */
                for (n = 0; n < fs->csize && disk_write(fs->pdrv, ibuf, sect + n, szb) == RES_OK; n += szb) ;   /* Fill the cluster with 0 */
        }
        return (n == fs->csize) ? FR_OK : FR_DISK_ERR;
}
#endif  /* !FF_FS_READONLY */




/*-----------------------------------------------------------------------*/
/* Directory handling - Set directory index                              */
/*-----------------------------------------------------------------------*/

static FRESULT dir_sdi (        /* FR_OK(0):succeeded, !=0:error */
        FF_DIR* dp,             /* Pointer to directory object */
        DWORD ofs               /* Offset of directory table */
)
{
        DWORD csz, clst;
        FATFS *fs = dp->obj.fs;


        if (ofs >= (DWORD)((FF_FS_EXFAT && fs->fs_type == FS_EXFAT) ? MAX_DIR_EX : MAX_DIR) || ofs % SZDIRE) {  /* Check range of offset and alignment */
                return FR_INT_ERR;
        }
        dp->dptr = ofs;                         /* Set current offset */
        clst = dp->obj.sclust;          /* Table start cluster (0:root) */
        if (clst == 0 && fs->fs_type >= FS_FAT32) {     /* Replace cluster# 0 with root cluster# */
                clst = (DWORD)fs->dirbase;
                if (FF_FS_EXFAT) dp->obj.stat = 0;      /* exFAT: Root dir has an FAT chain */
        }

        if (clst == 0) {        /* Static table (root-directory on the FAT volume) */
                if (ofs / SZDIRE >= fs->n_rootdir) return FR_INT_ERR;   /* Is index out of range? */
                dp->sect = fs->dirbase;

        } else {                        /* Dynamic table (sub-directory or root-directory on the FAT32/exFAT volume) */
                csz = (DWORD)fs->csize * SS(fs);        /* Bytes per cluster */
                while (ofs >= csz) {                            /* Follow cluster chain */
                        clst = get_fat(&dp->obj, clst);                         /* Get next cluster */
                        if (clst == 0xFFFFFFFF) return FR_DISK_ERR;     /* Disk error */
                        if (clst < 2 || clst >= fs->n_fatent) return FR_INT_ERR;        /* Reached to end of table or internal error */
                        ofs -= csz;
                }
                dp->sect = clst2sect(fs, clst);
        }
        dp->clust = clst;                                       /* Current cluster# */
        if (dp->sect == 0) return FR_INT_ERR;
        dp->sect += ofs / SS(fs);                       /* Sector# of the directory entry */
        dp->dir = fs->win + (ofs % SS(fs));     /* Pointer to the entry in the win[] */

        return FR_OK;
}




/*-----------------------------------------------------------------------*/
/* Directory handling - Move directory table index next                  */
/*-----------------------------------------------------------------------*/

static FRESULT dir_next (       /* FR_OK(0):succeeded, FR_NO_FILE:End of table, FR_DENIED:Could not stretch */
        FF_DIR* dp,                             /* Pointer to the directory object */
        int stretch                             /* 0: Do not stretch table, 1: Stretch table if needed */
)
{
        DWORD ofs, clst;
        FATFS *fs = dp->obj.fs;


        ofs = dp->dptr + SZDIRE;        /* Next entry */
        if (ofs >= (DWORD)((FF_FS_EXFAT && fs->fs_type == FS_EXFAT) ? MAX_DIR_EX : MAX_DIR)) dp->sect = 0;      /* Disable it if the offset reached the max value */
        if (dp->sect == 0) return FR_NO_FILE;   /* Report EOT if it has been disabled */

        if (ofs % SS(fs) == 0) {        /* Sector changed? */
                dp->sect++;                             /* Next sector */

                if (dp->clust == 0) {   /* Static table */
                        if (ofs / SZDIRE >= fs->n_rootdir) {    /* Report EOT if it reached end of static table */
                                dp->sect = 0; return FR_NO_FILE;
                        }
                }
                else {                                  /* Dynamic table */
                        if ((ofs / SS(fs) & (fs->csize - 1)) == 0) {    /* Cluster changed? */
                                clst = get_fat(&dp->obj, dp->clust);            /* Get next cluster */
                                if (clst <= 1) return FR_INT_ERR;                       /* Internal error */
                                if (clst == 0xFFFFFFFF) return FR_DISK_ERR;     /* Disk error */
                                if (clst >= fs->n_fatent) {                                     /* It reached end of dynamic table */
#if !FF_FS_READONLY
                                        if (!stretch) {                                                         /* If no stretch, report EOT */
                                                dp->sect = 0; return FR_NO_FILE;
                                        }
                                        clst = create_chain(&dp->obj, dp->clust);       /* Allocate a cluster */
                                        if (clst == 0) return FR_DENIED;                        /* No free cluster */
                                        if (clst == 1) return FR_INT_ERR;                       /* Internal error */
                                        if (clst == 0xFFFFFFFF) return FR_DISK_ERR;     /* Disk error */
                                        if (dir_clear(fs, clst) != FR_OK) return FR_DISK_ERR;   /* Clean up the stretched table */
                                        if (FF_FS_EXFAT) dp->obj.stat |= 4;                     /* exFAT: The directory has been stretched */
#else
                                        if (!stretch) dp->sect = 0;                                     /* (this line is to suppress compiler warning) */
                                        dp->sect = 0; return FR_NO_FILE;                        /* Report EOT */
#endif
                                }
                                dp->clust = clst;               /* Initialize data for new cluster */
                                dp->sect = clst2sect(fs, clst);
                        }
                }
        }
        dp->dptr = ofs;                                         /* Current entry */
        dp->dir = fs->win + ofs % SS(fs);       /* Pointer to the entry in the win[] */

        return FR_OK;
}




#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* Directory handling - Reserve a block of directory entries             */
/*-----------------------------------------------------------------------*/

static FRESULT dir_alloc (      /* FR_OK(0):succeeded, !=0:error */
        FF_DIR* dp,                             /* Pointer to the directory object */
        UINT n_ent                              /* Number of contiguous entries to allocate */
)
{
        FRESULT res;
        UINT n;
        FATFS *fs = dp->obj.fs;


        res = dir_sdi(dp, 0);
        if (res == FR_OK) {
                n = 0;
                do {
                        res = move_window(fs, dp->sect);
                        if (res != FR_OK) break;
#if FF_FS_EXFAT
                        if ((fs->fs_type == FS_EXFAT) ? (int)((dp->dir[XDIR_Type] & 0x80) == 0) : (int)(dp->dir[DIR_Name] == DDEM || dp->dir[DIR_Name] == 0)) { /* Is the entry free? */
#else
                        if (dp->dir[DIR_Name] == DDEM || dp->dir[DIR_Name] == 0) {      /* Is the entry free? */
#endif
                                if (++n == n_ent) break;        /* Is a block of contiguous free entries found? */
                        } else {
                                n = 0;                          /* Not a free entry, restart to search */
                        }
                        res = dir_next(dp, 1);  /* Next entry with table stretch enabled */
                } while (res == FR_OK);
        }

        if (res == FR_NO_FILE) res = FR_DENIED; /* No directory entry to allocate */
        return res;
}

#endif  /* !FF_FS_READONLY */




/*-----------------------------------------------------------------------*/
/* FAT: Directory handling - Load/Store start cluster number             */
/*-----------------------------------------------------------------------*/

static DWORD ld_clust ( /* Returns the top cluster value of the SFN entry */
        FATFS* fs,                      /* Pointer to the fs object */
        const BYTE* dir         /* Pointer to the key entry */
)
{
        DWORD cl;

        cl = ld_16(dir + DIR_FstClusLO);
        if (fs->fs_type == FS_FAT32) {
                cl |= (DWORD)ld_16(dir + DIR_FstClusHI) << 16;
        }

        return cl;
}


#if !FF_FS_READONLY
static void st_clust (
        FATFS* fs,      /* Pointer to the fs object */
        BYTE* dir,      /* Pointer to the key entry */
        DWORD cl        /* Value to be set */
)
{
        st_16(dir + DIR_FstClusLO, (WORD)cl);
        if (fs->fs_type == FS_FAT32) {
                st_16(dir + DIR_FstClusHI, (WORD)(cl >> 16));
        }
}
#endif



#if FF_USE_LFN
/*--------------------------------------------------------*/
/* FAT-LFN: Compare a part of file name with an LFN entry */
/*--------------------------------------------------------*/

static int cmp_lfn (            /* 1:matched, 0:not matched */
        const WCHAR* lfnbuf,    /* Pointer to the LFN to be compared */
        BYTE* dir                               /* Pointer to the LFN entry */
)
{
        UINT ni, di;
        WCHAR pchr, chr;


        if (ld_16(dir + LDIR_FstClusLO) != 0) return 0; /* Check if LDIR_FstClusLO is 0 */

        ni = (UINT)((dir[LDIR_Ord] & 0x3F) - 1) * 13;   /* Offset in the name to be compared */

        for (pchr = 1, di = 0; di < 13; di++) { /* Process all characters in the entry */
                chr = ld_16(dir + LfnOfs[di]);          /* Pick a character from the entry */
                if (pchr != 0) {
                        if (ni >= FF_MAX_LFN + 1 || ff_wtoupper(chr) != ff_wtoupper(lfnbuf[ni++])) {    /* Compare it with name */
                                return 0;                                       /* Not matched */
                        }
                        pchr = chr;
                } else {
                        if (chr != 0xFFFF) return 0;    /* Check filler */
                }
        }

        if ((dir[LDIR_Ord] & LLEF) && pchr && lfnbuf[ni]) return 0;     /* Last name segment matched but different length */

        return 1;               /* The part of LFN matched */
}


#if FF_FS_MINIMIZE <= 1 || FF_FS_RPATH >= 2 || FF_USE_LABEL || FF_FS_EXFAT
/*-----------------------------------------------------*/
/* FAT-LFN: Pick a part of file name from an LFN entry */
/*-----------------------------------------------------*/

static int pick_lfn (   /* 1:succeeded, 0:buffer overflow or invalid LFN entry */
        WCHAR* lfnbuf,          /* Pointer to the name buffer to be stored */
        const BYTE* dir         /* Pointer to the LFN entry */
)
{
        UINT ni, di;
        WCHAR pchr, chr;


        if (ld_16(dir + LDIR_FstClusLO) != 0) return 0; /* Check if LDIR_FstClusLO is 0 */

        ni = (UINT)((dir[LDIR_Ord] & ~LLEF) - 1) * 13;  /* Offset in the name buffer */

        for (pchr = 1, di = 0; di < 13; di++) {         /* Process all characters in the entry */
                chr = ld_16(dir + LfnOfs[di]);                  /* Pick a character from the entry */
                if (pchr != 0) {
                        if (ni >= FF_MAX_LFN + 1) return 0;     /* Buffer overflow? */
                        lfnbuf[ni++] = pchr = chr;                      /* Store it */
                } else {
                        if (chr != 0xFFFF) return 0;            /* Check filler */
                }
        }

        if (dir[LDIR_Ord] & LLEF && pchr != 0) {        /* Put terminator if it is the last LFN part and not terminated */
                if (ni >= FF_MAX_LFN + 1) return 0;             /* Buffer overflow? */
                lfnbuf[ni] = 0;
        }

        return 1;               /* The part of LFN is valid */
}
#endif


#if !FF_FS_READONLY
/*-----------------------------------------*/
/* FAT-LFN: Create an entry of LFN entries */
/*-----------------------------------------*/

static void put_lfn (
        const WCHAR* lfn,       /* Pointer to the LFN */
        BYTE* dir,                      /* Pointer to the LFN entry to be created */
        BYTE ord,                       /* LFN order (1-20) */
        BYTE sum                        /* Checksum of the corresponding SFN */
)
{
        UINT ni, di;
        WCHAR chr;


        dir[LDIR_Chksum] = sum;                 /* Set checksum */
        dir[LDIR_Attr] = AM_LFN;                /* Set attribute */
        dir[LDIR_Type] = 0;
        st_16(dir + LDIR_FstClusLO, 0);

        ni = (UINT)(ord - 1) * 13;              /* Offset in the name */
        di = chr = 0;
        do {    /* Fill the directory entry */
                if (chr != 0xFFFF) chr = lfn[ni++];     /* Get an effective character */
                st_16(dir + LfnOfs[di], chr);   /* Set it */
                if (chr == 0) chr = 0xFFFF;             /* Padding characters after the terminator */
        } while (++di < 13);
        if (chr == 0xFFFF || !lfn[ni]) ord |= LLEF;     /* Last LFN part is the start of an enrty set */
        dir[LDIR_Ord] = ord;                    /* Set order in the entry set */
}

#endif  /* !FF_FS_READONLY */
#endif  /* FF_USE_LFN */



#if FF_USE_LFN && !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* FAT-LFN: Create a Numbered SFN                                        */
/*-----------------------------------------------------------------------*/

static void gen_numname (
        BYTE* dst,                      /* Pointer to the buffer to store numbered SFN */
        const BYTE* src,        /* Pointer to SFN in directory form */
        const WCHAR* lfn,       /* Pointer to LFN */
        WORD seq                        /* Sequence number */
)
{
        BYTE ns[8], c;
        UINT i, j;


        memcpy(dst, src, 11);   /* Prepare the SFN to be modified */

        if (seq > 5) {  /* In case of many collisions, generate a hash number instead of sequential number */
                WCHAR wc;
                DWORD crc_sreg = seq;

                while (*lfn) {  /* Create a CRC value as a hash of LFN */
                        wc = *lfn++;
                        for (i = 0; i < 16; i++) {
                                crc_sreg = (crc_sreg << 1) + (wc & 1);
                                wc >>= 1;
                                if (crc_sreg & 0x10000) crc_sreg ^= 0x11021;
                        }
                }
                seq = (WORD)crc_sreg;
        }

        /* Make suffix (~ + 4-digit hexadecimal) */
        i = 7;
        do {
                c = (BYTE)((seq % 16) + '0'); seq /= 16;
                if (c > '9') c += 7;
                ns[i--] = c;
        } while (i && seq);
        ns[i] = '~';

        /* Append the suffix to the SFN body */
        for (j = 0; j < i && dst[j] != ' '; j++) {      /* Find the offset to append */
                if (dbc_1st(dst[j])) {  /* To avoid DBC break up */
                        if (j == i - 1) break;
                        j++;
                }
        }
        do {    /* Append the suffix */
                dst[j++] = (i < 8) ? ns[i++] : ' ';
        } while (j < 8);
}
#endif  /* FF_USE_LFN && !FF_FS_READONLY */



#if FF_USE_LFN
/*-----------------------------------------------------------------------*/
/* FAT-LFN: Calculate checksum of an SFN entry                           */
/*-----------------------------------------------------------------------*/

static BYTE sum_sfn (
        const BYTE* dir         /* Pointer to the SFN entry */
)
{
        BYTE sum = 0;
        UINT n = 11;

        do {
                sum = (sum >> 1) + (sum << 7) + *dir++;
        } while (--n);
        return sum;
}

#endif  /* FF_USE_LFN */



#if FF_FS_EXFAT
/*-----------------------------------------------------------------------*/
/* exFAT: Checksum                                                       */
/*-----------------------------------------------------------------------*/

static WORD xdir_sum (  /* Get checksum of the directoly entry block */
        const BYTE* dir         /* Directory entry block to be calculated */
)
{
        UINT i, szblk;
        WORD sum;


        szblk = ((UINT)dir[XDIR_NumSec] + 1) * SZDIRE;  /* Number of bytes of the entry block */
        for (i = sum = 0; i < szblk; i++) {
                if (i == XDIR_SetSum) { /* Skip 2-byte sum field */
                        i++;
                } else {
                        sum = ((sum & 1) ? 0x8000 : 0) + (sum >> 1) + dir[i];
                }
        }
        return sum;
}



static WORD xname_sum ( /* Get check sum (to be used as hash) of the file name */
        const WCHAR* name       /* File name to be calculated */
)
{
        WCHAR chr;
        WORD sum = 0;


        while ((chr = *name++) != 0) {
                chr = (WCHAR)ff_wtoupper(chr);          /* File name needs to be up-case converted */
                sum = ((sum & 1) ? 0x8000 : 0) + (sum >> 1) + (chr & 0xFF);
                sum = ((sum & 1) ? 0x8000 : 0) + (sum >> 1) + (chr >> 8);
        }
        return sum;
}


#if !FF_FS_READONLY && FF_USE_MKFS
static DWORD xsum32 (   /* Returns 32-bit checksum */
        BYTE  dat,                      /* Byte to be calculated (byte-by-byte processing) */
        DWORD sum                       /* Previous sum value */
)
{
        sum = ((sum & 1) ? 0x80000000 : 0) + (sum >> 1) + dat;
        return sum;
}
#endif



/*------------------------------------*/
/* exFAT: Get a directory entry block */
/*------------------------------------*/

static FRESULT load_xdir (      /* FR_INT_ERR: invalid entry block */
        FF_DIR* dp                                      /* Reading directory object pointing top of the entry block to load */
)
{
        FRESULT res;
        UINT i, sz_ent;
        BYTE *dirb = dp->obj.fs->dirbuf;        /* Pointer to the on-memory directory entry block 85+C0+C1s */


        /* Load file-directory entry */
        res = move_window(dp->obj.fs, dp->sect);
        if (res != FR_OK) return res;
        if (dp->dir[XDIR_Type] != ET_FILEDIR) return FR_INT_ERR;        /* Invalid order? */
        memcpy(dirb + 0 * SZDIRE, dp->dir, SZDIRE);
        sz_ent = ((UINT)dirb[XDIR_NumSec] + 1) * SZDIRE;        /* Size of this entry block */
        if (sz_ent < 3 * SZDIRE || sz_ent > 19 * SZDIRE) return FR_INT_ERR;     /* Invalid block size? */

        /* Load stream extension entry */
        res = dir_next(dp, 0);
        if (res == FR_NO_FILE) res = FR_INT_ERR;        /* It cannot be */
        if (res != FR_OK) return res;
        res = move_window(dp->obj.fs, dp->sect);
        if (res != FR_OK) return res;
        if (dp->dir[XDIR_Type] != ET_STREAM) return FR_INT_ERR; /* Invalid order? */
        memcpy(dirb + 1 * SZDIRE, dp->dir, SZDIRE);
        if (MAXDIRB(dirb[XDIR_NumName]) > sz_ent) return FR_INT_ERR;    /* Invalid block size for the name? */

        /* Load file name entries */
        i = 2 * SZDIRE; /* Name offset to load */
        do {
                res = dir_next(dp, 0);
                if (res == FR_NO_FILE) res = FR_INT_ERR;        /* It cannot be */
                if (res != FR_OK) return res;
                res = move_window(dp->obj.fs, dp->sect);
                if (res != FR_OK) return res;
                if (dp->dir[XDIR_Type] != ET_FILENAME) return FR_INT_ERR;       /* Invalid order? */
                if (i < MAXDIRB(FF_MAX_LFN)) memcpy(dirb + i, dp->dir, SZDIRE); /* Load name entries only if the object is accessible */
        } while ((i += SZDIRE) < sz_ent);

        /* Sanity check (do it for only accessible object) */
        if (i <= MAXDIRB(FF_MAX_LFN)) {
                if (xdir_sum(dirb) != ld_16(dirb + XDIR_SetSum)) return FR_INT_ERR;
        }

        return FR_OK;
}


/*------------------------------------------------------------------*/
/* exFAT: Initialize object allocation info with loaded entry block */
/*------------------------------------------------------------------*/

static void init_alloc_info (
        FFOBJID* dobj,  /* Object allocation information to be initialized */
        FF_DIR* sdir            /* Additional source about containing direcotry */
)
{
        FATFS *fs = dobj->fs;


        if (sdir) {     /* Initialize the containing directory. This block needs to precede the followings. */
                dobj->c_scl = sdir->obj.sclust;
                dobj->c_size = ((DWORD)sdir->obj.objsize & 0xFFFFFF00) | sdir->obj.stat;
                dobj->c_ofs = sdir->blk_ofs;
        }
        dobj->sclust = ld_32(fs->dirbuf + XDIR_FstClus);        /* Start cluster */
        dobj->objsize = ld_64(fs->dirbuf + XDIR_FileSize);      /* Size */
        dobj->stat = fs->dirbuf[XDIR_GenFlags] & 2;                     /* Allocation status */
        dobj->n_frag = 0;                                                                       /* No last fragment info */
}



#if !FF_FS_READONLY || FF_FS_RPATH
/*------------------------------------------------*/
/* exFAT: Load the object's directory entry block */
/*------------------------------------------------*/

static FRESULT load_obj_xdir (
        FF_DIR* dp,                     /* Blank directory object to be used to access containing directory */
        const FFOBJID* obj      /* Object with its containing directory information */
)
{
        FRESULT res;

        /* Open object containing directory */
        dp->obj.fs = obj->fs;
        dp->obj.sclust = obj->c_scl;
        dp->obj.stat = (BYTE)obj->c_size;
        dp->obj.objsize = obj->c_size & 0xFFFFFF00;
        dp->obj.n_frag = 0;
        dp->blk_ofs = obj->c_ofs;

        res = dir_sdi(dp, dp->blk_ofs); /* Goto object's entry block */
        if (res == FR_OK) {
                res = load_xdir(dp);            /* Load the object's entry block */
        }
        return res;
}
#endif


#if !FF_FS_READONLY
/*----------------------------------------*/
/* exFAT: Store the directory entry block */
/*----------------------------------------*/

static FRESULT store_xdir (
        FF_DIR* dp                              /* Pointer to the directory object */
)
{
        FRESULT res;
        UINT nent;
        BYTE *dirb = dp->obj.fs->dirbuf;        /* Pointer to the entry set 85+C0+C1s */


        st_16(dirb + XDIR_SetSum, xdir_sum(dirb));      /* Create check sum */

        /* Store the entry set to the directory */
        nent = dirb[XDIR_NumSec] + 1;   /* Number of entries */
        res = dir_sdi(dp, dp->blk_ofs); /* Top of the entry set */
        while (res == FR_OK) {
                /* Set an entry to the directory */
                res = move_window(dp->obj.fs, dp->sect);
                if (res != FR_OK) break;
                memcpy(dp->dir, dirb, SZDIRE);
                dp->obj.fs->wflag = 1;

                if (--nent == 0) break; /* All done? */
                dirb += SZDIRE;
                res = dir_next(dp, 0);  /* Next entry */
        }
        return (res == FR_OK || res == FR_DISK_ERR) ? res : FR_INT_ERR;
}



/*-------------------------------------------*/
/* exFAT: Create a new directory entry block */
/*-------------------------------------------*/

static void create_xdir (
        BYTE* dirb,                     /* Pointer to the directory entry block buffer */
        const WCHAR* lfn        /* Pointer to the object name */
)
{
        UINT i;
        BYTE n_c1, nlen;
        WCHAR chr;


        /* Create file-directory and stream-extension entry (1st and 2nd entry) */
        memset(dirb, 0, 2 * SZDIRE);
        dirb[0 * SZDIRE + XDIR_Type] = ET_FILEDIR;
        dirb[1 * SZDIRE + XDIR_Type] = ET_STREAM;

        /* Create file name entries (3rd enrty and follows) */
        i = SZDIRE * 2; /* Top of file name entries */
        nlen = n_c1 = 0; chr = 1;
        do {
                dirb[i++] = ET_FILENAME; dirb[i++] = 0;
                do {    /* Fill name field */
                        if (chr != 0 && (chr = lfn[nlen]) != 0) nlen++; /* Get a character if exist */
                        st_16(dirb + i, chr);   /* Store it */
                        i += 2;
                } while (i % SZDIRE != 0);
                n_c1++;
        } while (lfn[nlen]);    /* Fill next C1 entry if any char follows */

        dirb[XDIR_NumName] = nlen;              /* Set name length */
        dirb[XDIR_NumSec] = 1 + n_c1;   /* Set secondary count (C0 + C1s) */
        st_16(dirb + XDIR_NameHash, xname_sum(lfn));    /* Set name hash */
}

#endif  /* !FF_FS_READONLY */
#endif  /* FF_FS_EXFAT */



#if FF_FS_MINIMIZE <= 1 || FF_FS_RPATH >= 2 || FF_USE_LABEL || FF_FS_EXFAT
/*-----------------------------------------------------------------------*/
/* Read an object from the directory                                     */
/*-----------------------------------------------------------------------*/

#define DIR_READ_FILE(dp) dir_read(dp, 0)
#define DIR_READ_LABEL(dp) dir_read(dp, 1)

static FRESULT dir_read (
        FF_DIR* dp,             /* Pointer to the directory object */
        int vol                 /* Filtered by 0:file/directory or 1:volume label */
)
{
        FRESULT res = FR_NO_FILE;
        FATFS *fs = dp->obj.fs;
        BYTE attr, et;
#if FF_USE_LFN
        BYTE ord = 0xFF, sum = 0xFF;
#endif

        while (dp->sect) {
                res = move_window(fs, dp->sect);
                if (res != FR_OK) break;
                et = dp->dir[DIR_Name]; /* Test for the entry type */
                if (et == 0) {
                        res = FR_NO_FILE; break; /* Reached to end of the directory */
                }
#if FF_FS_EXFAT
                if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                        if (FF_USE_LABEL && vol) {
                                if (et == ET_VLABEL) break;     /* Volume label entry? */
                        } else {
                                if (et == ET_FILEDIR) {         /* Start of the file entry block? */
                                        dp->blk_ofs = dp->dptr; /* Get location of the block */
                                        res = load_xdir(dp);    /* Load the entry block */
                                        if (res == FR_OK) {
                                                dp->obj.attr = fs->dirbuf[XDIR_Attr] & AM_MASK; /* Get attribute */
                                        }
                                        break;
                                }
                        }
                } else
#endif
                {       /* On the FAT/FAT32 volume */
                        dp->obj.attr = attr = dp->dir[DIR_Attr] & AM_MASK;      /* Get attribute */
#if FF_USE_LFN          /* LFN configuration */
                        if (et == DDEM || et == '.' || (int)((attr & ~AM_ARC) == AM_VOL) != vol) {      /* An entry without valid data */
                                ord = 0xFF;
                        } else {
                                if (attr == AM_LFN) {   /* An LFN entry is found */
                                        if (et & LLEF) {                /* Is it start of an LFN sequence? */
                                                sum = dp->dir[LDIR_Chksum];
                                                et &= (BYTE)~LLEF; ord = et;
                                                dp->blk_ofs = dp->dptr;
                                        }
                                        /* Check LFN validity and capture it */
                                        ord = (et == ord && sum == dp->dir[LDIR_Chksum] && pick_lfn(fs->lfnbuf, dp->dir)) ? ord - 1 : 0xFF;
                                } else {                                /* An SFN entry is found */
                                        if (ord != 0 || sum != sum_sfn(dp->dir)) {      /* Is there a valid LFN? */
                                                dp->blk_ofs = 0xFFFFFFFF;       /* It has no LFN. */
                                        }
                                        break;
                                }
                        }
#else           /* Non LFN configuration */
                        if (et != DDEM && et != '.' && attr != AM_LFN && (int)((attr & ~AM_ARC) == AM_VOL) == vol) {    /* Is it a valid entry? */
                                break;
                        }
#endif
                }
                res = dir_next(dp, 0);          /* Next entry */
                if (res != FR_OK) break;
        }

        if (res != FR_OK) dp->sect = 0;         /* Terminate the read operation on error or EOT */
        return res;
}

#endif  /* FF_FS_MINIMIZE <= 1 || FF_USE_LABEL || FF_FS_RPATH >= 2 */



/*-----------------------------------------------------------------------*/
/* Directory handling - Find an object in the directory                  */
/*-----------------------------------------------------------------------*/

static FRESULT dir_find (       /* FR_OK(0):succeeded, !=0:error */
        FF_DIR* dp                                      /* Pointer to the directory object with the file name */
)
{
        FRESULT res;
        FATFS *fs = dp->obj.fs;
        BYTE et;
#if FF_USE_LFN
        BYTE attr, ord, sum;
#endif

        res = dir_sdi(dp, 0);                   /* Rewind directory object */
        if (res != FR_OK) return res;
#if FF_FS_EXFAT
        if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                BYTE nc;
                UINT di, ni;
                WORD hash = xname_sum(fs->lfnbuf);              /* Hash value of the name to find */

                while ((res = DIR_READ_FILE(dp)) == FR_OK) {    /* Read an item */
#if FF_MAX_LFN < 255
                        if (fs->dirbuf[XDIR_NumName] > FF_MAX_LFN) continue;            /* Skip comparison if inaccessible object name */
#endif
                        if (ld_16(fs->dirbuf + XDIR_NameHash) != hash) continue;        /* Skip comparison if hash mismatched */
                        for (nc = fs->dirbuf[XDIR_NumName], di = SZDIRE * 2, ni = 0; nc; nc--, di += 2, ni++) { /* Compare the name */
                                if ((di % SZDIRE) == 0) di += 2;
                                if (ff_wtoupper(ld_16(fs->dirbuf + di)) != ff_wtoupper(fs->lfnbuf[ni])) break;
                        }
                        if (nc == 0 && !fs->lfnbuf[ni]) break;  /* Name matched? */
                }
                return res;
        }
#endif
        /* On the FAT/FAT32 volume */
#if FF_USE_LFN
        ord = sum = 0xFF; dp->blk_ofs = 0xFFFFFFFF;     /* Reset LFN sequence */
#endif
        do {
                res = move_window(fs, dp->sect);
                if (res != FR_OK) break;
                et = dp->dir[DIR_Name];         /* Entry type */
                if (et == 0) { res = FR_NO_FILE; break; }       /* Reached end of directory table */
#if FF_USE_LFN          /* LFN configuration */
                dp->obj.attr = attr = dp->dir[DIR_Attr] & AM_MASK;
                if (et == DDEM || ((attr & AM_VOL) && attr != AM_LFN)) {        /* An entry without valid data */
                        ord = 0xFF; dp->blk_ofs = 0xFFFFFFFF;   /* Reset LFN sequence */
                } else {
                        if (attr == AM_LFN) {                   /* Is it an LFN entry? */
                                if (!(dp->fn[NSFLAG] & NS_NOLFN)) {
                                        if (et & LLEF) {                /* Is it start of an entry set? */
                                                et &= (BYTE)~LLEF;
                                                ord = et;                                       /* Number of LFN entries */
                                                dp->blk_ofs = dp->dptr;         /* Start offset of LFN */
                                                sum = dp->dir[LDIR_Chksum];     /* Sum of the SFN */
                                        }
                                        /* Check validity of the LFN entry and compare it with given name */
                                        ord = (et == ord && sum == dp->dir[LDIR_Chksum] && cmp_lfn(fs->lfnbuf, dp->dir)) ? ord - 1 : 0xFF;
                                }
                        } else {                                        /* SFN entry */
                                if (ord == 0 && sum == sum_sfn(dp->dir)) break; /* LFN matched? */
                                if (!(dp->fn[NSFLAG] & NS_LOSS) && !memcmp(dp->dir, dp->fn, 11)) break; /* SFN matched? */
                                ord = 0xFF; dp->blk_ofs = 0xFFFFFFFF;   /* Not matched, reset LFN sequence */
                        }
                }
#else           /* Non LFN configuration */
                dp->obj.attr = dp->dir[DIR_Attr] & AM_MASK;
                if (!(dp->dir[DIR_Attr] & AM_VOL) && !memcmp(dp->dir, dp->fn, 11)) break;       /* Is it a valid entry? */
#endif
                res = dir_next(dp, 0);  /* Next entry */
        } while (res == FR_OK);

        return res;
}




#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* Register an object to the directory                                   */
/*-----------------------------------------------------------------------*/

static FRESULT dir_register (   /* FR_OK:succeeded, FR_DENIED:no free entry or too many SFN collision, FR_DISK_ERR:disk error */
        FF_DIR* dp                                              /* Target directory with object name to be created */
)
{
        FRESULT res;
        FATFS *fs = dp->obj.fs;
#if FF_USE_LFN          /* LFN configuration */
        UINT n, len, n_ent;
        BYTE sn[12];


        if (dp->fn[NSFLAG] & (NS_DOT | NS_NONAME)) return FR_INVALID_NAME;      /* Check name validity */
        for (len = 0; fs->lfnbuf[len]; len++) ; /* Get lfn length */

#if FF_FS_EXFAT
        if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                n_ent = (len + 14) / 15 + 2;    /* Number of entries to allocate (85+C0+C1s) */
                res = dir_alloc(dp, n_ent);             /* Allocate directory entries */
                if (res != FR_OK) return res;
                dp->blk_ofs = dp->dptr - SZDIRE * (n_ent - 1);  /* Set the allocated entry block offset */

                if (dp->obj.stat & 4) {                 /* Has the directory been stretched by new allocation? */
                        dp->obj.stat &= ~4;
                        res = fill_first_frag(&dp->obj);        /* Fill the first fragment on the FAT if needed */
                        if (res != FR_OK) return res;
                        res = fill_last_frag(&dp->obj, dp->clust, 0xFFFFFFFF);  /* Fill the last fragment on the FAT if needed */
                        if (res != FR_OK) return res;
                        if (dp->obj.sclust != 0) {              /* Is it a sub-directory? */
                                FF_DIR dj;

                                res = load_obj_xdir(&dj, &dp->obj);     /* Load the object status */
                                if (res != FR_OK) return res;
                                dp->obj.objsize += (DWORD)fs->csize * SS(fs);           /* Increase the directory size by cluster size */
                                st_64(fs->dirbuf + XDIR_FileSize, dp->obj.objsize);
                                st_64(fs->dirbuf + XDIR_ValidFileSize, dp->obj.objsize);
                                fs->dirbuf[XDIR_GenFlags] = dp->obj.stat | 1;   /* Update the allocation status */
                                res = store_xdir(&dj);                          /* Store the object status */
                                if (res != FR_OK) return res;
#if FF_FS_RPATH /* Refrect changes to the current dir chain if the stretched dir is in it */
                                for (n = 1; n <= fs->xcwds.depth && dp->obj.sclust != fs->xcwds.tbl[n].d_scl; n++) ;    /* Check if the dir is in the current dir path */
                                if (n <= fs->xcwds.depth) {             /* If exist, update it */
                                        fs->xcwds.tbl[n].d_size = (DWORD)dp->obj.objsize | dp->obj.stat;
                                }
#endif
                        }
                }

                create_xdir(fs->dirbuf, fs->lfnbuf);    /* Create on-memory directory block to be written later */
                return FR_OK;
        }
#endif
        /* On the FAT/FAT32 volume */
        memcpy(sn, dp->fn, 12);
        if (sn[NSFLAG] & NS_LOSS) {                     /* When LFN is out of 8.3 format, generate a numbered name */
                dp->fn[NSFLAG] = NS_NOLFN;              /* Find only SFN */
                for (n = 1; n < 100; n++) {
                        gen_numname(dp->fn, sn, fs->lfnbuf, (WORD)n);   /* Generate a numbered name */
                        res = dir_find(dp);                             /* Check if the name collides with existing SFN */
                        if (res != FR_OK) break;
                }
                if (n == 100) return FR_DENIED;         /* Abort if too many collisions */
                if (res != FR_NO_FILE) return res;      /* Abort if the result is other than 'not collided' */
                dp->fn[NSFLAG] = sn[NSFLAG];
        }

        /* Create an SFN with/without LFNs. */
        n_ent = (sn[NSFLAG] & NS_LFN) ? (len + 12) / 13 + 1 : 1;        /* Number of entries to allocate */
        res = dir_alloc(dp, n_ent);             /* Allocate entries */
        if (res == FR_OK && --n_ent) {  /* Set LFN entry if needed */
                res = dir_sdi(dp, dp->dptr - n_ent * SZDIRE);
                if (res == FR_OK) {
                        BYTE sum = sum_sfn(dp->fn);     /* Checksum value of the SFN tied to the LFN */

                        do {                                    /* Store LFN entries in bottom first */
                                res = move_window(fs, dp->sect);
                                if (res != FR_OK) break;
                                put_lfn(fs->lfnbuf, dp->dir, (BYTE)n_ent, sum);
                                fs->wflag = 1;
                                res = dir_next(dp, 0);  /* Next entry */
                        } while (res == FR_OK && --n_ent);
                }
        }

#else   /* Non LFN configuration */
        res = dir_alloc(dp, 1);         /* Allocate an entry for SFN */

#endif

        /* Set SFN entry */
        if (res == FR_OK) {
                res = move_window(fs, dp->sect);
                if (res == FR_OK) {
                        memset(dp->dir, 0, SZDIRE);     /* Clean the entry */
                        memcpy(dp->dir + DIR_Name, dp->fn, 11); /* Put SFN */
#if FF_USE_LFN
                        dp->dir[DIR_NTres] = dp->fn[NSFLAG] & (NS_BODY | NS_EXT);       /* Put low-case flags */
#endif
                        fs->wflag = 1;
                }
        }

        return res;
}

#endif /* !FF_FS_READONLY */



#if !FF_FS_READONLY && FF_FS_MINIMIZE == 0
/*-----------------------------------------------------------------------*/
/* Remove an object from the directory                                   */
/*-----------------------------------------------------------------------*/

static FRESULT dir_remove (     /* FR_OK:Succeeded, FR_DISK_ERR:A disk error */
        FF_DIR* dp                                      /* Directory object pointing the entry to be removed */
)
{
        FRESULT res;
        FATFS *fs = dp->obj.fs;
#if FF_USE_LFN          /* LFN configuration */
        DWORD last = dp->dptr;

        res = (dp->blk_ofs == 0xFFFFFFFF) ? FR_OK : dir_sdi(dp, dp->blk_ofs);   /* Goto top of the entry block if LFN is exist */
        if (res == FR_OK) {
                do {
                        res = move_window(fs, dp->sect);
                        if (res != FR_OK) break;
                        if (FF_FS_EXFAT && fs->fs_type == FS_EXFAT) {   /* On the exFAT volume */
                                dp->dir[XDIR_Type] &= 0x7F;     /* Clear the entry InUse flag. */
                        } else {                                                                                /* On the FAT/FAT32 volume */
                                dp->dir[DIR_Name] = DDEM;       /* Mark the entry 'deleted'. */
                        }
                        fs->wflag = 1;
                        if (dp->dptr >= last) break;    /* If reached last entry then all entries of the object has been deleted. */
                        res = dir_next(dp, 0);  /* Next entry */
                } while (res == FR_OK);
                if (res == FR_NO_FILE) res = FR_INT_ERR;
        }
#else                   /* Non LFN configuration */

        res = move_window(fs, dp->sect);
        if (res == FR_OK) {
                dp->dir[DIR_Name] = DDEM;       /* Mark the entry 'deleted'.*/
                fs->wflag = 1;
        }
#endif

        return res;
}

#endif /* !FF_FS_READONLY && FF_FS_MINIMIZE == 0 */



#if FF_FS_MINIMIZE <= 1 || FF_FS_RPATH >= 2
/*-----------------------------------------------------------------------*/
/* Get file information from directory entry                             */
/*-----------------------------------------------------------------------*/

static void get_fileinfo (
        FF_DIR* dp,                     /* Pointer to the directory object */
        FILINFO* fno            /* Pointer to the file information to be filled */
)
{
        UINT si, di;
#if FF_USE_LFN
        WCHAR wc, hs;
        FATFS *fs = dp->obj.fs;
        UINT nw;
#else
        TCHAR c;
#endif


        fno->fname[0] = 0;
        if (dp->sect == 0) return;      /* Exit if read pointer has reached end of directory */

#if FF_USE_LFN          /* LFN configuration */
#if FF_FS_EXFAT
        if (fs->fs_type == FS_EXFAT) {  /* exFAT volume */
                UINT nc = 0;

                si = SZDIRE * 2; di = 0;        /* 1st C1 entry in the entry block */
                hs = 0;
                while (nc < fs->dirbuf[XDIR_NumName]) {
                        if (si >= MAXDIRB(FF_MAX_LFN)) {        /* Truncated directory block? */
                                di = 0; break;
                        }
                        if ((si % SZDIRE) == 0) si += 2;        /* Skip entry type field */
                        wc = ld_16(fs->dirbuf + si); si += 2; nc++;     /* Get a character */
                        if (hs == 0 && IsSurrogate(wc)) {       /* Is it a surrogate? */
                                hs = wc; continue;                              /* Get low surrogate */
                        }
                        nw = put_utf((DWORD)hs << 16 | wc, &fno->fname[di], FF_LFN_BUF - di);   /* Store it in API encoding */
                        if (nw == 0) {                                          /* Buffer overflow or wrong char? */
                                di = 0; break;
                        }
                        di += nw;
                        hs = 0;
                }
                if (hs != 0) di = 0;                                    /* Broken surrogate pair? */
                if (di == 0) fno->fname[di++] = '\?';   /* Inaccessible object name? */
                fno->fname[di] = 0;                                             /* Terminate the name */
                fno->altname[0] = 0;                                    /* exFAT does not support SFN */

                fno->fattrib = fs->dirbuf[XDIR_Attr] & AM_MASKX;        /* Attribute */
                fno->fsize = (fno->fattrib & AM_DIR) ? 0 : ld_64(fs->dirbuf + XDIR_FileSize);   /* Size */
                fno->ftime = ld_16(fs->dirbuf + XDIR_ModTime + 0);      /* Last modified time */
                fno->fdate = ld_16(fs->dirbuf + XDIR_ModTime + 2);      /* Last modified date */
#if FF_FS_CRTIME
                fno->crtime = ld_16(fs->dirbuf + XDIR_CrtTime + 0);     /* Created time */
                fno->crdate = ld_16(fs->dirbuf + XDIR_CrtTime + 2);     /* Created date */
#endif
                return;
        } else
#endif
        {       /* FAT/FAT32 volume */
                if (dp->blk_ofs != 0xFFFFFFFF) {        /* Get LFN if available */
                        si = di = 0;
                        hs = 0;
                        while (fs->lfnbuf[si] != 0) {
                                wc = fs->lfnbuf[si++];          /* Get an LFN character (UTF-16) */
                                if (hs == 0 && IsSurrogate(wc)) {       /* Is it a surrogate? */
                                        hs = wc; continue;              /* Get low surrogate */
                                }
                                nw = put_utf((DWORD)hs << 16 | wc, &fno->fname[di], FF_LFN_BUF - di);   /* Store it in API encoding */
                                if (nw == 0) {                          /* Buffer overflow or wrong char? */
                                        di = 0; break;
                                }
                                di += nw;
                                hs = 0;
                        }
                        if (hs != 0) di = 0;    /* Broken surrogate pair? */
                        fno->fname[di] = 0;             /* Terminate the LFN (null string means LFN is invalid) */
                }
        }

        si = di = 0;
        while (si < 11) {               /* Get SFN from SFN entry */
                wc = dp->dir[si++];                     /* Get a char */
                if (wc == ' ') continue;        /* Skip padding spaces */
                if (wc == RDDEM) wc = DDEM;     /* Restore replaced DDEM character */
                if (si == 9 && di < FF_SFN_BUF) fno->altname[di++] = '.';       /* Insert a . if extension is exist */
#if FF_LFN_UNICODE >= 1 /* Unicode output */
                if (dbc_1st((BYTE)wc) && si != 8 && si != 11 && dbc_2nd(dp->dir[si])) { /* Make a DBC if needed */
                        wc = wc << 8 | dp->dir[si++];
                }
                wc = ff_oem2uni(wc, CODEPAGE);          /* ANSI/OEM -> Unicode */
                if (wc == 0) {                          /* Wrong char in the current code page? */
                        di = 0; break;
                }
                nw = put_utf(wc, &fno->altname[di], FF_SFN_BUF - di);   /* Store it in API encoding */
                if (nw == 0) {                          /* Buffer overflow? */
                        di = 0; break;
                }
                di += nw;
#else                                   /* ANSI/OEM output */
                fno->altname[di++] = (TCHAR)wc; /* Store it without any conversion */
#endif
        }
        fno->altname[di] = 0;   /* Terminate the SFN  (null string means SFN is invalid) */

        if (!fno->fname[0]) {   /* If LFN is invalid, altname[] needs to be copied to fname[] */
                if (di == 0) {          /* If LFN and SFN both are invalid, */
                        fno->fname[di++] = '\?';        /* This object is inaccessible due to wrong buffer or locale settings */
                } else {
                        BYTE lcflg = NS_BODY;

                        for (si = di = 0; fno->altname[si]; si++, di++) {       /* Copy altname[] to fname[] with case information */
                                wc = (WCHAR)fno->altname[si];
                                if (wc == '.') lcflg = NS_EXT;
                                if (IsUpper(wc) && (dp->dir[DIR_NTres] & lcflg)) wc += 0x20;
                                fno->fname[di] = (TCHAR)wc;
                        }
                }
                fno->fname[di] = 0;     /* Terminate the LFN */
                if (!dp->dir[DIR_NTres]) fno->altname[0] = 0;   /* Altname is not needed if neither LFN nor case info is exist. */
        }

#else   /* Non-LFN configuration */
        si = di = 0;
        while (si < 11) {               /* Copy name body and extension */
                c = (TCHAR)dp->dir[si++];
                if (c == ' ') continue;         /* Skip padding spaces */
                if (c == RDDEM) c = DDEM;       /* Restore replaced DDEM character */
                if (si == 9) fno->fname[di++] = '.';/* Insert a . if extension is exist */
                fno->fname[di++] = c;
        }
        fno->fname[di] = 0;             /* Terminate the SFN */
#endif

        fno->fattrib = dp->dir[DIR_Attr] & AM_MASK;             /* Attribute */
        fno->fsize = ld_32(dp->dir + DIR_FileSize);             /* Size */
        fno->ftime = ld_16(dp->dir + DIR_ModTime + 0);  /* Last modified time */
        fno->fdate = ld_16(dp->dir + DIR_ModTime + 2);  /* Last Modified date */
#if FF_FS_CRTIME
        fno->crtime = ld_16(dp->dir + DIR_CrtTime + 0); /* Created time */
        fno->crdate = ld_16(dp->dir + DIR_CrtTime + 2); /* Created date */
#endif
}

#endif /* FF_FS_MINIMIZE <= 1 || FF_FS_RPATH >= 2 */



#if FF_USE_FIND && FF_FS_MINIMIZE <= 1
/*-----------------------------------------------------------------------*/
/* Pattern matching                                                      */
/*-----------------------------------------------------------------------*/

#define FIND_RECURS     4       /* Maximum number of wildcard terms in the pattern to limit recursion */


static DWORD get_achar (        /* Get a character and advance ptr */
        const TCHAR** ptr               /* Pointer to pointer to the ANSI/OEM or Unicode string */
)
{
        DWORD chr;


#if FF_USE_LFN && FF_LFN_UNICODE >= 1   /* Unicode input */
        chr = tchar2uni(ptr);
        if (chr == 0xFFFFFFFF) chr = 0;         /* Wrong UTF encoding is recognized as end of the string */
        chr = ff_wtoupper(chr);

#else                                                                   /* ANSI/OEM input */
        chr = (BYTE)*(*ptr)++;                          /* Get a byte */
        if (IsLower(chr)) chr -= 0x20;          /* To upper ASCII char */
#if FF_CODE_PAGE == 0
        if (ExCvt && chr >= 0x80) chr = ExCvt[chr - 0x80];      /* To upper (SBCS extended char) */
#elif FF_CODE_PAGE < 900
        if (chr >= 0x80) chr = ExCvt[chr - 0x80];       /* To upper (SBCS extended char) */
#endif
#if FF_CODE_PAGE == 0 || FF_CODE_PAGE >= 900
        if (dbc_1st((BYTE)chr)) {       /* Get DBC 2nd byte if needed */
                chr = dbc_2nd((BYTE)**ptr) ? chr << 8 | (BYTE)*(*ptr)++ : 0;
        }
#endif

#endif
        return chr;
}


static int pattern_match (      /* 0:mismatched, 1:matched */
        const TCHAR* pat,       /* Matching pattern */
        const TCHAR* nam,       /* String to be tested */
        UINT skip,                      /* Number of pre-skip chars (number of ?s, b8:infinite (* specified)) */
        UINT recur                      /* Recursion count */
)
{
        const TCHAR *pptr;
        const TCHAR *nptr;
        DWORD pchr, nchr;
        UINT sk;


        while ((skip & 0xFF) != 0) {            /* Pre-skip name chars */
                if (!get_achar(&nam)) return 0; /* Branch mismatched if less name chars */
                skip--;
        }
        if (*pat == 0 && skip) return 1;        /* Matched? (short circuit) */

        do {
                pptr = pat; nptr = nam;                 /* Top of pattern and name to match */
                for (;;) {
                        if (*pptr == '\?' || *pptr == '*') {    /* Wildcard term? */
                                if (recur == 0) return 0;       /* Too many wildcard terms? */
                                sk = 0;
                                do {    /* Analyze the wildcard term */
                                        if (*pptr++ == '\?') {
                                                sk++;
                                        } else {
                                                sk |= 0x100;
                                        }
                                } while (*pptr == '\?' || *pptr == '*');
                                if (pattern_match(pptr, nptr, sk, recur - 1)) return 1; /* Test new branch (recursive call) */
                                nchr = *nptr; break;    /* Branch mismatched */
                        }
                        pchr = get_achar(&pptr);        /* Get a pattern char */
                        nchr = get_achar(&nptr);        /* Get a name char */
                        if (pchr != nchr) break;        /* Branch mismatched? */
                        if (pchr == 0) return 1;        /* Branch matched? (matched at end of both strings) */
                }
                get_achar(&nam);                        /* nam++ */
        } while (skip && nchr);         /* Retry until end of name if infinite search is specified */

        return 0;
}

#endif /* FF_USE_FIND && FF_FS_MINIMIZE <= 1 */



/*-----------------------------------------------------------------------*/
/* Pick a top segment and create the object name in directory form       */
/*-----------------------------------------------------------------------*/

static FRESULT create_name (    /* FR_OK: successful, FR_INVALID_NAME: could not create */
        FF_DIR* dp,                                     /* Pointer to the directory object */
        const TCHAR** path                      /* Pointer to pointer to the segment in the path string */
)
{
#if FF_USE_LFN          /* LFN configuration */
        BYTE b, cf;
        WCHAR wc;
        WCHAR *lfn;
        const TCHAR* p;
        DWORD uc;
        UINT i, ni, si, di;


        /* Create an LFN into LFN working buffer */
        p = *path; lfn = dp->obj.fs->lfnbuf; di = 0;
        for (;;) {
                uc = tchar2uni(&p);                     /* Get a character */
                if (uc == 0xFFFFFFFF) return FR_INVALID_NAME;           /* Invalid code or UTF decode error */
                if (uc >= 0x10000) lfn[di++] = (WCHAR)(uc >> 16);       /* Store high surrogate if needed */
                wc = (WCHAR)uc;
                if (wc < ' ' || IsSeparator(wc)) break; /* Break if end of the path or a separator is found */
                if (wc < 0x80 && strchr("*:<>|\"\?\x7F", (int)wc)) return FR_INVALID_NAME;      /* Reject illegal characters for LFN */
                if (di >= FF_MAX_LFN) return FR_INVALID_NAME;   /* Reject too long name */
                lfn[di++] = wc;                         /* Store the Unicode character */
        }
        if (wc < ' ') {                         /* Stopped at end of the path? */
                cf = NS_LAST;                   /* Last segment */
        } else {                                        /* Stopped at a separator */
                while (IsSeparator(*p)) p++;    /* Skip duplicated separators if exist */
                cf = 0;                                 /* Next segment may follow */
                if (IsTerminator(*p)) cf = NS_LAST;     /* Ignore terminating separator */
        }
        *path = p;                                      /* Return pointer to the next segment */

#if FF_FS_RPATH
        if ((di == 1 && lfn[di - 1] == '.') ||
                (di == 2 && lfn[di - 1] == '.' && lfn[di - 2] == '.')) {        /* Is this segment a dot name? */
                lfn[di] = 0;
                for (i = 0; i < 11; i++) {      /* Create dot name for SFN entry */
                        dp->fn[i] = (i < di) ? '.' : ' ';
                }
                dp->fn[i] = cf | NS_DOT;        /* This is a dot entry */
                return FR_OK;
        }
#endif
        while (di) {                                    /* Snip off trailing spaces and dots if exist */
                wc = lfn[di - 1];
                if (wc != ' ' && wc != '.') break;
                di--;
        }
        lfn[di] = 0;                                                    /* LFN is created into the working buffer */
        if (di == 0) return FR_INVALID_NAME;    /* Reject null name */

        /* Create SFN in directory form */
        for (si = 0; lfn[si] == ' '; si++) ;    /* Remove leading spaces */
        if (si > 0 || lfn[si] == '.') cf |= NS_LOSS | NS_LFN;   /* Is there any leading space or dot? */
        while (di > 0 && lfn[di - 1] != '.') di--;      /* Find last dot (di<=si: no extension) */

        memset(dp->fn, ' ', 11);
        i = b = 0; ni = 8;
        for (;;) {
                wc = lfn[si++];                                 /* Get an LFN character */
                if (wc == 0) break;                             /* Break on end of the LFN */
                if (wc == ' ' || (wc == '.' && si != di)) {     /* Remove embedded spaces and dots */
                        cf |= NS_LOSS | NS_LFN;
                        continue;
                }

                if (i >= ni || si == di) {              /* End of field? */
                        if (ni == 11) {                         /* Name extension overflow? */
                                cf |= NS_LOSS | NS_LFN;
                                break;
                        }
                        if (si != di) cf |= NS_LOSS | NS_LFN;   /* Name body overflow? */
                        if (si > di) break;                                             /* No name extension? */
                        si = di; i = 8; ni = 11; b <<= 2;               /* Enter name extension */
                        continue;
                }

                if (wc >= 0x80) {       /* Is this an extended character? */
                        cf |= NS_LFN;   /* LFN entry needs to be created */
#if FF_CODE_PAGE == 0
                        if (ExCvt) {    /* In SBCS cfg */
                                wc = ff_uni2oem(wc, CODEPAGE);                  /* Unicode ==> ANSI/OEM code */
                                if (wc & 0x80) wc = ExCvt[wc & 0x7F];   /* Convert extended character to upper (SBCS) */
                        } else {                /* In DBCS cfg */
                                wc = ff_uni2oem(ff_wtoupper(wc), CODEPAGE);     /* Unicode ==> Up-convert ==> ANSI/OEM code */
                        }
#elif FF_CODE_PAGE < 900        /* In SBCS cfg */
                        wc = ff_uni2oem(wc, CODEPAGE);                  /* Unicode ==> ANSI/OEM code */
                        if (wc & 0x80) wc = ExCvt[wc & 0x7F];   /* Convert extended character to upper (SBCS) */
#else                                           /* In DBCS cfg */
                        wc = ff_uni2oem(ff_wtoupper(wc), CODEPAGE);     /* Unicode ==> Up-convert ==> ANSI/OEM code */
#endif
                }

                if (wc >= 0x100) {                              /* Is this a DBC? */
                        if (i >= ni - 1) {                      /* Field overflow? */
                                cf |= NS_LOSS | NS_LFN;
                                i = ni; continue;               /* Next field */
                        }
                        dp->fn[i++] = (BYTE)(wc >> 8);  /* Put 1st byte */
                } else {                                                /* SBC */
                        if (wc == 0 || strchr("+,;=[]", (int)wc)) {     /* Replace illegal characters for SFN */
                                wc = '_'; cf |= NS_LOSS | NS_LFN;/* Lossy conversion */
                        } else {
                                if (IsUpper(wc)) {              /* ASCII upper case? */
                                        b |= 2;
                                }
                                if (IsLower(wc)) {              /* ASCII lower case? */
                                        b |= 1; wc -= 0x20;
                                }
                        }
                }
                dp->fn[i++] = (BYTE)wc;
        }

        if (dp->fn[0] == DDEM) dp->fn[0] = RDDEM;       /* If the first character collides with DDEM, replace it with RDDEM */

        if (ni == 8) b <<= 2;                           /* Shift capital flags if no extension */
        if ((b & 0x0C) == 0x0C || (b & 0x03) == 0x03) cf |= NS_LFN;     /* LFN entry needs to be created if composite capitals */
        if (!(cf & NS_LFN)) {                           /* When LFN is in 8.3 format without extended character, NT flags are created */
                if (b & 0x01) cf |= NS_EXT;             /* NT flag (Extension has small capital letters only) */
                if (b & 0x04) cf |= NS_BODY;    /* NT flag (Body has small capital letters only) */
        }

        dp->fn[NSFLAG] = cf;    /* SFN is created into dp->fn[] */

        return FR_OK;


#else   /* FF_USE_LFN : Non-LFN configuration */
        BYTE c, d;
        BYTE *sfn;
        UINT ni, si, i;
        const char *p;

        /* Create file name in directory form */
        p = *path; sfn = dp->fn;
        memset(sfn, ' ', 11);
        si = i = 0; ni = 8;
#if FF_FS_RPATH
        if (p[si] == '.') { /* Is this a dot entry? */
                for (;;) {      /* Copy one or two dots */
                        c = (BYTE)p[si++];
                        if (c != '.' || si >= 3) break;
                        sfn[i++] = c;
                }
                if (IsSeparator(c)) {
                        while (IsSeparator(p[si])) si++;        /* Skip duplicated separators */
                        if ((BYTE)p[si] <= ' ') c = 0;          /* Terminate if no segment follows */
                } else if (c > ' ') {                   /* Not in dot name */
                        return FR_INVALID_NAME;
                }
                *path = p + si;                                 /* Return pointer to the next segment */
                sfn[NSFLAG] = (c <= ' ') ? NS_LAST | NS_DOT : NS_DOT;   /* Set last segment flag if end of the path */
                return FR_OK;
        }
#endif
        for (;;) {
                c = (BYTE)p[si++];                              /* Get a byte */
                if (c <= ' ') break;                    /* Break if end of the path name */
                if (IsSeparator(c)) {                   /* Break if a separator is found */
                        while (IsSeparator(p[si])) si++;        /* Skip duplicated separators */
                        break;
                }
                if (c == '.' || i >= ni) {              /* End of body or field overflow? */
                        if (ni == 11 || c != '.') return FR_INVALID_NAME;       /* Field overflow or invalid dot? */
                        i = 8; ni = 11;                         /* Enter file extension field */
                        continue;
                }
#if FF_CODE_PAGE == 0
                if (ExCvt && c >= 0x80) {               /* Is SBC extended character? */
                        c = ExCvt[c & 0x7F];            /* To upper SBC extended character */
                }
#elif FF_CODE_PAGE < 900
                if (c >= 0x80) {                                /* Is SBC extended character? */
                        c = ExCvt[c & 0x7F];            /* To upper SBC extended character */
                }
#endif
                if (dbc_1st(c)) {                               /* Check if it is a DBC 1st byte */
                        d = (BYTE)p[si++];                      /* Get 2nd byte */
                        if (!dbc_2nd(d) || i >= ni - 1) return FR_INVALID_NAME; /* Reject invalid DBC */
                        sfn[i++] = c;
                        sfn[i++] = d;
                } else {                                                /* SBC */
                        if (strchr("*+,:;<=>[]|\"\?\x7F", (int)c)) return FR_INVALID_NAME;      /* Reject illegal chrs for SFN */
                        if (IsLower(c)) c -= 0x20;      /* To upper */
                        sfn[i++] = c;
                }
        }
        *path = &p[si];                                         /* Return pointer to the next segment */
        if (i == 0) return FR_INVALID_NAME;     /* Reject nul string */

        if (sfn[0] == DDEM) sfn[0] = RDDEM;     /* If the first character collides with DDEM, replace it with RDDEM */
        sfn[NSFLAG] = (c <= ' ' || p[si] <= ' ') ? NS_LAST : 0; /* Set last segment flag if end of the path */

        return FR_OK;
#endif /* FF_USE_LFN */
}




/*-----------------------------------------------------------------------*/
/* Follow a file path                                                    */
/*-----------------------------------------------------------------------*/

static FRESULT follow_path (    /* FR_OK(0): successful, !=0: error code */
        FF_DIR* dp,                                     /* Directory object to return last directory and found object */
        const TCHAR* path                       /* Full-path string to find a file or directory */
)
{
        FRESULT res;
        BYTE ns;
        FATFS *fs = dp->obj.fs;


        /* Determins the start directory (current directory or forced root directory) */
#if FF_FS_RPATH
        if (!IsSeparator(*path) && (FF_STR_VOLUME_ID != 2 || !IsTerminator(*path))) {   /* Without heading separator */
                dp->obj.sclust = fs->cdir;                      /* Start at the current directory */
        } else
#endif
        {                                                                               /* With heading separator */
                while (IsSeparator(*path)) path++;      /* Strip heading separators */
                dp->obj.sclust = 0;                                     /* Start at the root directory */
        }

#if FF_FS_EXFAT
        dp->obj.n_frag = 0;     /* Invalidate last fragment counter of the object */
#if FF_FS_RPATH
        if (fs->fs_type == FS_EXFAT) {  /* exFAT: Retrieve the start-directory's status */
                if (dp->obj.sclust) {   /* Start directory is a sub-directory */
                        /* Load the current directory chain into working buffer and initialize directory object as current dir */
                        memcpy(&fs->xcwds2, &fs->xcwds, sizeof fs->xcwds2);
                        dp->obj.stat = (BYTE)fs->xcwds2.tbl[fs->xcwds2.depth].d_size;
                        dp->obj.objsize = fs->xcwds2.tbl[fs->xcwds2.depth].d_size & 0xFFFFFF00;
                        dp->obj.c_scl = fs->xcwds2.tbl[fs->xcwds2.depth - 1].d_scl;
                        dp->obj.c_size = fs->xcwds2.tbl[fs->xcwds2.depth - 1].d_size & 0xFFFFFF00;
                        dp->obj.c_ofs = fs->xcwds2.tbl[fs->xcwds2.depth - 1].nxt_ofs;
                } else {                                /* Start directory is the root directory */
                        /* Clear the directory path working buffer as root directory */
                        memset(&fs->xcwds2, 0, sizeof fs->xcwds2);
                }
        }
#endif
#endif

        if ((UINT)*path < ' ') {                                /* Null path name is the origin directory itself */
                dp->fn[NSFLAG] = NS_NONAME;
                res = dir_sdi(dp, 0);

        } else {                                                                /* Follow path */
                for (;;) {
                        res = create_name(dp, &path);   /* Get a segment name of the path */
                        if (res != FR_OK) break;
                        ns = dp->fn[NSFLAG];
#if FF_FS_EXFAT && FF_FS_RPATH
                        if (fs->fs_type == FS_EXFAT && (ns & NS_DOT)) { /* Is it a dot name? */
                                /* There is no dot entry in exFAT volume, so it needs to follow the parent directory with recorded path */
                                if (fs->lfnbuf[1] == '.' && fs->xcwds2.depth) { /* ".." in the sub-dir? */
                                        fs->xcwds2.depth--;     /* Get into the parent directory and load the directory info */
                                        dp->obj.sclust = fs->xcwds2.tbl[fs->xcwds2.depth].d_scl;
                                        dp->obj.stat = (BYTE)fs->xcwds2.tbl[fs->xcwds2.depth].d_size;
                                        dp->obj.objsize = fs->xcwds2.tbl[fs->xcwds2.depth].d_size & 0xFFFFFF00;
                                        if (fs->xcwds2.depth) {         /* Load containing dir info if needed */
                                                dp->obj.c_scl = fs->xcwds2.tbl[fs->xcwds2.depth - 1].d_scl;
                                                dp->obj.c_size = fs->xcwds2.tbl[fs->xcwds2.depth - 1].d_size;
                                                dp->obj.c_ofs = fs->xcwds2.tbl[fs->xcwds2.depth - 1].nxt_ofs;
                                        }
                                }
                                dp->obj.attr |= AM_DIR;                 /* This is a directory */
                                dp->fn[NSFLAG] |= NS_NONAME;    /* but dot names in exFAT volume are not directory entry */
                                if (ns & NS_LAST) break;                /* Last segment? */
                                continue;               /* Follow next segment */
                        }
#endif
                        res = dir_find(dp);                             /* Find an object with the segment name */
                        if (res != FR_OK) {                             /* Failed to find the object */
                                if (res == FR_NO_FILE) {        /* Object is not found */
                                        if (FF_FS_RPATH && (ns & NS_DOT)) {     /* If dot entry is not exist, stay there (may be root dir in FAT volume) */
                                                if (!(ns & NS_LAST)) continue;  /* Continue to follow if not last segment */
                                                dp->fn[NSFLAG] = NS_NONAME;
                                                res = FR_OK;
                                        } else {                                                        /* Could not find the object */
                                                if (!(ns & NS_LAST)) res = FR_NO_PATH;  /* Adjust error code if not last segment */
                                        }
                                }
                                break;
                        }
#if FF_FS_EXFAT && FF_FS_RPATH
                        if (fs->fs_type == FS_EXFAT && (dp->obj.attr & AM_DIR)) {       /* Record the path if it is a sub-directory */
                                fs->xcwds2.tbl[fs->xcwds2.depth].nxt_ofs = dp->blk_ofs;
                                if (++fs->xcwds2.depth >= sizeof fs->xcwds2.tbl / sizeof fs->xcwds2.tbl[0]) {   /* Is it too deep path? */
                                        res = FR_NOT_ENOUGH_CORE; break;
                                }
                                fs->xcwds2.tbl[fs->xcwds2.depth].d_scl = ld_32(fs->dirbuf + XDIR_FstClus);
                                fs->xcwds2.tbl[fs->xcwds2.depth].d_size = ld_32(fs->dirbuf + XDIR_FileSize) | (fs->dirbuf[XDIR_GenFlags] & 2);
                        }
#endif
                        if (ns & NS_LAST) break;                /* If last segment matched, the function completed */
                        /* Get into the sub-directory */
                        if (!(dp->obj.attr & AM_DIR)) {
                                res = FR_NO_PATH; break;        /* It is not a sub-directory and cannot follow the path */
                        }
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {
                                init_alloc_info(&dp->obj, dp);  /* Open next directory */
                        } else
#endif
                        {
                                dp->obj.sclust = ld_clust(fs, fs->win + dp->dptr % SS(fs));     /* Open next directory */
                        }
                }
        }

        return res;
}




/*-----------------------------------------------------------------------*/
/* Get logical drive number from path name                               */
/*-----------------------------------------------------------------------*/

static int get_ldnumber (       /* Returns logical drive number (-1:invalid drive number or null pointer) */
        const TCHAR** path              /* Pointer to pointer to the path name */
)
{
        const TCHAR *tp;
        const TCHAR *tt;
        TCHAR chr;
        int i;
#if FF_STR_VOLUME_ID            /* Find string volume ID */
        const char *vsp;
        char vchr;
#endif

        tt = tp = *path;
        if (!tp) return -1;             /* Invalid path name? */
        do {                                    /* Find a colon in the path */
                chr = *tt++;
        } while (!IsTerminator(chr) && chr != ':');

        if (chr == ':') {       /* Is there a DOS/Windows style volume ID? */
                i = FF_VOLUMES;
                if (IsDigit(*tp) && tp + 2 == tt) {     /* Is it a numeric volume ID + colon? */
                        i = (int)*tp - '0';     /* Get the logical drive number */
                }
#if FF_STR_VOLUME_ID == 1       /* Arbitrary string volume ID is enabled */
                else {
                        i = 0;  /* Find volume ID string in the preconfigured table */
                        do {
                                vsp = VolumeStr[i]; tp = *path; /* Preconfigured string and path name to test */
                                do {    /* Compare the volume ID with path name in case-insensitive */
                                        vchr = *vsp++; chr = *tp++;
                                        if (IsLower(vchr)) vchr -= 0x20;
                                        if (IsLower(chr)) chr -= 0x20;
                                } while (vchr && (TCHAR)vchr == chr);
                        } while ((vchr || tp != tt) && ++i < FF_VOLUMES);       /* Repeat for each id until pattern match */
                }
#endif
                if (i >= FF_VOLUMES) return -1; /* Not found or invalid volume ID */
                *path = tt;             /* Snip the drive prefix off */
                return i;               /* Return the found drive number */
        }
#if FF_STR_VOLUME_ID == 2               /* Unix style volume ID is enabled */
        if (*tp == '/') {                       /* Is there a volume ID? */
                while (*(tp + 1) == '/') tp++;  /* Skip duplicated separator */
                i = 0;
                do {
                        vsp = VolumeStr[i]; tt = tp;    /* Preconfigured string and path name to test */
                        do {    /* Compare the volume ID with path name in case-insensitive */
                                vchr = *vsp++; chr = *(++tt);
                                if (IsLower(vchr)) vchr -= 0x20;
                                if (IsLower(chr)) chr -= 0x20;
                        } while (vchr && (TCHAR)vchr == chr);
                } while ((vchr || (chr != '/' && !IsTerminator(chr))) && ++i < FF_VOLUMES);     /* Repeat for each ID until pattern match */
                if (i >= FF_VOLUMES) return -1; /* Not found (invalid volume ID) */
                *path = tt;             /* Snip the node name off */
                return i;               /* Return the found drive number */
        }
#endif
        /* No drive prefix */
#if FF_FS_RPATH
        return (int)CurrVol;    /* Default drive is current drive */
#else
        return 0;                               /* Default drive is 0 */
#endif
}




/*-----------------------------------------------------------------------*/
/* GPT support functions                                                 */
/*-----------------------------------------------------------------------*/

#if FF_LBA64

/* Calculate CRC32 in byte-by-byte */

static DWORD crc32 (    /* Returns next CRC value */
        DWORD crc,                      /* Current CRC value */
        BYTE d                          /* A byte to be processed */
)
{
        BYTE b;


        for (b = 1; b; b <<= 1) {
                crc ^= (d & b) ? 1 : 0;
                crc = (crc & 1) ? crc >> 1 ^ 0xEDB88320 : crc >> 1;
        }
        return crc;
}


/* Check validity of GPT header */

static int test_gpt_header (    /* 0:Invalid, 1:Valid */
        const BYTE* gpth                        /* Pointer to the GPT header */
)
{
        UINT i;
        DWORD bcc, hlen;


        if (memcmp(gpth + GPTH_Sign, "EFI PART" "\0\0\1", 12)) return 0;        /* Check signature and version (1.0) */
        hlen = ld_32(gpth + GPTH_Size);                                                 /* Check header size */
        if (hlen < 92 || hlen > FF_MIN_SS) return 0;
        for (i = 0, bcc = 0xFFFFFFFF; i < hlen; i++) {                  /* Check header BCC */
                bcc = crc32(bcc, i - GPTH_Bcc < 4 ? 0 : gpth[i]);
        }
        if (~bcc != ld_32(gpth + GPTH_Bcc)) return 0;
        if (ld_32(gpth + GPTH_PteSize) != SZ_GPTE) return 0;    /* Table entry size (must be SZ_GPTE bytes) */
        if (ld_32(gpth + GPTH_PtNum) > 128) return 0;                   /* Table size (must be 128 entries or less) */

        return 1;
}

#if !FF_FS_READONLY && FF_USE_MKFS

/* Generate a random value */
static DWORD make_rand (        /* Returns a seed value for next */
        DWORD seed,                             /* Seed value */
        BYTE *buff,                             /* Output buffer */
        UINT n                                  /* Data length */
)
{
        UINT r;


        if (seed == 0) seed = 1;
        do {
                for (r = 0; r < 8; r++) seed = seed & 1 ? seed >> 1 ^ 0xA3000000 : seed >> 1;   /* Shift 8 bits the 32-bit LFSR */
                *buff++ = (BYTE)seed;
        } while (--n);
        return seed;
}

#endif
#endif



/*-----------------------------------------------------------------------*/
/* Load a sector and check if it is an FAT VBR                           */
/*-----------------------------------------------------------------------*/

/* Check what the sector is */

static UINT check_fs (  /* 0:FAT/FAT32 VBR, 1:exFAT VBR, 2:Not FAT and valid BS, 3:Not FAT and invalid BS, 4:Disk error */
        FATFS* fs,                      /* Filesystem object */
        LBA_t sect                      /* Sector to load and check if it is an FAT-VBR or not */
)
{
        WORD w, sign;
        BYTE b;


        fs->wflag = 0; fs->winsect = (LBA_t)0 - 1;              /* Invaidate window */
        if (move_window(fs, sect) != FR_OK) return 4;   /* Load the boot sector */
        sign = ld_16(fs->win + BS_55AA);
#if FF_FS_EXFAT
        if (sign == 0xAA55 && !memcmp(fs->win + BS_JmpBoot, "\xEB\x76\x90" "EXFAT   ", 11)) return 1;   /* It is an exFAT VBR */
#endif
        b = fs->win[BS_JmpBoot];
        if (b == 0xEB || b == 0xE9 || b == 0xE8) {      /* Valid JumpBoot code? (short jump, near jump or near call) */
                if (sign == 0xAA55 && !memcmp(fs->win + BS_FilSysType32, "FAT32   ", 8)) {
                        return 0;       /* It is an FAT32 VBR */
                }
                /* FAT volumes created in the early MS-DOS era lack BS_55AA and BS_FilSysType, so FAT VBR needs to be identified without them. */
                w = ld_16(fs->win + BPB_BytsPerSec);
                b = fs->win[BPB_SecPerClus];
                if ((w & (w - 1)) == 0 && w >= FF_MIN_SS && w <= FF_MAX_SS      /* Properness of sector size (512-4096 and 2^n) */
                        && b != 0 && (b & (b - 1)) == 0                         /* Properness of cluster size (2^n) */
                        && ld_16(fs->win + BPB_RsvdSecCnt) != 0         /* Properness of number of reserved sectors (MNBZ) */
                        && (UINT)fs->win[BPB_NumFATs] - 1 <= 1          /* Properness of number of FATs (1 or 2) */
                        && ld_16(fs->win + BPB_RootEntCnt) != 0         /* Properness of root dir size (MNBZ) */
                        && (ld_16(fs->win + BPB_TotSec16) >= MIN_VOLUME || ld_32(fs->win + BPB_TotSec32) >= 0x10000)	/* Properness of volume size */
                        && ld_16(fs->win + BPB_FATSz16) != 0) {         /* Properness of FAT size (MNBZ) */
                                return 0;       /* It can be presumed an FAT VBR */
                }
        }
        return sign == 0xAA55 ? 2 : 3;  /* Not an FAT VBR (with valid or invalid BS) */
}


/* Find an FAT volume */
/* (It supports only generic partitioning rules, MBR, GPT and SFD) */

static UINT find_volume (       /* Returns BS status found in the hosting drive */
        FATFS* fs,              /* Filesystem object */
        UINT part               /* Partition to fined = 0:find as SFD and partitions, >0:forced partition number */
)
{
        UINT fmt, i;
        DWORD mbr_pt[4];


        fmt = check_fs(fs, 0);                          /* Load sector 0 and check if it is an FAT VBR as SFD format */
        if (fmt != 2 && (fmt >= 3 || part == 0)) return fmt;    /* Returns if it is an FAT VBR as auto scan, not a BS or disk error */

        /* Sector 0 is not an FAT VBR or forced partition number wants a partitioned drive */

#if FF_LBA64
        if (fs->win[MBR_Table + PTE_System] == 0xEE) {  /* GPT protective MBR? */
                DWORD n_ent, v_ent, ofs;
                QWORD pt_lba;

                if (move_window(fs, 1) != FR_OK) return 4;      /* Load GPT header sector (next to MBR) */
                if (!test_gpt_header(fs->win)) return 3;        /* Check if GPT header is valid */
                n_ent = ld_32(fs->win + GPTH_PtNum);            /* Number of entries */
                pt_lba = ld_64(fs->win + GPTH_PtOfs);           /* Table location */
                for (v_ent = i = 0; i < n_ent; i++) {           /* Find FAT partition */
                        if (move_window(fs, pt_lba + i * SZ_GPTE / SS(fs)) != FR_OK) return 4;  /* PT sector */
                        ofs = i * SZ_GPTE % SS(fs);                                                                                             /* Offset in the sector */
                        if (!memcmp(fs->win + ofs + GPTE_PtGuid, GUID_MS_Basic, 16)) {  /* MS basic data partition? */
                                v_ent++;        /* Order of MS BDP */
                                fmt = check_fs(fs, ld_64(fs->win + ofs + GPTE_FstLba)); /* Load VBR and check status */
                                if (part == 0 && fmt <= 1) return fmt;                  /* Auto search (valid FAT volume found first) */
                                if (part != 0 && v_ent == part) return fmt;             /* Forced partition order (regardless of it is valid or not) */
                        }
                }
                return 3;       /* Not found */
        }
#endif
        if (FF_MULTI_PARTITION && part > 4) return 3;   /* MBR has four primary partitions max (FatFs does not support logical partition) */
        for (i = 0; i < 4; i++) {               /* Load partition offset in the MBR */
                mbr_pt[i] = ld_32(fs->win + MBR_Table + i * SZ_PTE + PTE_StLba);
        }
        i = part ? part - 1 : 0;                /* Table index to find first */
        do {                                                    /* Find an FAT volume */
                fmt = mbr_pt[i] ? check_fs(fs, mbr_pt[i]) : 3;  /* Check if the partition is FAT */
        } while (part == 0 && fmt >= 2 && ++i < 4);
        return fmt;
}




/*-----------------------------------------------------------------------*/
/* Determine logical drive number and mount the volume if needed         */
/*-----------------------------------------------------------------------*/

static FRESULT mount_volume (   /* FR_OK(0): successful, !=0: an error occurred */
        const TCHAR** path,                     /* Pointer to pointer to the path name (drive number) */
        FATFS** rfs,                            /* Pointer to pointer to the found filesystem object */
        BYTE mode                                       /* Desiered access mode to check write protection */
)
{
        int vol;
        FATFS *fs;
        DSTATUS stat;
        LBA_t bsect;
        UINT fmt;


        /* Get logical drive number */
        *rfs = 0;
        vol = get_ldnumber(path);
        if (vol < 0) return FR_INVALID_DRIVE;

        /* Check if the filesystem object is valid or not */
        fs = FatFs[vol];                                        /* Get pointer to the filesystem object */
        if (!fs) return FR_NOT_ENABLED;         /* Is the filesystem object available? */
#if FF_FS_REENTRANT
        if (!lock_volume(fs, 1)) return FR_TIMEOUT;     /* Lock the volume, and system if needed */
#endif
        *rfs = fs;                                                      /* Return pointer to the filesystem object */

        mode &= (BYTE)~FA_READ;                         /* Desired access mode, write access or not */
        if (fs->fs_type != 0) {                         /* If the volume has been mounted */
                stat = disk_status(fs->pdrv);
                if (!(stat & STA_NOINIT)) {             /* and the physical drive is kept initialized */
                        if (!FF_FS_READONLY && mode && (stat & STA_PROTECT)) {  /* Check write protection if needed */
                                return FR_WRITE_PROTECTED;
                        }
                        return FR_OK;                           /* The filesystem object is already valid */
                }
        }

        /* The filesystem object is not valid. */
        /* Following code attempts to mount the volume. (find an FAT volume, analyze the BPB and initialize the filesystem object) */

        fs->fs_type = 0;                                        /* Invalidate the filesystem object */
        stat = disk_initialize(fs->pdrv);       /* Initialize the volume hosting physical drive */
        if (stat & STA_NOINIT) {                        /* Check if the initialization succeeded */
                return FR_NOT_READY;                    /* Failed to initialize due to no medium or hard error */
        }
        if (!FF_FS_READONLY && mode && (stat & STA_PROTECT)) { /* Check disk write protection if needed */
                return FR_WRITE_PROTECTED;
        }
#if FF_MAX_SS != FF_MIN_SS                              /* Get sector size (multiple sector size cfg only) */
        if (disk_ioctl(fs->pdrv, GET_SECTOR_SIZE, &SS(fs)) != RES_OK) return FR_DISK_ERR;
        if (SS(fs) > FF_MAX_SS || SS(fs) < FF_MIN_SS || (SS(fs) & (SS(fs) - 1))) return FR_DISK_ERR;
#endif

        /* Find an FAT volume on the hosting drive */
        fmt = find_volume(fs, LD2PT(vol));
        if (fmt == 4) return FR_DISK_ERR;               /* An error occurred in the disk I/O layer */
        if (fmt >= 2) return FR_NO_FILESYSTEM;  /* No FAT volume is found */
        bsect = fs->winsect;                                    /* Volume offset in the hosting physical drive */

        /* An FAT volume is found (bsect). Following code initializes the filesystem object */

#if FF_FS_EXFAT
        if (fmt == 1) {
                QWORD maxlba;
                DWORD so, cv, bcl, ncl, i;

                for (i = BPB_ZeroedEx; i < BPB_ZeroedEx + 53 && fs->win[i] == 0; i++) ; /* Check zero filler */
                if (i < BPB_ZeroedEx + 53) return FR_NO_FILESYSTEM;

                if (ld_16(fs->win + BPB_FSVerEx) != 0x100) return FR_NO_FILESYSTEM;     /* Check exFAT version (must be version 1.0) */

                if (1 << fs->win[BPB_BytsPerSecEx] != SS(fs)) { /* (BPB_BytsPerSecEx must be equal to the physical sector size) */
                        return FR_NO_FILESYSTEM;
                }

                maxlba = ld_64(fs->win + BPB_TotSecEx) + bsect; /* Last LBA of the volume + 1 */
                if (!FF_LBA64 && maxlba >= 0x100000000) return FR_NO_FILESYSTEM;        /* (It cannot be accessed in 32-bit LBA) */

                fs->fsize = ld_32(fs->win + BPB_FatSzEx);               /* Number of sectors per FAT */

                fs->n_fats = fs->win[BPB_NumFATsEx];                    /* Number of FATs */
                if (fs->n_fats != 1) return FR_NO_FILESYSTEM;   /* (Supports only 1 FAT) */

                fs->csize = 1 << fs->win[BPB_SecPerClusEx];             /* Cluster size */
                if (fs->csize == 0)     return FR_NO_FILESYSTEM;        /* (Must be 1..32768 sectors) */

                ncl = ld_32(fs->win + BPB_NumClusEx);                   /* Number of clusters */
                if (ncl < MIN_EXFAT || ncl > MAX_EXFAT) return FR_NO_FILESYSTEM;	/* (Wrong cluster count) */
                fs->n_fatent = ncl + 2;

                /* Boundaries and Limits */
                fs->volbase = bsect;
                fs->database = bsect + ld_32(fs->win + BPB_DataOfsEx);
                fs->fatbase = bsect + ld_32(fs->win + BPB_FatOfsEx);
                if (maxlba < (QWORD)fs->database + ncl * fs->csize) return FR_NO_FILESYSTEM;    /* (Volume size must not be smaller than the size required) */
                fs->dirbase = ld_32(fs->win + BPB_RootClusEx);

                /* Get bitmap location and check if it is contiguous (implementation assumption) */
                so = i = 0;
                for (;;) {      /* Find the bitmap entry in the root directory (in only first cluster) */
                        if (i == 0) {
                                if (so >= fs->csize) return FR_NO_FILESYSTEM;   /* Not found? */
                                if (move_window(fs, clst2sect(fs, (DWORD)fs->dirbase) + so) != FR_OK) return FR_DISK_ERR;
                                so++;
                        }
                        if (fs->win[i] == ET_BITMAP) break;             /* Is it a bitmap entry? */
                        i = (i + SZDIRE) % SS(fs);      /* Next entry */
                }
                bcl = ld_32(fs->win + i + 20);                          /* Bitmap cluster */
                if (bcl < 2 || bcl >= fs->n_fatent) return FR_NO_FILESYSTEM;    /* (Wrong cluster#) */
                fs->bitbase = fs->database + fs->csize * (bcl - 2);     /* Bitmap sector */
                for (;;) {      /* Check if bitmap is contiguous */
                        if (move_window(fs, fs->fatbase + bcl / (SS(fs) / 4)) != FR_OK) return FR_DISK_ERR;
                        cv = ld_32(fs->win + bcl % (SS(fs) / 4) * 4);
                        if (cv == 0xFFFFFFFF) break;                            /* Last link? */
                        if (cv != ++bcl) return FR_NO_FILESYSTEM;       /* Fragmented bitmap? */
                }
#if !FF_FS_READONLY
                fs->last_clst = fs->free_clst = 0xFFFFFFFF;             /* Invalidate cluster allocation information */
                fs->fsi_flag = 0;       /* Enable to sync PercInUse value in VBR */
#endif
                fmt = FS_EXFAT;                 /* FAT sub-type */
        } else
#endif  /* FF_FS_EXFAT */
        {
                DWORD tsect, sysect, fasize, nclst, szbfat;
                WORD nrsv;

                if (ld_16(fs->win + BPB_BytsPerSec) != SS(fs)) return FR_NO_FILESYSTEM; /* (BPB_BytsPerSec must be equal to the physical sector size) */

                fasize = ld_16(fs->win + BPB_FATSz16);          /* Number of sectors per FAT */
                if (fasize == 0) fasize = ld_32(fs->win + BPB_FATSz32);
		if (fasize >= 0x200000) return FR_NO_FILESYSTEM;	/* (Must be smaller than max FAT size) */
                fs->fsize = fasize;

                fs->n_fats = fs->win[BPB_NumFATs];                              /* Number of FATs */
                if (fs->n_fats != 1 && fs->n_fats != 2) return FR_NO_FILESYSTEM;        /* (Must be 1 or 2) */
                fasize *= fs->n_fats;                                                   /* Number of sectors for FAT area */

                fs->csize = fs->win[BPB_SecPerClus];                    /* Cluster size */
                if (fs->csize == 0 || (fs->csize & (fs->csize - 1))) return FR_NO_FILESYSTEM;   /* (Must be power of 2) */

                fs->n_rootdir = ld_16(fs->win + BPB_RootEntCnt);        /* Number of root directory entries */
                if (fs->n_rootdir % (SS(fs) / SZDIRE)) return FR_NO_FILESYSTEM; /* (Must be sector aligned) */

                tsect = ld_16(fs->win + BPB_TotSec16);                  /* Number of sectors on the volume */
                if (tsect == 0) tsect = ld_32(fs->win + BPB_TotSec32);

                nrsv = ld_16(fs->win + BPB_RsvdSecCnt);                 /* Number of reserved sectors */
                if (nrsv == 0) return FR_NO_FILESYSTEM;                 /* (Must not be 0) */

                /* Determine the FAT sub type */
                sysect = nrsv + fasize + fs->n_rootdir / (SS(fs) / SZDIRE);     /* RSV + FAT + FF_DIR */
                if (tsect < sysect) return FR_NO_FILESYSTEM;    /* (Invalid volume size) */
                nclst = (tsect - sysect) / fs->csize;                   /* Number of clusters */
                if (nclst == 0) return FR_NO_FILESYSTEM;                /* (Invalid volume size) */
                fmt = 0;
                if (nclst <= MAX_FAT32) fmt = FS_FAT32;
                if (nclst <= MAX_FAT16) fmt = FS_FAT16;
                if (nclst <= MAX_FAT12) fmt = FS_FAT12;
		if (nclst <= MIN_FAT12) fmt = 0;
                if (fmt == 0) return FR_NO_FILESYSTEM;

                /* Boundaries and Limits */
                fs->n_fatent = nclst + 2;                                               /* Number of FAT entries */
                fs->volbase = bsect;                                                    /* Volume start sector */
                fs->fatbase = bsect + nrsv;                                     /* FAT start sector */
                fs->database = bsect + sysect;                                  /* Data start sector */
                if (fmt == FS_FAT32) {
                        if (ld_16(fs->win + BPB_FSVer32) != 0) return FR_NO_FILESYSTEM; /* (Must be FAT32 revision 0.0) */
                        if (fs->n_rootdir != 0) return FR_NO_FILESYSTEM;        /* (BPB_RootEntCnt must be 0) */
                        fs->dirbase = ld_32(fs->win + BPB_RootClus32);  /* Root directory start cluster */
                        szbfat = fs->n_fatent * 4;                                      /* (Needed FAT size) */
                } else {
                        if (fs->n_rootdir == 0) return FR_NO_FILESYSTEM;        /* (BPB_RootEntCnt must not be 0) */
                        fs->dirbase = fs->fatbase + fasize;                     /* Root directory start sector */
                        szbfat = (fmt == FS_FAT16) ?                            /* (Needed FAT size) */
                                fs->n_fatent * 2 : fs->n_fatent * 3 / 2 + (fs->n_fatent & 1);
                }
                if (fs->fsize < (szbfat + (SS(fs) - 1)) / SS(fs)) return FR_NO_FILESYSTEM;      /* (BPB_FATSz must not be less than the size needed) */

#if !FF_FS_READONLY
                /* Get FSInfo if available */
                fs->last_clst = fs->free_clst = 0xFFFFFFFF;             /* Invalidate cluster allocation information */
                fs->fsi_flag = 0x80;    /* Disable FSInfo by default */
                if (fmt == FS_FAT32
                        && ld_16(fs->win + BPB_FSInfo32) == 1   /* FAT32: Enable FSInfo feature only if FSInfo sector is next to VBR */
                        && move_window(fs, bsect + 1) == FR_OK)
                {
                        fs->fsi_flag = 0;
                        if (   ld_32(fs->win + FSI_LeadSig) == 0x41615252       /* Load FSInfo data if available */
                                && ld_32(fs->win + FSI_StrucSig) == 0x61417272
                                && ld_32(fs->win + FSI_TrailSig) == 0xAA550000)
                        {
#if (FF_FS_NOFSINFO & 1) == 0   /* Get free cluster count if trust it */
                                fs->free_clst = ld_32(fs->win + FSI_Free_Count);
#endif
#if (FF_FS_NOFSINFO & 2) == 0   /* Get next free cluster if rtust it */
                                fs->last_clst = ld_32(fs->win + FSI_Nxt_Free);
#endif
                        }
                }
#endif  /* !FF_FS_READONLY */
        }

        fs->fs_type = (BYTE)fmt;/* FAT sub-type (the filesystem object gets valid) */
        fs->id = ++Fsid;                /* Volume mount ID */

#if FF_USE_LFN == 1                     /* Initilize pointers to the static working buffers */
        fs->lfnbuf = LfnBuf;    /* LFN working buffer */
#if FF_FS_EXFAT
        fs->dirbuf = DirBuf;    /* Directory block scratchpad buuffer */
#endif
#endif

#if FF_FS_RPATH                         /* Set the current directory top layer (root) */
        fs->cdir = 0;
#if FF_FS_EXFAT
        memset(&fs->xcwds, 0, sizeof fs->xcwds);
#endif
#endif

#if FF_FS_LOCK                          /* Clear file lock semaphores */
        clear_share(fs);
#endif

        return FR_OK;
}




/*-----------------------------------------------------------------------*/
/* Check if the file/directory object is valid or not                    */
/*-----------------------------------------------------------------------*/

static FRESULT validate (       /* Returns FR_OK or FR_INVALID_OBJECT */
        FFOBJID* obj,                   /* Pointer to the FFOBJID, the 1st member in the FIL/FF_DIR structure, to check validity */
        FATFS** rfs                             /* Pointer to pointer to the owner filesystem object to return */
)
{
        FRESULT res = FR_INVALID_OBJECT;


        if (obj && obj->fs && obj->fs->fs_type && obj->id == obj->fs->id) {     /* Test if the object is valid */
#if FF_FS_REENTRANT
                if (lock_volume(obj->fs, 0)) {  /* Take a grant to access the volume */
                        if (!(disk_status(obj->fs->pdrv) & STA_NOINIT)) { /* Test if the hosting physical drive is kept initialized */
                                res = FR_OK;
                        } else {
                                unlock_volume(obj->fs, FR_OK);  /* Invalidated volume, abort to access */
                        }
                } else {        /* Could not take */
                        res = FR_TIMEOUT;
                }
#else
                if (!(disk_status(obj->fs->pdrv) & STA_NOINIT)) { /* Test if the hosting physical drive is kept initialized */
                        res = FR_OK;
                }
#endif
        }
        *rfs = (res == FR_OK) ? obj->fs : 0;    /* Return corresponding filesystem object if it is valid */
        return res;
}




/*---------------------------------------------------------------------------

   Public Functions (FatFs API)

----------------------------------------------------------------------------*/



/*-----------------------------------------------------------------------*/
/* API: Mount/Unmount a Logical Drive                                    */
/*-----------------------------------------------------------------------*/

FRESULT f_mount (
        FATFS* fs,                      /* Pointer to the filesystem object to be registered (NULL:unmount)*/
        const TCHAR* path,      /* Logical drive number to be mounted/unmounted */
        BYTE opt                        /* Mount option: 0=Do not mount (delayed mount), 1=Mount immediately */
)
{
        FATFS *cfs;
        int vol;
        FRESULT res;
        const TCHAR *rp = path;


        /* Get volume ID (logical drive number) */
        vol = get_ldnumber(&rp);
        if (vol < 0) return FR_INVALID_DRIVE;

        cfs = FatFs[vol];                       /* Pointer to the filesystem object of the volume */
        if (cfs) {                                      /* Unregister current filesystem object */
                FatFs[vol] = 0;
#if FF_FS_LOCK                                  /* Clear file lock semaphores correspond to this volume */
                clear_share(cfs);
#endif
#if FF_FS_REENTRANT                             /* Discard mutex of the current volume */
                ff_mutex_delete(vol);
#endif
                cfs->fs_type = 0;               /* Invalidate the filesystem object to be unregistered */
        }

        if (fs) {                                       /* Register new filesystem object */
                fs->pdrv = LD2PD(vol);  /* Volume hosting physical drive */
#if FF_FS_REENTRANT                             /* Create a volume mutex */
                fs->ldrv = (BYTE)vol;   /* Owner volume ID */
                if (!ff_mutex_create(vol)) return FR_INT_ERR;
#if FF_FS_LOCK
                if (SysLock == 0) {             /* Create a system mutex if needed */
                        if (!ff_mutex_create(FF_VOLUMES)) {
                                ff_mutex_delete(vol);
                                return FR_INT_ERR;
                        }
                        SysLock = 1;            /* System mutex is ready */
                }
#endif
#endif
                fs->fs_type = 0;                /* Invalidate the new filesystem object */
                FatFs[vol] = fs;                /* Register it */
        }

        if (opt == 0) return FR_OK;     /* Do not mount now, it will be mounted in subsequent file functions */

        res = mount_volume(&path, &fs, 0);      /* Force mounted the volume in this function */
        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Open or Create a File                                            */
/*-----------------------------------------------------------------------*/

FRESULT f_open (
        FIL* fp,                        /* Pointer to the blank file object */
        const TCHAR* path,      /* Pointer to the file name */
        BYTE mode                       /* Access mode and open mode flags */
)
{
        FRESULT res;
        FF_DIR dj;
        FATFS *fs;
        DEF_NAMEBUFF


        if (!fp) return FR_INVALID_OBJECT;      /* Reject null pointer */

        /* Get logical drive number and mount the volume if needed */
        mode &= FF_FS_READONLY ? FA_READ : FA_READ | FA_WRITE | FA_CREATE_ALWAYS | FA_CREATE_NEW | FA_OPEN_ALWAYS | FA_OPEN_APPEND;
        res = mount_volume(&path, &fs, mode);

        if (res == FR_OK) {
                fp->obj.fs = fs;
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&dj, path);   /* Follow the file path */
#if !FF_FS_READONLY     /* Read/Write configuration */
                if (res == FR_OK) {
                        if (dj.fn[NSFLAG] & NS_NONAME) {        /* Origin directory itself? */
                                res = FR_INVALID_NAME;
                        }
#if FF_FS_LOCK
                        else {
                                res = chk_share(&dj, (mode & ~FA_READ) ? 1 : 0);        /* Check if the file can be used */
                        }
#endif
                }
                /* Create or Open a file */
                if (mode & (FA_CREATE_ALWAYS | FA_OPEN_ALWAYS | FA_CREATE_NEW)) {
                        if (res != FR_OK) {                                     /* No file, create new */
                                if (res == FR_NO_FILE) {                /* There is no file to open, create a new entry */
#if FF_FS_LOCK
                                        res = enq_share() ? dir_register(&dj) : FR_TOO_MANY_OPEN_FILES;
#else
                                        res = dir_register(&dj);
#endif
                                }
                                mode |= FA_CREATE_ALWAYS;               /* File is created */
                        }
                        else {                                                          /* An object with the same name is already existing */
                                if (mode & FA_CREATE_NEW) {
                                        res = FR_EXIST;                         /* Cannot create as new file */
                                } else {
                                        if (dj.obj.attr & (AM_RDO | AM_DIR)) res = FR_DENIED;   /* Cannot overwrite it (R/O or directory) */
                                }
                        }
                        if (res == FR_OK && (mode & FA_CREATE_ALWAYS)) {        /* Truncate the file if overwrite mode */
                                DWORD tm = GET_FATTIME();
#if FF_FS_EXFAT
                                if (fs->fs_type == FS_EXFAT) {
                                        /* Get current allocation info */
                                        init_alloc_info(&fp->obj, 0);
                                        /* Set exFAT directory entry block initial state */
                                        memset(fs->dirbuf + 2, 0, 30);  /* Clear 85 entry except for NumSec */
                                        memset(fs->dirbuf + 38, 0, 26); /* Clear C0 entry except for NumName and NameHash */
                                        fs->dirbuf[XDIR_Attr] = AM_ARC;
                                        st_32(fs->dirbuf + XDIR_CrtTime, tm);   /* Set created time */
                                        st_32(fs->dirbuf + XDIR_ModTime, tm);   /* Set modified time (tmp setting) */
                                        fs->dirbuf[XDIR_GenFlags] = 1;
                                        res = store_xdir(&dj);
                                        if (res == FR_OK && fp->obj.sclust != 0) {      /* Remove the cluster chain if exist */
                                                res = remove_chain(&fp->obj, fp->obj.sclust, 0);
                                                fs->last_clst = fp->obj.sclust - 1;             /* Reuse the cluster hole */
                                        }
                                } else
#endif
                                {
                                        DWORD cl;
                                        /* Set FAT directory entry initial state */
                                        st_32(dj.dir + DIR_CrtTime, tm);        /* Set created time */
                                        st_32(dj.dir + DIR_ModTime, tm);        /* Set modified time (tmp setting) */
                                        cl = ld_clust(fs, dj.dir);                      /* Get current cluster chain */
                                        dj.dir[DIR_Attr] = AM_ARC;                      /* Reset attribute */
                                        st_clust(fs, dj.dir, 0);                        /* Reset file allocation info */
                                        st_32(dj.dir + DIR_FileSize, 0);
                                        fs->wflag = 1;
                                        if (cl != 0) {                                          /* Remove the cluster chain if exist */
                                                LBA_t sc = fs->winsect;

                                                res = remove_chain(&dj.obj, cl, 0);
                                                if (res == FR_OK) {
                                                        res = move_window(fs, sc);
                                                        fs->last_clst = cl - 1;         /* Reuse the cluster hole */
                                                }
                                        }
                                }
                        }
                }
                else {  /* Open an existing file */
                        if (res == FR_OK) {                                     /* Is the object exsiting? */
                                if (dj.obj.attr & AM_DIR) {             /* File open against a directory */
                                        res = FR_NO_FILE;
                                } else {
                                        if ((mode & FA_WRITE) && (dj.obj.attr & AM_RDO)) { /* Write mode open against R/O file */
                                                res = FR_DENIED;
                                        }
                                }
                        }
                }
                if (res == FR_OK) {
                        if (mode & FA_CREATE_ALWAYS) mode |= FA_MODIFIED;       /* Set file change flag if created or overwritten */
                        fp->dir_sect = fs->winsect;                     /* Pointer to the directory entry */
                        fp->dir_ptr = dj.dir;
#if FF_FS_LOCK
                        fp->obj.lockid = inc_share(&dj, (mode & ~FA_READ) ? 1 : 0);     /* Lock the file for this session */
                        if (fp->obj.lockid == 0) res = FR_INT_ERR;
#endif
                }

#else   /* R/O configuration */
                if (res == FR_OK) {
                        if (dj.fn[NSFLAG] & NS_NONAME) {        /* Is it origin directory itself? */
                                res = FR_INVALID_NAME;
                        } else {
                                if (dj.obj.attr & AM_DIR) {             /* Is it a directory? */
                                        res = FR_NO_FILE;
                                }
                        }
                }
#endif

                if (res == FR_OK) {
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {
                                init_alloc_info(&fp->obj, &dj);
                        } else
#endif
                        {
                                fp->obj.sclust = ld_clust(fs, dj.dir);                                  /* Get object allocation info */
                                fp->obj.objsize = ld_32(dj.dir + DIR_FileSize);
                        }
#if FF_USE_FASTSEEK
                        fp->cltbl = 0;          /* Disable fast seek mode */
#endif
                        fp->obj.id = fs->id;    /* Set current volume mount ID */
                        fp->flag = mode;        /* Set file access mode */
                        fp->err = 0;            /* Clear error flag */
                        fp->sect = 0;           /* Invalidate current data sector */
                        fp->fptr = 0;           /* Set file pointer top of the file */
#if !FF_FS_READONLY
#if !FF_FS_TINY
                        memset(fp->buf, 0, sizeof fp->buf);     /* Clear sector buffer */
#endif
                        if ((mode & FA_SEEKEND) && fp->obj.objsize > 0) {       /* Seek to end of file if FA_OPEN_APPEND is specified */
                                DWORD bcs, clst;
                                FSIZE_t ofs;

                                fp->fptr = fp->obj.objsize;                     /* Offset to seek */
                                bcs = (DWORD)fs->csize * SS(fs);        /* Cluster size in byte */
                                clst = fp->obj.sclust;                          /* Follow the cluster chain */
                                for (ofs = fp->obj.objsize; res == FR_OK && ofs > bcs; ofs -= bcs) {
                                        clst = get_fat(&fp->obj, clst);
                                        if (clst <= 1) res = FR_INT_ERR;
                                        if (clst == 0xFFFFFFFF) res = FR_DISK_ERR;
                                }
                                fp->clust = clst;
                                if (res == FR_OK && ofs % SS(fs)) {     /* Fill sector buffer if not on the sector boundary */
                                        LBA_t sec = clst2sect(fs, clst);

                                        if (sec == 0) {
                                                res = FR_INT_ERR;
                                        } else {
                                                fp->sect = sec + (DWORD)(ofs / SS(fs));
#if !FF_FS_TINY
                                                if (disk_read(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) res = FR_DISK_ERR;
#endif
                                        }
                                }
#if FF_FS_LOCK
                                if (res != FR_OK) dec_share(fp->obj.lockid); /* Decrement file open counter if seek failed */
#endif
                        }
#endif
                }

                FREE_NAMEBUFF();
        }

        if (res != FR_OK) fp->obj.fs = 0;       /* Invalidate file object on error */

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Read File                                                        */
/*-----------------------------------------------------------------------*/

FRESULT f_read (
        FIL* fp,        /* Open file to be read */
        void* buff,     /* Data buffer to store the read data */
        UINT btr,       /* Number of bytes to read */
        UINT* br        /* Number of bytes read */
)
{
        FRESULT res;
        FATFS *fs;
        LBA_t sect;
        FSIZE_t remain;
        UINT rcnt, cc, csect;
        BYTE *rbuff = (BYTE*)buff;


        *br = 0;        /* Clear read byte counter */
        res = validate(&fp->obj, &fs);                          /* Check validity of the file object */
        if (res != FR_OK || (res = (FRESULT)fp->err) != FR_OK) LEAVE_FF(fs, res);       /* Check validity */
        if (!(fp->flag & FA_READ)) LEAVE_FF(fs, FR_DENIED); /* Check access mode */
        remain = fp->obj.objsize - fp->fptr;
        if (btr > remain) btr = (UINT)remain;           /* Truncate btr by remaining bytes */

        for ( ; btr > 0; btr -= rcnt, *br += rcnt, rbuff += rcnt, fp->fptr += rcnt) {   /* Repeat until btr bytes read */
                if (fp->fptr % SS(fs) == 0) {                   /* On the sector boundary? */
                        csect = (UINT)(fp->fptr / SS(fs) & (fs->csize - 1));    /* Sector offset in the cluster */
                        if (csect == 0) {                                       /* On the cluster boundary? */
                                DWORD clst;

                                if (fp->fptr == 0) {                    /* On the top of the file? */
                                        clst = fp->obj.sclust;          /* Follow cluster chain from the origin */
                                } else {                                                /* Middle or end of the file */
#if FF_USE_FASTSEEK
                                        if (fp->cltbl) {
                                                clst = clmt_clust(fp, fp->fptr);        /* Get cluster# from the CLMT */
                                        } else
#endif
                                        {
                                                clst = get_fat(&fp->obj, fp->clust);    /* Follow cluster chain on the FAT */
                                        }
                                }
                                if (clst < 2) ABORT(fs, FR_INT_ERR);
                                if (clst == 0xFFFFFFFF) ABORT(fs, FR_DISK_ERR);
                                fp->clust = clst;                               /* Update current cluster */
                        }
                        sect = clst2sect(fs, fp->clust);        /* Get current sector */
                        if (sect == 0) ABORT(fs, FR_INT_ERR);
                        sect += csect;
                        cc = btr / SS(fs);                                      /* When remaining bytes >= sector size, */
                        if (cc > 0) {                                           /* Read maximum contiguous sectors directly */
                                if (csect + cc > fs->csize) {   /* Clip at cluster boundary */
                                        cc = fs->csize - csect;
                                }
                                if (disk_read(fs->pdrv, rbuff, sect, cc) != RES_OK) ABORT(fs, FR_DISK_ERR);
#if !FF_FS_READONLY && FF_FS_MINIMIZE <= 2              /* Replace one of the read sectors with cached data if it contains a dirty sector */
#if FF_FS_TINY
                                if (fs->wflag && fs->winsect - sect < cc) {
                                        memcpy(rbuff + ((fs->winsect - sect) * SS(fs)), fs->win, SS(fs));
                                }
#else
                                if ((fp->flag & FA_DIRTY) && fp->sect - sect < cc) {
                                        memcpy(rbuff + ((fp->sect - sect) * SS(fs)), fp->buf, SS(fs));
                                }
#endif
#endif
                                rcnt = SS(fs) * cc;                             /* Number of bytes transferred */
                                continue;
                        }
#if !FF_FS_TINY
                        if (fp->sect != sect) {                 /* Load data sector if not in cache */
#if !FF_FS_READONLY
                                if (fp->flag & FA_DIRTY) {              /* Write-back dirty sector cache */
                                        if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);
                                        fp->flag &= (BYTE)~FA_DIRTY;
                                }
#endif
                                if (disk_read(fs->pdrv, fp->buf, sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);    /* Fill sector cache */
                        }
#endif
                        fp->sect = sect;
                }
                rcnt = SS(fs) - (UINT)fp->fptr % SS(fs);        /* Number of bytes remains in the sector */
                if (rcnt > btr) rcnt = btr;                                     /* Clip it by btr if needed */
#if FF_FS_TINY
                if (move_window(fs, fp->sect) != FR_OK) ABORT(fs, FR_DISK_ERR); /* Move sector window */
                memcpy(rbuff, fs->win + fp->fptr % SS(fs), rcnt);       /* Extract partial sector */
#else
                memcpy(rbuff, fp->buf + fp->fptr % SS(fs), rcnt);       /* Extract partial sector */
#endif
        }

        LEAVE_FF(fs, FR_OK);
}




#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* API: Write File                                                       */
/*-----------------------------------------------------------------------*/

FRESULT f_write (
        FIL* fp,                        /* Open file to be written */
        const void* buff,       /* Data to be written */
        UINT btw,                       /* Number of bytes to write */
        UINT* bw                        /* Number of bytes written */
)
{
        FRESULT res;
        FATFS *fs;
        DWORD clst;
        LBA_t sect;
        UINT wcnt, cc, csect;
        const BYTE *wbuff = (const BYTE*)buff;


        *bw = 0;        /* Clear write byte counter */
        res = validate(&fp->obj, &fs);                  /* Check validity of the file object */
        if (res != FR_OK || (res = (FRESULT)fp->err) != FR_OK) LEAVE_FF(fs, res);       /* Check validity */
        if (!(fp->flag & FA_WRITE)) LEAVE_FF(fs, FR_DENIED);    /* Check access mode */

        /* Check fptr wrap-around (file size cannot reach 4 GiB at FAT volume) */
        if ((!FF_FS_EXFAT || fs->fs_type != FS_EXFAT) && (DWORD)(fp->fptr + btw) < (DWORD)fp->fptr) {
                btw = (UINT)(0xFFFFFFFF - (DWORD)fp->fptr);
        }

        for ( ; btw > 0; btw -= wcnt, *bw += wcnt, wbuff += wcnt, fp->fptr += wcnt, fp->obj.objsize = (fp->fptr > fp->obj.objsize) ? fp->fptr : fp->obj.objsize) {      /* Repeat until all data written */
                if (fp->fptr % SS(fs) == 0) {           /* On the sector boundary? */
                        csect = (UINT)(fp->fptr / SS(fs)) & (fs->csize - 1);    /* Sector offset in the cluster */
                        if (csect == 0) {                               /* On the cluster boundary? */
                                if (fp->fptr == 0) {            /* On the top of the file? */
                                        clst = fp->obj.sclust;  /* Follow from the origin */
                                        if (clst == 0) {                /* If no cluster is allocated, */
                                                clst = create_chain(&fp->obj, 0);       /* create a new cluster chain */
                                        }
                                } else {                                        /* On the middle or end of the file */
#if FF_USE_FASTSEEK
                                        if (fp->cltbl) {
                                                clst = clmt_clust(fp, fp->fptr);        /* Get cluster# from the CLMT */
                                        } else
#endif
                                        {
                                                clst = create_chain(&fp->obj, fp->clust);       /* Follow or stretch cluster chain on the FAT */
                                        }
                                }
                                if (clst == 0) break;           /* Could not allocate a new cluster (disk full) */
                                if (clst == 1) ABORT(fs, FR_INT_ERR);
                                if (clst == 0xFFFFFFFF) ABORT(fs, FR_DISK_ERR);
                                fp->clust = clst;                       /* Update current cluster */
                                if (fp->obj.sclust == 0) fp->obj.sclust = clst; /* Set start cluster if the first write */
                        }
#if FF_FS_TINY
                        if (fs->winsect == fp->sect && sync_window(fs) != FR_OK) ABORT(fs, FR_DISK_ERR);        /* Write-back sector cache */
#else
                        if (fp->flag & FA_DIRTY) {              /* Write-back sector cache */
                                if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);
                                fp->flag &= (BYTE)~FA_DIRTY;
                        }
#endif
                        sect = clst2sect(fs, fp->clust);        /* Get current sector */
                        if (sect == 0) ABORT(fs, FR_INT_ERR);
                        sect += csect;
                        cc = btw / SS(fs);                              /* When remaining bytes >= sector size, */
                        if (cc > 0) {                                   /* Write maximum contiguous sectors directly */
                                if (csect + cc > fs->csize) {   /* Clip at cluster boundary */
                                        cc = fs->csize - csect;
                                }
                                if (disk_write(fs->pdrv, wbuff, sect, cc) != RES_OK) ABORT(fs, FR_DISK_ERR);
#if FF_FS_MINIMIZE <= 2
#if FF_FS_TINY
                                if (fs->winsect - sect < cc) {  /* Refill sector cache if it gets invalidated by the direct write */
                                        memcpy(fs->win, wbuff + ((fs->winsect - sect) * SS(fs)), SS(fs));
                                        fs->wflag = 0;
                                }
#else
                                if (fp->sect - sect < cc) { /* Refill sector cache if it gets invalidated by the direct write */
                                        memcpy(fp->buf, wbuff + ((fp->sect - sect) * SS(fs)), SS(fs));
                                        fp->flag &= (BYTE)~FA_DIRTY;
                                }
#endif
#endif
                                wcnt = SS(fs) * cc;             /* Number of bytes transferred */
                                continue;
                        }
#if FF_FS_TINY
                        if (fp->fptr >= fp->obj.objsize) {      /* Avoid silly cache filling on the growing edge */
                                if (sync_window(fs) != FR_OK) ABORT(fs, FR_DISK_ERR);
                                fs->winsect = sect;
                        }
#else
                        if (fp->sect != sect &&                 /* Fill sector cache with file data */
                                fp->fptr < fp->obj.objsize &&
                                disk_read(fs->pdrv, fp->buf, sect, 1) != RES_OK) {
                                        ABORT(fs, FR_DISK_ERR);
                        }
#endif
                        fp->sect = sect;
                }
                wcnt = SS(fs) - (UINT)fp->fptr % SS(fs);        /* Number of bytes remains in the sector */
                if (wcnt > btw) wcnt = btw;                                     /* Clip it by btw if needed */
#if FF_FS_TINY
                if (move_window(fs, fp->sect) != FR_OK) ABORT(fs, FR_DISK_ERR); /* Move sector window */
                memcpy(fs->win + fp->fptr % SS(fs), wbuff, wcnt);       /* Fit data to the sector */
                fs->wflag = 1;
#else
                memcpy(fp->buf + fp->fptr % SS(fs), wbuff, wcnt);       /* Fit data to the sector */
                fp->flag |= FA_DIRTY;
#endif
        }

        fp->flag |= FA_MODIFIED;                                /* Set file change flag */

        LEAVE_FF(fs, FR_OK);
}




/*-----------------------------------------------------------------------*/
/* API: Synchronize the File                                             */
/*-----------------------------------------------------------------------*/

FRESULT f_sync (
        FIL* fp         /* Open file to be synced */
)
{
        FRESULT res;
        FATFS *fs;


        res = validate(&fp->obj, &fs);  /* Check validity of the file object */
        if (res == FR_OK) {
                if (fp->flag & FA_MODIFIED) {   /* Is there any change to the file? */
#if !FF_FS_TINY
                        if (fp->flag & FA_DIRTY) {      /* Write-back cached data if needed */
                                if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) LEAVE_FF(fs, FR_DISK_ERR);
                                fp->flag &= (BYTE)~FA_DIRTY;
                        }
#endif
                        /* Update the directory entry */
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {
                                res = fill_first_frag(&fp->obj);        /* Fill first fragment on the FAT if needed */
                                if (res == FR_OK) {
                                        res = fill_last_frag(&fp->obj, fp->clust, 0xFFFFFFFF);  /* Fill last fragment on the FAT if needed */
                                }
                                if (res == FR_OK) {
                                        FF_DIR dj;
                                        DEF_NAMEBUFF

                                        INIT_NAMEBUFF(fs);
                                        res = load_obj_xdir(&dj, &fp->obj);     /* Load directory entry block */
                                        if (res == FR_OK) {
                                                fs->dirbuf[XDIR_Attr] |= AM_ARC;                                        /* Set archive attribute to indicate that the file has been changed */
                                                fs->dirbuf[XDIR_GenFlags] = fp->obj.stat | 1;           /* Update file allocation information */
                                                st_32(fs->dirbuf + XDIR_FstClus, fp->obj.sclust);       /* Update start cluster */
                                                st_64(fs->dirbuf + XDIR_FileSize, fp->obj.objsize);     /* Update file size */
                                                st_64(fs->dirbuf + XDIR_ValidFileSize, fp->obj.objsize);        /* (FatFs does not support Valid File Size feature) */
                                                st_32(fs->dirbuf + XDIR_ModTime, GET_FATTIME());        /* Update modified time */
                                                fs->dirbuf[XDIR_ModTime10] = 0;
                                                fs->dirbuf[XDIR_ModTZ] = 0;
                                                st_32(fs->dirbuf + XDIR_AccTime, 0);                            /* Invalidate last access time */
                                                fs->dirbuf[XDIR_AccTZ] = 0;
                                                res = store_xdir(&dj);                                                          /* Restore it to the directory */
                                                if (res == FR_OK) {
                                                        res = sync_fs(fs);
                                                        fp->flag &= (BYTE)~FA_MODIFIED;
                                                }
                                        }
                                        FREE_NAMEBUFF();
                                }
                        } else
#endif
                        {
                                res = move_window(fs, fp->dir_sect);
                                if (res == FR_OK) {
                                        BYTE *dir = fp->dir_ptr;

                                        dir[DIR_Attr] |= AM_ARC;                                        /* Set archive attribute to indicate that the file has been changed */
                                        st_clust(fp->obj.fs, dir, fp->obj.sclust);      /* Update file allocation information  */
                                        st_32(dir + DIR_FileSize, (DWORD)fp->obj.objsize);      /* Update file size */
                                        st_32(dir + DIR_ModTime, GET_FATTIME());        /* Update modified time */
                                        st_16(dir + DIR_LstAccDate, 0);                         /* Invalidate last access date */
                                        fs->wflag = 1;
                                        res = sync_fs(fs);                                                      /* Restore it to the directory */
                                        fp->flag &= (BYTE)~FA_MODIFIED;
                                }
                        }
                }
        }

        LEAVE_FF(fs, res);
}

#endif /* !FF_FS_READONLY */




/*-----------------------------------------------------------------------*/
/* API: Close File                                                       */
/*-----------------------------------------------------------------------*/

FRESULT f_close (
        FIL* fp         /* Open file to be closed */
)
{
        FRESULT res;
        FATFS *fs;

#if !FF_FS_READONLY
        res = f_sync(fp);                                       /* Flush cached data */
        if (res == FR_OK)
#endif
        {
                res = validate(&fp->obj, &fs);  /* Lock volume */
                if (res == FR_OK) {
#if FF_FS_LOCK
                        res = dec_share(fp->obj.lockid);                /* Decrement file open counter */
                        if (res == FR_OK) fp->obj.fs = 0;       /* Invalidate file object */
#else
                        fp->obj.fs = 0; /* Invalidate file object */
#endif
#if FF_FS_REENTRANT
                        unlock_volume(fs, FR_OK);               /* Unlock volume */
#endif
                }
        }
        return res;
}




#if FF_FS_RPATH >= 1
/*-----------------------------------------------------------------------*/
/* API: Change Current Drive                                             */
/*-----------------------------------------------------------------------*/

FRESULT f_chdrive (
        const TCHAR* path               /* Drive number to set */
)
{
        int vol;


        /* Get logical drive number */
        vol = get_ldnumber(&path);
        if (vol < 0) return FR_INVALID_DRIVE;
        CurrVol = (BYTE)vol;    /* Set it as current volume */

        return FR_OK;
}




/*-----------------------------------------------------------------------*/
/* API: Change Current Directory                                         */
/*-----------------------------------------------------------------------*/

FRESULT f_chdir (
        const TCHAR* path       /* Pointer to the directory path */
)
{
        FRESULT res;
        FF_DIR dj;
        FATFS *fs;
        DEF_NAMEBUFF


        res = mount_volume(&path, &fs, 0);      /* Get logical drive and mount the volume if needed */
        if (res == FR_OK) {
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&dj, path);           /* Follow the path */
                if (res == FR_OK) {                                     /* Follow completed */
                        if (dj.fn[NSFLAG] & NS_NONAME) {        /* Is it the start directory itself? */
#if FF_FS_EXFAT
                                if (fs->fs_type == FS_EXFAT) {
                                        memcpy(&fs->xcwds, &fs->xcwds2, sizeof fs->xcwds);
                                }
#endif
                                fs->cdir = dj.obj.sclust;
                        } else {
                                if (dj.obj.attr & AM_DIR) {     /* It is a sub-directory */
#if FF_FS_EXFAT
                                        if (fs->fs_type == FS_EXFAT) {
                                                memcpy(&fs->xcwds, &fs->xcwds2, sizeof fs->xcwds);
                                                fs->cdir = fs->xcwds.tbl[fs->xcwds.depth].d_scl;        /* Sub-directory cluster */
                                        } else
#endif
                                        {
                                                fs->cdir = ld_clust(fs, dj.dir);        /* Sub-directory cluster */
                                        }
                                } else {
                                        res = FR_NO_PATH;               /* Reached but a file */
                                }
                        }
                }
                FREE_NAMEBUFF();
                if (res == FR_NO_FILE) res = FR_NO_PATH;
#if FF_STR_VOLUME_ID == 2       /* Also current drive is changed if in Unix style volume ID */
                if (res == FR_OK) {
                        UINT i;

                        for (i = FF_VOLUMES - 1; i && fs != FatFs[i]; i--) ;    /* Set current drive */
                        CurrVol = (BYTE)i;
                }
#endif
        }

        LEAVE_FF(fs, res);
}




#if FF_FS_RPATH >= 2
/*-----------------------------------------------------------------------*/
/* API: Get Curent Directory                                             */
/*-----------------------------------------------------------------------*/

FRESULT f_getcwd (
        TCHAR* buff,    /* Pointer to the buffer to store the current direcotry path */
        UINT len                /* Size of buff in unit of TCHAR */
)
{
        FRESULT res;
        FF_DIR dj;
        FATFS *fs;
#if FF_VOLUMES >= 2
        UINT vl;
#if FF_STR_VOLUME_ID
        const char *vid;
#endif
#endif
        FILINFO fno;
        DEF_NAMEBUFF


        buff[0] = 0;    /* A null str to get current drive */
        res = mount_volume((const TCHAR**)&buff, &fs, 0);
        if (res == FR_OK) {
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
#if FF_FS_EXFAT
                if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                        UINT wi = 0;
                        UINT di, ni;

#if FF_VOLUMES >= 2                     /* Add drive prefix if needed */
#if FF_STR_VOLUME_ID == 0       /* Numeric volume ID */
                        if (wi < len) buff[wi++] = '0' + CurrVol;
#else                                           /* String volume ID */
                        if (FF_STR_VOLUME_ID == 2 && wi < len) buff[wi++] = '/';
                        for (vid = (const char*)VolumeStr[CurrVol]; *vid && wi < len; buff[wi++] = *vid++) ;
#endif
                        if (FF_STR_VOLUME_ID <= 1 && wi < len) buff[wi++] = ':';
#endif
                        if (wi < len) buff[wi++] = '/';
                        for (di = 0; wi < len && di < fs->xcwds.depth; di++) {  /* Follow current directory path with cwd structure */
                                dj.obj.sclust = fs->xcwds.tbl[di].d_scl;                /* Open this directory */
                                dj.obj.stat = (BYTE)fs->xcwds.tbl[di].d_size;
                                dj.obj.objsize = fs->xcwds.tbl[di].d_size & 0xFFFFFF00;
                                res = dir_sdi(&dj, fs->xcwds.tbl[di].nxt_ofs);  /* Find next directory */
                                if (res != FR_OK) break;
                                res = DIR_READ_FILE(&dj);                                               /* Get the directory name */
                                if (res != FR_OK) break;
                                get_fileinfo(&dj, &fno);
                                if (di > 0 && wi < len) buff[wi++] = '/';               /* Add the directory name with a directory separator */
                                for (ni = 0; fno.fname[ni] && wi < len; buff[wi++] = fno.fname[ni++]) ;
                        }
                        if (wi == len) {        /* Buffer overflow? */
                                res = FR_NOT_ENOUGH_CORE;
                        } else {
                                buff[wi] = 0;   /* Terminate the string */
                        }
                }
                else
#endif
                {       /* On the FAT/FAT32 volume */
                        TCHAR *tp = buff;
                        UINT i, nl;
                        DWORD ccl;

                        /* Follow parent directories toward the root directory and create the cwd path */
                        i = len;                        /* Bottom of buffer (directory stack base) */
                        dj.obj.sclust = fs->cdir;                               /* Start to follow upper directory from current directory */
                        while ((ccl = dj.obj.sclust) != 0) {    /* Repeat while current directory is a sub-directory */
                                res = dir_sdi(&dj, 1 * SZDIRE);         /* Get parent directory */
                                if (res != FR_OK) break;
                                res = move_window(fs, dj.sect);
                                if (res != FR_OK) break;
                                dj.obj.sclust = ld_clust(fs, dj.dir);   /* Go to parent directory */
                                res = dir_sdi(&dj, 0);
                                if (res != FR_OK) break;
                                do {                                                            /* Find the entry links to this sub-directory */
                                        res = DIR_READ_FILE(&dj);
                                        if (res != FR_OK) break;
                                        if (ccl == ld_clust(fs, dj.dir)) break; /* Found the entry */
                                        res = dir_next(&dj, 0);
                                } while (res == FR_OK);
                                if (res == FR_NO_FILE) res = FR_INT_ERR;        /* It cannot be 'not found'. */
                                if (res != FR_OK) break;
                                get_fileinfo(&dj, &fno);                        /* Get the directory name and push it to the buffer */
                                for (nl = 0; fno.fname[nl]; nl++) ;     /* Name length */
                                if (i < nl + 1) {       /* Insufficient space to store the path name? */
                                        res = FR_NOT_ENOUGH_CORE; break;
                                }
                                while (nl) buff[--i] = fno.fname[--nl]; /* Stack the name */
                                buff[--i] = '/';
                        }
                        if (res == FR_OK) {
                                if (i == len) buff[--i] = '/';  /* Is it the root-directory? */
#if FF_VOLUMES >= 2                     /* Put drive prefix */
                                vl = 0;
#if FF_STR_VOLUME_ID >= 1       /* String volume ID */
                                for (nl = 0, vid = (const char*)VolumeStr[CurrVol]; vid[nl]; nl++) ;    /* Volume ID length */
                                if (i >= nl + 2) {
                                        if (FF_STR_VOLUME_ID == 2) *tp++ = '/'; /* Unix style */
                                        for (vl = 0; vl < nl; *tp++ = vid[vl], vl++) ;
                                        if (FF_STR_VOLUME_ID == 1) *tp++ = ':'; /* DOS/Windows style */
                                        vl++;
                                }
#else                                           /* Numeric volume ID */
                                if (i >= 3) {
                                        *tp++ = '0' + CurrVol;
                                        *tp++ = ':';
                                        vl = 2;
                                }
#endif
                                if (vl == 0) res = FR_NOT_ENOUGH_CORE;
#endif
                                /* Add current directory path */
                                if (res == FR_OK) {
                                        do {    /* Copy stacked path string */
                                                *tp++ = buff[i++];
                                        } while (i < len);
                                }
                        }
                        *tp = 0;
                }
                FREE_NAMEBUFF();
        }

        LEAVE_FF(fs, res);
}

#endif /* FF_FS_RPATH >= 2 */
#endif /* FF_FS_RPATH >= 1 */



#if FF_FS_MINIMIZE <= 2
/*-----------------------------------------------------------------------*/
/* API: Seek File Read/Write Pointer                                     */
/*-----------------------------------------------------------------------*/

FRESULT f_lseek (
        FIL* fp,                /* Pointer to the file object */
        FSIZE_t ofs             /* File pointer from top of file */
)
{
        FRESULT res;
        FATFS *fs;
        DWORD clst, bcs;
        LBA_t nsect;
        FSIZE_t ifptr;


        res = validate(&fp->obj, &fs);          /* Check validity of the file object */
        if (res == FR_OK) res = (FRESULT)fp->err;
#if FF_FS_EXFAT && !FF_FS_READONLY
        if (res == FR_OK && fs->fs_type == FS_EXFAT) {
                res = fill_last_frag(&fp->obj, fp->clust, 0xFFFFFFFF);  /* Fill last fragment on the FAT if needed */
        }
#endif
        if (res != FR_OK) LEAVE_FF(fs, res);

#if FF_USE_FASTSEEK
        if (fp->cltbl) {        /* Fast seek */
                DWORD cl, pcl, ncl, tcl, tlen, ulen;
                DWORD *tbl;
                LBA_t dsc;

                if (ofs == CREATE_LINKMAP) {    /* Create CLMT */
                        tbl = fp->cltbl;
                        tlen = *tbl++; ulen = 2;        /* Given table size and required table size */
                        cl = fp->obj.sclust;            /* Origin of the chain */
                        if (cl != 0) {
                                do {
                                        /* Get a fragment */
                                        tcl = cl; ncl = 0; ulen += 2;   /* Top, length and used items */
                                        do {
                                                pcl = cl; ncl++;
                                                cl = get_fat(&fp->obj, cl);
                                                if (cl <= 1) ABORT(fs, FR_INT_ERR);
                                                if (cl == 0xFFFFFFFF) ABORT(fs, FR_DISK_ERR);
                                        } while (cl == pcl + 1);
                                        if (ulen <= tlen) {             /* Store the length and top of the fragment */
                                                *tbl++ = ncl; *tbl++ = tcl;
                                        }
                                } while (cl < fs->n_fatent);    /* Repeat until end of chain */
                        }
                        *fp->cltbl = ulen;      /* Number of items used */
                        if (ulen <= tlen) {
                                *tbl = 0;               /* Terminate table */
                        } else {
                                res = FR_NOT_ENOUGH_CORE;       /* Given table size is smaller than required */
                        }
                } else {                                                /* Fast seek */
                        if (ofs > fp->obj.objsize) ofs = fp->obj.objsize;       /* Clip offset at the file size */
                        fp->fptr = ofs;                         /* Set file pointer */
                        if (ofs > 0) {
                                fp->clust = clmt_clust(fp, ofs - 1);
                                dsc = clst2sect(fs, fp->clust);
                                if (dsc == 0) ABORT(fs, FR_INT_ERR);
                                dsc += (DWORD)((ofs - 1) / SS(fs)) & (fs->csize - 1);
                                if (fp->fptr % SS(fs) && dsc != fp->sect) {     /* Refill sector cache if needed */
#if !FF_FS_TINY
#if !FF_FS_READONLY
                                        if (fp->flag & FA_DIRTY) {              /* Write-back dirty sector cache */
                                                if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);
                                                fp->flag &= (BYTE)~FA_DIRTY;
                                        }
#endif
                                        if (disk_read(fs->pdrv, fp->buf, dsc, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);     /* Load current sector */
#endif
                                        fp->sect = dsc;
                                }
                        }
                }
        } else
#endif

        /* Normal Seek */
        {
#if FF_FS_EXFAT
                if (fs->fs_type != FS_EXFAT && ofs >= 0x100000000) ofs = 0xFFFFFFFF;    /* Clip at 4 GiB - 1 if at FATxx */
#endif
                if (ofs > fp->obj.objsize && (FF_FS_READONLY || !(fp->flag & FA_WRITE))) {      /* In read-only mode, clip offset with the file size */
                        ofs = fp->obj.objsize;
                }
                ifptr = fp->fptr;
                fp->fptr = nsect = 0;
                if (ofs > 0) {
                        bcs = (DWORD)fs->csize * SS(fs);        /* Cluster size (byte) */
                        if (ifptr > 0 &&
                                (ofs - 1) / bcs >= (ifptr - 1) / bcs) { /* When seek to same or following cluster, */
                                fp->fptr = (ifptr - 1) & ~(FSIZE_t)(bcs - 1);   /* start from the current cluster */
                                ofs -= fp->fptr;
                                clst = fp->clust;
                        } else {                                                                        /* When seek to back cluster, */
                                clst = fp->obj.sclust;                                  /* start from the first cluster */
#if !FF_FS_READONLY
                                if (clst == 0) {                                                /* If no cluster chain, create a new chain */
                                        clst = create_chain(&fp->obj, 0);
                                        if (clst == 1) ABORT(fs, FR_INT_ERR);
                                        if (clst == 0xFFFFFFFF) ABORT(fs, FR_DISK_ERR);
                                        fp->obj.sclust = clst;
                                }
#endif
                                fp->clust = clst;
                        }
                        if (clst != 0) {
                                while (ofs > bcs) {                                             /* Cluster following loop */
                                        ofs -= bcs; fp->fptr += bcs;
#if !FF_FS_READONLY
                                        if (fp->flag & FA_WRITE) {                      /* Check if in write mode or not */
                                                if (FF_FS_EXFAT && fp->fptr > fp->obj.objsize) {        /* No FAT chain object needs correct objsize to generate FAT value */
                                                        fp->obj.objsize = fp->fptr;
                                                        fp->flag |= FA_MODIFIED;
                                                }
                                                clst = create_chain(&fp->obj, clst);    /* Follow chain with forceed stretch */
                                                if (clst == 0) {                                /* Clip file size in case of disk full */
                                                        ofs = 0; break;
                                                }
                                        } else
#endif
                                        {
                                                clst = get_fat(&fp->obj, clst); /* Follow cluster chain if not in write mode */
                                        }
                                        if (clst == 0xFFFFFFFF) ABORT(fs, FR_DISK_ERR);
                                        if (clst <= 1 || clst >= fs->n_fatent) ABORT(fs, FR_INT_ERR);
                                        fp->clust = clst;
                                }
                                fp->fptr += ofs;
                                if (ofs % SS(fs)) {
                                        nsect = clst2sect(fs, clst);    /* Current sector */
                                        if (nsect == 0) ABORT(fs, FR_INT_ERR);
                                        nsect += (DWORD)(ofs / SS(fs));
                                }
                        }
                }
                if (!FF_FS_READONLY && fp->fptr > fp->obj.objsize) {    /* Set file change flag if the file size is extended */
                        fp->obj.objsize = fp->fptr;
                        fp->flag |= FA_MODIFIED;
                }
                if (fp->fptr % SS(fs) && nsect != fp->sect) {   /* Fill sector cache if needed */
#if !FF_FS_TINY
#if !FF_FS_READONLY
                        if (fp->flag & FA_DIRTY) {                      /* Write-back dirty sector cache */
                                if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);
                                fp->flag &= (BYTE)~FA_DIRTY;
                        }
#endif
                        if (disk_read(fs->pdrv, fp->buf, nsect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);   /* Fill sector cache */
#endif
                        fp->sect = nsect;
                }
        }

        LEAVE_FF(fs, res);
}



#if FF_FS_MINIMIZE <= 1
/*-----------------------------------------------------------------------*/
/* API: Create a Directory Object                                        */
/*-----------------------------------------------------------------------*/

FRESULT f_opendir (
        FF_DIR* dp,                     /* Pointer to directory object to create */
        const TCHAR* path       /* Pointer to the directory path */
)
{
        FRESULT res;
        FATFS *fs;
        DEF_NAMEBUFF


        if (!dp) return FR_INVALID_OBJECT;      /* Reject null pointer */

        res = mount_volume(&path, &fs, 0);      /* Get logical drive and mount the volume if needed */
        if (res == FR_OK) {
                dp->obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(dp, path);                    /* Follow the path to the directory */
                if (res == FR_OK) {                                             /* Follow completed */
                        if (!(dp->fn[NSFLAG] & NS_NONAME)) {    /* It is neither the origin directory itself nor dot name in exFAT */
                                if (dp->obj.attr & AM_DIR) {            /* This object is a sub-directory */
#if FF_FS_EXFAT
                                        if (fs->fs_type == FS_EXFAT) {
                                                init_alloc_info(&dp->obj, dp);  /* Get object allocation info */
                                        } else
#endif
                                        {
                                                dp->obj.sclust = ld_clust(fs, dp->dir); /* Get object allocation info */
                                        }
                                } else {                                                /* This object is a file */
                                        res = FR_NO_PATH;
                                }
                        }
                        if (res == FR_OK) {
                                dp->obj.id = fs->id;            /* Set current volume mount ID */
                                res = dir_sdi(dp, 0);           /* Rewind directory */
#if FF_FS_LOCK
                                if (res == FR_OK) {
                                        if (dp->obj.sclust) {   /* Is this a sub-directory? */
                                                dp->obj.lockid = inc_share(dp, 0);      /* Lock the sub-directory */
                                                if (!dp->obj.lockid) res = FR_TOO_MANY_OPEN_FILES;
                                        } else {
                                                dp->obj.lockid = 0;     /* Root directory does not need to be locked */
                                        }
                                }
#endif
                        }
                }
                FREE_NAMEBUFF();
                if (res == FR_NO_FILE) res = FR_NO_PATH;
        }
        if (res != FR_OK) dp->obj.fs = 0;               /* Invalidate the directory object if function failed */

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Close Directory                                                  */
/*-----------------------------------------------------------------------*/

FRESULT f_closedir (
        FF_DIR *dp              /* Pointer to the directory object to be closed */
)
{
        FRESULT res;
        FATFS *fs;


        res = validate(&dp->obj, &fs);  /* Check validity of the file object */
        if (res == FR_OK) {
#if FF_FS_LOCK
                if (dp->obj.lockid) res = dec_share(dp->obj.lockid);    /* Decrement sub-directory open counter */
                if (res == FR_OK) dp->obj.fs = 0;       /* Invalidate directory object */
#else
                dp->obj.fs = 0; /* Invalidate directory object */
#endif
#if FF_FS_REENTRANT
                unlock_volume(fs, FR_OK);       /* Unlock volume */
#endif
        }
        return res;
}




/*-----------------------------------------------------------------------*/
/* API: Read Directory Entries in Sequence                               */
/*-----------------------------------------------------------------------*/

FRESULT f_readdir (
        FF_DIR* dp,                     /* Pointer to the open directory object */
        FILINFO* fno            /* Pointer to file information to return */
)
{
        FRESULT res;
        FATFS *fs;
        DEF_NAMEBUFF


        res = validate(&dp->obj, &fs);  /* Check validity of the directory object */
        if (res == FR_OK) {
                if (!fno) {
                        res = dir_sdi(dp, 0);           /* Rewind the directory object */
                } else {
                        INIT_NAMEBUFF(fs);
                        fno->fname[0] = 0;                              /* Clear file information */
                        res = DIR_READ_FILE(dp);                /* Read an item */
                        if (res == FR_NO_FILE) res = FR_OK;     /* Ignore end of directory */
                        if (res == FR_OK) {                             /* A valid entry is found */
                                get_fileinfo(dp, fno);          /* Get the object information */
                                res = dir_next(dp, 0);          /* Increment index for next */
                                if (res == FR_NO_FILE) res = FR_OK;     /* Ignore end of directory now */
                        }
                        FREE_NAMEBUFF();
                }
        }

        if (fno && res != FR_OK) fno->fname[0] = 0;     /* Clear the file information if any error occured */
        LEAVE_FF(fs, res);
}



#if FF_USE_FIND
/*-----------------------------------------------------------------------*/
/* API: Find Next File                                                   */
/*-----------------------------------------------------------------------*/

FRESULT f_findnext (
        FF_DIR* dp,             /* Pointer to the open directory object */
        FILINFO* fno    /* Pointer to the file information structure */
)
{
        FRESULT res;


        for (;;) {
                res = f_readdir(dp, fno);               /* Get a directory item */
                if (res != FR_OK || !fno || !fno->fname[0]) break;      /* Terminate if any error or end of directory */
                if (pattern_match(dp->pat, fno->fname, 0, FIND_RECURS)) break;          /* Test for the file name */
#if FF_USE_LFN && FF_USE_FIND == 2
                if (pattern_match(dp->pat, fno->altname, 0, FIND_RECURS)) break;        /* Test for alternative name if exist */
#endif
        }
        return res;
}



/*-----------------------------------------------------------------------*/
/* API: Find First File                                                  */
/*-----------------------------------------------------------------------*/

FRESULT f_findfirst (
        FF_DIR* dp,                             /* Pointer to the blank directory object */
        FILINFO* fno,                   /* Pointer to the file information structure */
        const TCHAR* path,              /* Pointer to the directory to open */
        const TCHAR* pattern    /* Pointer to the matching pattern */
)
{
        FRESULT res;


        dp->pat = pattern;              /* Save pointer to pattern string */
        res = f_opendir(dp, path);              /* Open the target directory */
        if (res == FR_OK) {
                res = f_findnext(dp, fno);      /* Find the first item */
        }
        return res;
}

#endif  /* FF_USE_FIND */



#if FF_FS_MINIMIZE == 0
/*-----------------------------------------------------------------------*/
/* API: Get File Status                                                  */
/*-----------------------------------------------------------------------*/

FRESULT f_stat (
        const TCHAR* path,      /* Pointer to the file path */
        FILINFO* fno            /* Pointer to file information to return */
)
{
        FRESULT res;
        FF_DIR dj;
        DEF_NAMEBUFF


        /* Get logical drive and mount the volume if needed */
        res = mount_volume(&path, &dj.obj.fs, 0);

        if (res == FR_OK) {
                INIT_NAMEBUFF(dj.obj.fs);
                res = follow_path(&dj, path);   /* Follow the file path */
                if (res == FR_OK) {                             /* Follow completed */
                        if (dj.fn[NSFLAG] & NS_NONAME) {        /* It is origin directory */
                                res = FR_INVALID_NAME;
                        } else {                                                        /* Found an object */
                                if (fno) get_fileinfo(&dj, fno);
                        }
                }
                FREE_NAMEBUFF();
        }

        if (fno && res != FR_OK) fno->fname[0] = 0;     /* Invalidate the file information if an error occured */
        LEAVE_FF(dj.obj.fs, res);
}



#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* API: Get Number of Free Clusters                                      */
/*-----------------------------------------------------------------------*/

FRESULT f_getfree (
        const TCHAR* path,      /* Logical drive number */
        DWORD* nclst,           /* Pointer to a variable to return number of free clusters */
        FATFS** fatfs           /* Pointer to a pointer to return corresponding filesystem object */
)
{
        FRESULT res;
        FATFS *fs;
        DWORD nfree, clst, stat;
        LBA_t sect;
        UINT i;
        FFOBJID obj;


        /* Get logical drive and mount the volume if needed */
        res = mount_volume(&path, &fs, 0);

        if (res == FR_OK) {
                *fatfs = fs;                            /* Return ptr to the fs object */
                /* If free_clst is valid, return it without full FAT scan */
                if (fs->free_clst <= fs->n_fatent - 2) {
                        *nclst = fs->free_clst;
                } else {
                        /* Scan FAT to obtain the correct free cluster count */
                        nfree = 0;
                        if (fs->fs_type == FS_FAT12) {  /* FAT12: Scan bit field FAT entries */
                                clst = 2; obj.fs = fs;
                                do {
                                        stat = get_fat(&obj, clst);
                                        if (stat == 0xFFFFFFFF) {
                                                res = FR_DISK_ERR; break;
                                        }
                                        if (stat == 1) {
                                                res = FR_INT_ERR; break;
                                        }
                                        if (stat == 0) nfree++;
                                } while (++clst < fs->n_fatent);
                        } else {
#if FF_FS_EXFAT
                                if (fs->fs_type == FS_EXFAT) {  /* exFAT: Scan allocation bitmap */
                                        BYTE bm;
                                        UINT b;

                                        clst = fs->n_fatent - 2;        /* Number of clusters */
                                        sect = fs->bitbase;                     /* Bitmap sector */
                                        i = 0;                                          /* Offset in the sector */
                                        do {    /* Counts numbuer of clear bits (free clusters) in the bitmap */
                                                if (i == 0) {   /* New sector? */
                                                        res = move_window(fs, sect++);
                                                        if (res != FR_OK) break;
                                                }
                                                for (b = 8, bm = ~fs->win[i]; b && clst; b--, clst--) { /* Count clear bits in a byte */
                                                        nfree += bm & 1;
                                                        bm >>= 1;
                                                }
                                                i = (i + 1) % SS(fs);   /* Next byte */
                                        } while (clst);
                                } else
#endif
                                {       /* FAT16/32: Scan WORD/DWORD FAT entries */
                                        clst = fs->n_fatent;    /* Number of entries */
                                        sect = fs->fatbase;             /* Top of the FAT */
                                        i = 0;                                  /* Offset in the sector */
                                        do {    /* Counts numbuer of entries with zero in the FAT */
                                                if (i == 0) {   /* New sector? */
                                                        res = move_window(fs, sect++);
                                                        if (res != FR_OK) break;
                                                }
                                                if (fs->fs_type == FS_FAT16) {
                                                        if (ld_16(fs->win + i) == 0) nfree++;   /* FAT16: Is this cluster free? */
                                                        i += 2; /* Next entry */
                                                } else {
                                                        if ((ld_32(fs->win + i) & 0x0FFFFFFF) == 0) nfree++;    /* FAT32: Is this cluster free? */
                                                        i += 4; /* Next entry */
                                                }
                                                i %= SS(fs);
                                        } while (--clst);
                                }
                        }
                        if (res == FR_OK) {             /* Update parameters if succeeded */
                                *nclst = nfree;                 /* Return the free clusters */
                                fs->free_clst = nfree;  /* Now free cluster count is valid */
                                fs->fsi_flag |= 1;              /* FAT32/exfAT : Allocation information is to be updated */
                        }
                }
        }

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Truncate File                                                    */
/*-----------------------------------------------------------------------*/

FRESULT f_truncate (
        FIL* fp         /* Pointer to the file object */
)
{
        FRESULT res;
        FATFS *fs;
        DWORD ncl;


        /* Check validity of the file object */
        res = validate(&fp->obj, &fs);
        if (res != FR_OK || (res = (FRESULT)fp->err) != FR_OK) LEAVE_FF(fs, res);
        if (!(fp->flag & FA_WRITE)) LEAVE_FF(fs, FR_DENIED);    /* Check access mode */

        if (fp->fptr < fp->obj.objsize) {       /* Process when fptr is not on the eof */
                if (fp->fptr == 0) {    /* When set file size to zero, remove entire cluster chain */
                        res = remove_chain(&fp->obj, fp->obj.sclust, 0);
                        fp->obj.sclust = 0;
                } else {                                /* When truncate a part of the file, remove remaining clusters */
                        ncl = get_fat(&fp->obj, fp->clust);
                        res = FR_OK;
                        if (ncl == 0xFFFFFFFF) res = FR_DISK_ERR;
                        if (ncl == 1) res = FR_INT_ERR;
                        if (res == FR_OK && ncl < fs->n_fatent) {
                                res = remove_chain(&fp->obj, ncl, fp->clust);
                        }
                }
                fp->obj.objsize = fp->fptr;     /* Set file size to current read/write point */
                fp->flag |= FA_MODIFIED;
#if !FF_FS_TINY
                if (res == FR_OK && (fp->flag & FA_DIRTY)) {
                        if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) {
                                res = FR_DISK_ERR;
                        } else {
                                fp->flag &= (BYTE)~FA_DIRTY;
                        }
                }
#endif
                if (res != FR_OK) ABORT(fs, res);
        }

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Delete a File/Directory                                          */
/*-----------------------------------------------------------------------*/

FRESULT f_unlink (
        const TCHAR* path               /* Pointer to the file or directory path */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR dj, sdj;
        DWORD dclst = 0;
#if FF_FS_EXFAT
        FFOBJID obj;
#endif
        DEF_NAMEBUFF

        /* Get logical drive and mount the volume if needed */
        res = mount_volume(&path, &fs, FA_WRITE);
        if (res == FR_OK) {
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&dj, path);   /* Follow the path to the object */
                if (res == FR_OK) {
                        if (dj.fn[NSFLAG] & (NS_DOT | NS_NONAME)) {
                                res = FR_INVALID_NAME;  /* It must be a real object */
                        } else if (dj.obj.attr & AM_RDO) {
                                res = FR_DENIED;                /* The object must not be read-only */
#if FF_FS_LOCK
                        } else {
                                res = chk_share(&dj, 2);        /* Check if the object is in use */
#endif
                        }
                }
                if (res == FR_OK) {             /* The object is accessible */
#if FF_FS_EXFAT
                        obj.fs = fs;
                        if (fs->fs_type == FS_EXFAT) {
                                init_alloc_info(&obj, 0);
                                dclst = obj.sclust;
                        } else
#endif
                        {
                                dclst = ld_clust(fs, dj.dir);
                        }
                        if (dj.obj.attr & AM_DIR) {             /* Is the object a sub-directory? */
#if FF_FS_RPATH
                                if (dclst == fs->cdir) {
                                        res = FR_DENIED;                /* Current directory cannot be removed */
                                } else
#endif
                                {
                                        sdj.obj.fs = fs;                /* Open the sub-directory */
                                        sdj.obj.sclust = dclst;
#if FF_FS_EXFAT
                                        if (fs->fs_type == FS_EXFAT) {
                                                sdj.obj.objsize = obj.objsize;
                                                sdj.obj.stat = obj.stat;
                                        }
#endif
                                        res = dir_sdi(&sdj, 0);
                                        if (res == FR_OK) {
                                                res = DIR_READ_FILE(&sdj);                      /* Check if the sub-directory is empty */
                                                if (res == FR_OK) res = FR_DENIED;      /* Not empty? */
                                                if (res == FR_NO_FILE) res = FR_OK;     /* Empty? */
                                        }
                                }
                        }
                }
                if (res == FR_OK) {             /* It is ready to remove the object */
                        res = dir_remove(&dj);                          /* Remove the directory entry */
                        if (res == FR_OK && dclst != 0) {       /* Remove the cluster chain if exist */
#if FF_FS_EXFAT
                                res = remove_chain(&obj, dclst, 0);
#else
                                res = remove_chain(&dj.obj, dclst, 0);
#endif
                        }
                        if (res == FR_OK) res = sync_fs(fs);
                }
                FREE_NAMEBUFF();
        }

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Create a Directory                                               */
/*-----------------------------------------------------------------------*/

FRESULT f_mkdir (
        const TCHAR* path               /* Pointer to the directory path */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR dj;
        FFOBJID sobj;
        DWORD dcl, pcl, tm;
        DEF_NAMEBUFF


        res = mount_volume(&path, &fs, FA_WRITE);       /* Get logical drive and mount the volume if needed */
        if (res == FR_OK) {
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&dj, path);                   /* Follow the file path */
                if (res == FR_OK) {                                             /* Invalid name or name collision */
                        res = (dj.fn[NSFLAG] & (NS_DOT | NS_NONAME)) ? FR_INVALID_NAME : FR_EXIST;
                }
                if (res == FR_NO_FILE) {                                /* It is clear to create a new directory */
                        sobj.fs = fs;                                           /* New object ID to create a new chain */
                        dcl = create_chain(&sobj, 0);           /* Allocate a cluster for the new directory */
                        res = FR_OK;
                        if (dcl == 0) res = FR_DENIED;          /* No space to allocate a new cluster? */
                        if (dcl == 1) res = FR_INT_ERR;         /* Any insanity? */
                        if (dcl == 0xFFFFFFFF) res = FR_DISK_ERR;       /* Disk error? */
                        tm = GET_FATTIME();
                        if (res == FR_OK) {
                                res = dir_clear(fs, dcl);               /* Clear the allocated cluster as new direcotry table */
                                if (res == FR_OK) {
                                        if (!FF_FS_EXFAT || fs->fs_type != FS_EXFAT) {  /* Create dot entries (FAT only) */
                                                memset(fs->win + DIR_Name, ' ', 11);    /* Create "." entry */
                                                fs->win[DIR_Name] = '.';
                                                fs->win[DIR_Attr] = AM_DIR;
                                                st_32(fs->win + DIR_ModTime, tm);
                                                st_clust(fs, fs->win, dcl);
                                                memcpy(fs->win + SZDIRE, fs->win, SZDIRE);      /* Create ".." entry */
                                                fs->win[SZDIRE + 1] = '.'; pcl = dj.obj.sclust;
                                                st_clust(fs, fs->win + SZDIRE, pcl);
                                                fs->wflag = 1;
                                        }
                                        res = dir_register(&dj);        /* Register the object to the parent directory */
                                }
                        }
                        if (res == FR_OK) {
#if FF_FS_EXFAT
                                if (fs->fs_type == FS_EXFAT) {  /* Initialize directory entry block */
                                        st_32(fs->dirbuf + XDIR_CrtTime, tm);   /* Created time */
                                        st_32(fs->dirbuf + XDIR_ModTime, tm);
                                        st_32(fs->dirbuf + XDIR_FstClus, dcl);  /* Table start cluster */
                                        st_32(fs->dirbuf + XDIR_FileSize, (DWORD)fs->csize * SS(fs));   /* Directory size needs to be valid */
                                        st_32(fs->dirbuf + XDIR_ValidFileSize, (DWORD)fs->csize * SS(fs));
                                        fs->dirbuf[XDIR_GenFlags] = 3;                  /* Initialize the object flag */
                                        fs->dirbuf[XDIR_Attr] = AM_DIR;                 /* Attribute */
                                        res = store_xdir(&dj);
                                } else
#endif
                                {
                                        st_32(dj.dir + DIR_CrtTime, tm);        /* Created time */
                                        st_32(dj.dir + DIR_ModTime, tm);
                                        st_clust(fs, dj.dir, dcl);                      /* Table start cluster */
                                        dj.dir[DIR_Attr] = AM_DIR;                      /* Attribute */
                                        fs->wflag = 1;
                                }
                                if (res == FR_OK) {
                                        res = sync_fs(fs);
                                }
                        } else {
                                remove_chain(&sobj, dcl, 0);            /* Could not register, remove the allocated cluster */
                        }
                }
                FREE_NAMEBUFF();
        }

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Rename a File/Directory                                          */
/*-----------------------------------------------------------------------*/

FRESULT f_rename (
        const TCHAR* path_old,  /* Pointer to the object name to be renamed */
        const TCHAR* path_new   /* Pointer to the new name */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR djo, djn;
        BYTE buf[FF_FS_EXFAT ? SZDIRE * 2 : SZDIRE], *dir;
        DEF_NAMEBUFF


        get_ldnumber(&path_new);        /* Snip the drive number of new name off */
        res = mount_volume(&path_old, &fs, FA_WRITE);   /* Get logical drive of the old object */
        if (res == FR_OK) {
                djo.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&djo, path_old);      /* Check old object */
                if (res == FR_OK) {
                        if (djo.fn[NSFLAG] & (NS_DOT | NS_NONAME)) {
                                res = FR_INVALID_NAME;          /* Object must not be a dot name or blank name */
#if FF_FS_LOCK
                        } else {
                                res = chk_share(&djo, 2);       /* Check if the object is in use */
#endif
                        }
                }
                if (res == FR_OK) {                                     /* It is ready to rename the object */
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {  /* At exFAT volume */
#if FF_FS_RPATH
                                UINT i;
                                DWORD dscl = ld_32(fs->dirbuf + XDIR_FstClus);

                                for (i = 1; i <= fs->xcwds.depth && dscl != fs->xcwds.tbl[i].d_scl; i++) ;      /* Check if the object is a sub-dir in the current dir path */
                                if (i <= fs->xcwds.depth) {
                                        res = FR_DENIED;        /* Reject to rename a sub-dir in the current dir path */
                                } else
#endif
                                {
                                        memcpy(buf, fs->dirbuf, SZDIRE * 2);    /* Save 85+C0 entry of old object */
                                        memcpy(&djn, &djo, sizeof djn);
                                        res = follow_path(&djn, path_new);              /* Check if new object name collides with an existing one */
                                }
                                if (res == FR_OK) {                                     /* Is new name already in use by another object? */
                                        res = (djn.obj.sclust == djo.obj.sclust && djn.dptr == djo.dptr) ? FR_NO_FILE : FR_EXIST;
                                }
                                if (res == FR_NO_FILE) {                        /* It is a valid path and no name collision */
                                        res = dir_register(&djn);               /* Register the new entry */
                                        if (res == FR_OK) {
                                                BYTE nf, nn;
                                                WORD nh;

                                                nf = fs->dirbuf[XDIR_NumSec]; nn = fs->dirbuf[XDIR_NumName];    /* Save name length and hash */
                                                nh = ld_16(fs->dirbuf + XDIR_NameHash);
                                                memcpy(fs->dirbuf, buf, SZDIRE * 2);    /* Restore 85+C0 entry */
                                                fs->dirbuf[XDIR_NumSec] = nf; fs->dirbuf[XDIR_NumName] = nn;    /* Restore name length and hash */
                                                st_16(fs->dirbuf + XDIR_NameHash, nh);
                                                if (!(fs->dirbuf[XDIR_Attr] & AM_DIR)) fs->dirbuf[XDIR_Attr] |= AM_ARC; /* Set archive attribute if it is a file */
/* Start of critical section where an interruption can cause a cross-link */
                                                res = store_xdir(&djn);
                                        }
                                }
                        } else
#endif
                        {       /* At FAT/FAT32 volume */
                                memcpy(buf, djo.dir, SZDIRE);                   /* Save directory entry of the object */
                                memcpy(&djn, &djo, sizeof djn);                 /* Duplicate the directory object */
                                res = follow_path(&djn, path_new);              /* Make sure if new object name is not in use */
                                if (res == FR_OK) {                                             /* Is new name already in use by another object? */
                                        res = (djn.obj.sclust == djo.obj.sclust && djn.dptr == djo.dptr) ? FR_NO_FILE : FR_EXIST;
                                }
                                if (res == FR_NO_FILE) {                                /* It is a valid path and no name collision */
                                        res = dir_register(&djn);                       /* Register the new entry */
                                        if (res == FR_OK) {
                                                dir = djn.dir;                                  /* Copy directory entry of the object except name */
                                                memcpy(dir + 13, buf + 13, SZDIRE - 13);
                                                dir[DIR_Attr] = buf[DIR_Attr];
                                                if (!(dir[DIR_Attr] & AM_DIR)) dir[DIR_Attr] |= AM_ARC; /* Set archive attribute if it is a file */
                                                fs->wflag = 1;
                                                if ((dir[DIR_Attr] & AM_DIR) && djo.obj.sclust != djn.obj.sclust) {     /* Update .. entry in the sub-directory being moved if needed */
                                                        LBA_t sect = clst2sect(fs, ld_clust(fs, dir));

                                                        if (sect == 0) {
                                                                res = FR_INT_ERR;
                                                        } else {
/* Start of critical section where an interruption can cause a cross-link */
                                                                res = move_window(fs, sect);
                                                                dir = fs->win + SZDIRE * 1;     /* Pointer to .. entry */
                                                                if (res == FR_OK && dir[1] == '.') {
                                                                        st_clust(fs, dir, djn.obj.sclust);
                                                                        fs->wflag = 1;
                                                                }
                                                        }
                                                }
                                        }
                                }
                        }
                        if (res == FR_OK) {             /* New entry has been created */
                                res = dir_remove(&djo); /* Remove old entry */
                                if (res == FR_OK) {
                                        res = sync_fs(fs);
                                }
                        }
/* End of the critical section */
                }
                FREE_NAMEBUFF();
        }

        LEAVE_FF(fs, res);
}

#endif /* !FF_FS_READONLY */
#endif /* FF_FS_MINIMIZE == 0 */
#endif /* FF_FS_MINIMIZE <= 1 */
#endif /* FF_FS_MINIMIZE <= 2 */



#if FF_USE_CHMOD && !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* API: Change Attribute                                                 */
/*-----------------------------------------------------------------------*/

FRESULT f_chmod (
        const TCHAR* path,      /* Pointer to the file path */
        BYTE attr,                      /* Attribute bits to set/clear */
        BYTE mask                       /* Attribute mask to change */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR dj;
        DEF_NAMEBUFF


        /* Get logical drive and mount the volume if needed */
        res = mount_volume(&path, &fs, FA_WRITE);

        if (res == FR_OK) {
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&dj, path);   /* Follow the file path */
                if (res == FR_OK && (dj.fn[NSFLAG] & (NS_DOT | NS_NONAME))) res = FR_INVALID_NAME;      /* Check object validity */
                if (res == FR_OK) {
                        mask &= AM_RDO|AM_HID|AM_SYS|AM_ARC;    /* Valid attribute mask */
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {
                                fs->dirbuf[XDIR_Attr] = (attr & mask) | (fs->dirbuf[XDIR_Attr] & (BYTE)~mask);  /* Apply attribute change */
                                res = store_xdir(&dj);
                        } else
#endif
                        {
                                dj.dir[DIR_Attr] = (attr & mask) | (dj.dir[DIR_Attr] & (BYTE)~mask);    /* Apply attribute change */
                                fs->wflag = 1;
                        }
                        if (res == FR_OK) {
                                res = sync_fs(fs);
                        }
                }
                FREE_NAMEBUFF();
        }

        LEAVE_FF(fs, res);
}




/*-----------------------------------------------------------------------*/
/* API: Change Timestamp                                                 */
/*-----------------------------------------------------------------------*/

FRESULT f_utime (
        const TCHAR* path,      /* Pointer to the file/directory name */
        const FILINFO* fno      /* Timestamp to be set */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR dj;
        DEF_NAMEBUFF


        /* Get logical drive and mount the volume if needed */
        res = mount_volume(&path, &fs, FA_WRITE);

        if (res == FR_OK) {
                dj.obj.fs = fs;
                INIT_NAMEBUFF(fs);
                res = follow_path(&dj, path);   /* Follow the file path */
                if (res == FR_OK && (dj.fn[NSFLAG] & (NS_DOT | NS_NONAME))) res = FR_INVALID_NAME;      /* Check object validity */
                if (res == FR_OK) {
#if FF_FS_EXFAT
                        if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                                if (fno->fdate) {       /* Change last modified time if needed */
                                        st_32(fs->dirbuf + XDIR_ModTime, (DWORD)fno->fdate << 16 | fno->ftime);
                                        fs->dirbuf[XDIR_ModTime10] = 0;
                                        fs->dirbuf[XDIR_ModTZ] = 0;
                                }
#if FF_FS_CRTIME
                                if (fno->crdate) {      /* Change created time if needed */
                                        st_32(fs->dirbuf + XDIR_CrtTime, (DWORD)fno->crdate << 16 | fno->crtime);
                                        fs->dirbuf[XDIR_CrtTime10] = 0;
                                        fs->dirbuf[XDIR_CrtTZ] = 0;
                                }
#endif
                                res = store_xdir(&dj);
                        } else
#endif
                        {       /* On the FAT volume */
                                if (fno->fdate) {       /* Change last modified time if needed */
                                        st_32(dj.dir + DIR_ModTime, (DWORD)fno->fdate << 16 | fno->ftime);
                                }
#if FF_FS_CRTIME
                                if (fno->crdate) {      /* Change created time if needed */
                                        st_32(dj.dir + DIR_CrtTime, (DWORD)fno->crdate << 16 | fno->crtime);
                                        dj.dir[DIR_CrtTime10] = 0;
                                }
#endif
                                fs->wflag = 1;
                        }
                        if (res == FR_OK) {
                                res = sync_fs(fs);
                        }
                }
                FREE_NAMEBUFF();
        }

        LEAVE_FF(fs, res);
}

#endif  /* FF_USE_CHMOD && !FF_FS_READONLY */



#if FF_USE_LABEL
/*-----------------------------------------------------------------------*/
/* API: Get Volume Label                                                 */
/*-----------------------------------------------------------------------*/

FRESULT f_getlabel (
        const TCHAR* path,      /* Logical drive number */
        TCHAR* label,           /* Buffer to store the volume label */
        DWORD* vsn                      /* Variable to store the volume serial number */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR dj;
        UINT si, di;
        WCHAR wc;


        res = mount_volume(&path, &fs, 0);      /* Get logical drive and mount the volume if needed */

        /* Get volume label */
        if (res == FR_OK && label) {
                dj.obj.fs = fs; dj.obj.sclust = 0;      /* Open root directory */
                res = dir_sdi(&dj, 0);
                if (res == FR_OK) {
                        res = DIR_READ_LABEL(&dj);              /* Find a volume label entry */
                        if (res == FR_OK) {
#if FF_FS_EXFAT
                                if (fs->fs_type == FS_EXFAT) {
                                        WCHAR hs;
                                        UINT nw;

                                        for (si = di = hs = 0; si < dj.dir[XDIR_NumLabel] && si < 11; si++) {	/* Extract volume label from 83 entry */
                                                wc = ld_16(dj.dir + XDIR_Label + si * 2);
                                                if (hs == 0 && IsSurrogate(wc)) {       /* Is the code a surrogate? */
                                                        hs = wc; continue;
                                                }
                                                nw = put_utf((DWORD)hs << 16 | wc, &label[di], 4);      /* Store it in API encoding */
                                                if (nw == 0) {          /* Encode error? */
                                                        di = 0; break;
                                                }
                                                di += nw;
                                                hs = 0;
                                        }
                                        if (hs != 0) di = 0;    /* Broken surrogate pair? */
                                        label[di] = 0;
                                } else
#endif
                                {
                                        si = di = 0;            /* Extract volume label from AM_VOL entry */
                                        while (si < 11) {
                                                wc = dj.dir[si++];
#if FF_USE_LFN && FF_LFN_UNICODE >= 1   /* Unicode output */
                                                if (dbc_1st((BYTE)wc) && si < 11) wc = wc << 8 | dj.dir[si++];  /* Is it a DBC? */
                                                wc = ff_oem2uni(wc, CODEPAGE);          /* Convert it into Unicode */
                                                if (wc == 0) {          /* Invalid char in current code page? */
                                                        di = 0; break;
                                                }
                                                di += put_utf(wc, &label[di], 4);       /* Store it in Unicode */
#else                                                                   /* ANSI/OEM output */
                                                label[di++] = (TCHAR)wc;
#endif
                                        }
                                        do {                            /* Truncate trailing spaces */
                                                label[di] = 0;
                                                if (di == 0) break;
                                        } while (label[--di] == ' ');
                                }
                        }
                }
                if (res == FR_NO_FILE) {        /* No label entry and return nul string */
                        label[0] = 0;
                        res = FR_OK;
                }
        }

        /* Get volume serial number */
        if (res == FR_OK && vsn) {
                res = move_window(fs, fs->volbase);     /* Load VBR */
                if (res == FR_OK) {
                        switch (fs->fs_type) {
                        case FS_EXFAT:
                                di = BPB_VolIDEx;
                                break;

                        case FS_FAT32:
                                di = BS_VolID32;
                                break;

                        default:        /* FAT12/16 */
                                di = fs->win[BS_BootSig] == 0x29 ? BS_VolID : 0;
                        }
                        *vsn = di ? ld_32(fs->win + di) : 0;    /* Get VSN in the VBR */
                }
        }

        LEAVE_FF(fs, res);
}



#if !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* API: Set Volume Label                                                 */
/*-----------------------------------------------------------------------*/

FRESULT f_setlabel (
        const TCHAR* label      /* Volume label to set with heading logical drive number */
)
{
        FRESULT res;
        FATFS *fs;
        FF_DIR dj;
        BYTE dirvn[22];
        UINT di;
        WCHAR wc;
        static const char badchr[18] = "+.,;=[]" "/*:<>|\\\"\?\x7F";    /* [0..16] for FAT, [7..16] for exFAT */
#if FF_USE_LFN
        DWORD dc;
#endif

        /* Get logical drive and mount the volume if needed */
        res = mount_volume(&label, &fs, FA_WRITE);
        if (res != FR_OK) LEAVE_FF(fs, res);
#if FF_STR_VOLUME_ID == 2
        for ( ; *label == '/'; label++) ;       /* Snip the separators off */
#endif

#if FF_FS_EXFAT
        if (fs->fs_type == FS_EXFAT) {  /* On the exFAT volume */
                memset(dirvn, 0, 22);
                di = 0;
                while ((UINT)*label >= ' ') {   /* Create volume label */
                        dc = tchar2uni(&label); /* Get a Unicode character */
                        if (dc >= 0x10000) {
                                if (dc == 0xFFFFFFFF || di >= 10) {     /* Wrong surrogate or buffer overflow */
                                        dc = 0;
                                } else {
                                        st_16(dirvn + di * 2, (WCHAR)(dc >> 16)); di++;
                                }
                        }
                        if (dc == 0 || strchr(&badchr[7], (int)dc) || di >= 11) {       /* Check validity of the volume label */
                                LEAVE_FF(fs, FR_INVALID_NAME);
                        }
                        st_16(dirvn + di * 2, (WCHAR)dc); di++;
                }
        } else
#endif
        {       /* On the FAT/FAT32 volume */
                memset(dirvn, ' ', 11);
                di = 0;
                while ((UINT)*label >= ' ') {   /* Create volume label */
#if FF_USE_LFN
                        dc = tchar2uni(&label);
                        wc = (dc < 0x10000) ? ff_uni2oem(ff_wtoupper(dc), CODEPAGE) : 0;
#else                                                                   /* ANSI/OEM input */
                        wc = (BYTE)*label++;
                        if (dbc_1st((BYTE)wc)) wc = dbc_2nd((BYTE)*label) ? wc << 8 | (BYTE)*label++ : 0;
                        if (IsLower(wc)) wc -= 0x20;            /* To upper ASCII characters */
#if FF_CODE_PAGE == 0
                        if (ExCvt && wc >= 0x80) wc = ExCvt[wc - 0x80]; /* To upper extended characters (SBCS cfg) */
#elif FF_CODE_PAGE < 900
                        if (wc >= 0x80) wc = ExCvt[wc - 0x80];  /* To upper extended characters (SBCS cfg) */
#endif
#endif
                        if (wc == 0 || strchr(&badchr[0], (int)wc) || di >= (UINT)((wc >= 0x100) ? 10 : 11)) {  /* Reject invalid characters for volume label */
                                LEAVE_FF(fs, FR_INVALID_NAME);
                        }
                        if (wc >= 0x100) dirvn[di++] = (BYTE)(wc >> 8);
                        dirvn[di++] = (BYTE)wc;
                }
                if (dirvn[0] == DDEM) LEAVE_FF(fs, FR_INVALID_NAME);    /* Reject illegal name (heading DDEM) */
                while (di && dirvn[di - 1] == ' ') di--;                                /* Snip trailing spaces */
        }

        /* Set volume label */
        dj.obj.fs = fs; dj.obj.sclust = 0;      /* Open root directory */
        res = dir_sdi(&dj, 0);
        if (res == FR_OK) {
                res = DIR_READ_LABEL(&dj);      /* Get volume label entry */
                if (res == FR_OK) {
                        if (FF_FS_EXFAT && fs->fs_type == FS_EXFAT) {
                                dj.dir[XDIR_NumLabel] = (BYTE)di;       /* Change the volume label */
                                memcpy(dj.dir + XDIR_Label, dirvn, 22);
                        } else {
                                if (di != 0) {
                                        memcpy(dj.dir, dirvn, 11);      /* Change the volume label */
                                } else {
                                        dj.dir[DIR_Name] = DDEM;        /* Remove the volume label */
                                }
                        }
                        fs->wflag = 1;
                        res = sync_fs(fs);
                } else {                        /* No volume label entry or an error */
                        if (res == FR_NO_FILE) {
                                res = FR_OK;
                                if (di != 0) {  /* Create a volume label entry */
                                        res = dir_alloc(&dj, 1);        /* Allocate an entry */
                                        if (res == FR_OK) {
                                                memset(dj.dir, 0, SZDIRE);      /* Clean the entry */
                                                if (FF_FS_EXFAT && fs->fs_type == FS_EXFAT) {
                                                        dj.dir[XDIR_Type] = ET_VLABEL;  /* Create volume label entry */
                                                        dj.dir[XDIR_NumLabel] = (BYTE)di;
                                                        memcpy(dj.dir + XDIR_Label, dirvn, 22);
                                                } else {
                                                        dj.dir[DIR_Attr] = AM_VOL;              /* Create volume label entry */
                                                        memcpy(dj.dir, dirvn, 11);
                                                }
                                                fs->wflag = 1;
                                                res = sync_fs(fs);
                                        }
                                }
                        }
                }
        }

        LEAVE_FF(fs, res);
}

#endif /* !FF_FS_READONLY */
#endif /* FF_USE_LABEL */



#if FF_USE_EXPAND && !FF_FS_READONLY
/*-----------------------------------------------------------------------*/
/* API: Allocate a Contiguous Blocks to the File                         */
/*-----------------------------------------------------------------------*/

FRESULT f_expand (
        FIL* fp,                /* Pointer to the file object */
        FSIZE_t fsz,    /* File size to be expanded to */
        BYTE opt                /* Operation mode 0:Find and prepare or 1:Find and allocate */
)
{
        FRESULT res;
        FATFS *fs;
        DWORD n, clst, stcl, scl, ncl, tcl, lclst;


        res = validate(&fp->obj, &fs);          /* Check validity of the file object */
        if (res != FR_OK || (res = (FRESULT)fp->err) != FR_OK) LEAVE_FF(fs, res);
        if (fsz == 0 || fp->obj.objsize != 0 || !(fp->flag & FA_WRITE)) LEAVE_FF(fs, FR_DENIED);
#if FF_FS_EXFAT
        if (fs->fs_type != FS_EXFAT && fsz >= 0x100000000) LEAVE_FF(fs, FR_DENIED);     /* Check if in size limit */
#endif
        n = (DWORD)fs->csize * SS(fs);  /* Cluster size */
        tcl = (DWORD)(fsz / n) + ((fsz & (n - 1)) ? 1 : 0);     /* Number of clusters required */
        stcl = fs->last_clst; lclst = 0;
        if (stcl < 2 || stcl >= fs->n_fatent) stcl = 2;

#if FF_FS_EXFAT
        if (fs->fs_type == FS_EXFAT) {
                scl = find_bitmap(fs, stcl, tcl);                       /* Find a contiguous cluster block */
                if (scl == 0) res = FR_DENIED;                          /* No contiguous cluster block was found */
                if (scl == 0xFFFFFFFF) res = FR_DISK_ERR;
                if (res == FR_OK) {     /* A contiguous free area is found */
                        if (opt) {              /* Allocate it now */
                                res = change_bitmap(fs, scl, tcl, 1);   /* Mark the cluster block 'in use' */
                                lclst = scl + tcl - 1;
                        } else {                /* Set it as suggested point for next allocation */
                                lclst = scl - 1;
                        }
                }
        } else
#endif
        {
                scl = clst = stcl; ncl = 0;
                for (;;) {      /* Find a contiguous cluster block */
                        n = get_fat(&fp->obj, clst);
                        if (++clst >= fs->n_fatent) clst = 2;
                        if (n == 1) {
                                res = FR_INT_ERR; break;
                        }
                        if (n == 0xFFFFFFFF) {
                                res = FR_DISK_ERR; break;
                        }
                        if (n == 0) {   /* Is it a free cluster? */
                                if (++ncl == tcl) break;        /* Break if a contiguous cluster block is found */
                        } else {
                                scl = clst; ncl = 0;            /* Not a free cluster */
                        }
                        if (clst == stcl) {             /* No contiguous cluster? */
                                res = FR_DENIED; break;
                        }
                }
                if (res == FR_OK) {     /* A contiguous free area is found */
                        if (opt) {              /* Allocate it now */
                                for (clst = scl, n = tcl; n; clst++, n--) {     /* Create a cluster chain on the FAT */
                                        res = put_fat(fs, clst, (n == 1) ? 0xFFFFFFFF : clst + 1);
                                        if (res != FR_OK) break;
                                        lclst = clst;
                                }
                        } else {                /* Set it as suggested point for next allocation */
                                lclst = scl - 1;
                        }
                }
        }

        if (res == FR_OK) {
                fs->last_clst = lclst;          /* Set suggested start cluster to start next */
                if (opt) {      /* Is it allocated now? */
                        fp->obj.sclust = scl;           /* Update object allocation information */
                        fp->obj.objsize = fsz;
                        if (FF_FS_EXFAT) fp->obj.stat = 2;      /* Set status 'contiguous chain' */
                        fp->flag |= FA_MODIFIED;
                        if (fs->free_clst <= fs->n_fatent - 2) {        /* Update FSINFO */
                                fs->free_clst -= tcl;
                                fs->fsi_flag |= 1;
                        }
                }
        }

        LEAVE_FF(fs, res);
}

#endif /* FF_USE_EXPAND && !FF_FS_READONLY */



#if FF_USE_FORWARD
/*-----------------------------------------------------------------------*/
/* API: Forward Data to the Stream Directly                              */
/*-----------------------------------------------------------------------*/

FRESULT f_forward (
        FIL* fp,                                                /* Pointer to the file object */
        UINT (*func)(const BYTE*,UINT), /* Pointer to the streaming function */
        UINT btf,                                               /* Number of bytes to forward */
        UINT* bf                                                /* Pointer to number of bytes forwarded */
)
{
        FRESULT res;
        FATFS *fs;
        DWORD clst;
        LBA_t sect;
        FSIZE_t remain;
        UINT rcnt, csect;
        BYTE *dbuf;


        *bf = 0;        /* Clear transfer byte counter */
        res = validate(&fp->obj, &fs);          /* Check validity of the file object */
        if (res != FR_OK || (res = (FRESULT)fp->err) != FR_OK) LEAVE_FF(fs, res);
        if (!(fp->flag & FA_READ)) LEAVE_FF(fs, FR_DENIED);     /* Check access mode */

        remain = fp->obj.objsize - fp->fptr;
        if (btf > remain) btf = (UINT)remain;                   /* Truncate btf by remaining bytes */

        for ( ; btf > 0 && (*func)(0, 0); fp->fptr += rcnt, *bf += rcnt, btf -= rcnt) { /* Repeat until all data transferred or stream goes busy */
                csect = (UINT)(fp->fptr / SS(fs) & (fs->csize - 1));    /* Sector offset in the cluster */
                if (fp->fptr % SS(fs) == 0) {                           /* On the sector boundary? */
                        if (csect == 0) {                                               /* On the cluster boundary? */
                                clst = (fp->fptr == 0) ?                        /* On the top of the file? */
                                        fp->obj.sclust : get_fat(&fp->obj, fp->clust);
                                if (clst <= 1) ABORT(fs, FR_INT_ERR);
                                if (clst == 0xFFFFFFFF) ABORT(fs, FR_DISK_ERR);
                                fp->clust = clst;                                       /* Update current cluster */
                        }
                }
                sect = clst2sect(fs, fp->clust);                        /* Get current data sector */
                if (sect == 0) ABORT(fs, FR_INT_ERR);
                sect += csect;
#if FF_FS_TINY
                if (move_window(fs, sect) != FR_OK) ABORT(fs, FR_DISK_ERR);     /* Move sector window to the file data */
                dbuf = fs->win;
#else
                if (fp->sect != sect) {         /* Fill sector cache with file data */
#if !FF_FS_READONLY
                        if (fp->flag & FA_DIRTY) {              /* Write-back dirty sector cache */
                                if (disk_write(fs->pdrv, fp->buf, fp->sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);
                                fp->flag &= (BYTE)~FA_DIRTY;
                        }
#endif
                        if (disk_read(fs->pdrv, fp->buf, sect, 1) != RES_OK) ABORT(fs, FR_DISK_ERR);
                }
                dbuf = fp->buf;
#endif
                fp->sect = sect;
                rcnt = SS(fs) - (UINT)fp->fptr % SS(fs);        /* Number of bytes remains in the sector */
                if (rcnt > btf) rcnt = btf;                                     /* Clip it by btr if needed */
                rcnt = (*func)(dbuf + ((UINT)fp->fptr % SS(fs)), rcnt); /* Forward the file data */
                if (rcnt == 0) ABORT(fs, FR_INT_ERR);
        }

        LEAVE_FF(fs, FR_OK);
}
#endif /* FF_USE_FORWARD */



#if !FF_FS_READONLY && FF_USE_MKFS
/*-----------------------------------------------------------------------*/
/* API: Create FAT/exFAT volume (with a sub-function)                    */
/*-----------------------------------------------------------------------*/

#define N_SEC_TRACK 63                  /* Sectors per track for determination of drive CHS */
#define GPT_ALIGN       0x100000        /* Alignment of partitions in GPT [byte] (>=128KB) */
#define GPT_ITEMS       128                     /* Number of GPT table items (>=128, sector aligned) */


/* Create partitions on the physical drive in format of MBR or GPT */

static FRESULT create_partition (
        BYTE drv,                       /* Physical drive number */
        const LBA_t plst[],     /* Partition list */
        BYTE sys,                       /* System ID for each partition (for only MBR) */
        BYTE *buf                       /* Working buffer for a sector */
)
{
        UINT i, cy;
        LBA_t sz_drv;
        DWORD sz_drv32, nxt_alloc32, sz_part32;
        BYTE *pte;
        BYTE hd, n_hd, sc, n_sc;

        /* Get physical drive size */
        if (disk_ioctl(drv, GET_SECTOR_COUNT, &sz_drv) != RES_OK) return FR_DISK_ERR;

#if FF_LBA64
        if (sz_drv >= FF_MIN_GPT) {     /* Create partitions in GPT format */
                WORD ss;
                UINT sz_ptbl, pi, si, ofs;
                DWORD bcc, rnd, align;
                QWORD nxt_alloc, sz_part, sz_pool, top_bpt;
                static const BYTE gpt_mbr[16] = {0x00, 0x00, 0x02, 0x00, 0xEE, 0xFE, 0xFF, 0x00, 0x01, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF};

#if FF_MAX_SS != FF_MIN_SS
                if (disk_ioctl(drv, GET_SECTOR_SIZE, &ss) != RES_OK) return FR_DISK_ERR;        /* Get sector size */
                if (ss > FF_MAX_SS || ss < FF_MIN_SS || (ss & (ss - 1))) return FR_DISK_ERR;
#else
                ss = FF_MAX_SS;
#endif
                rnd = (DWORD)sz_drv + GET_FATTIME();    /* Random seed */
                align = GPT_ALIGN / ss;                         /* Partition alignment for GPT [sector] */
                sz_ptbl = GPT_ITEMS * SZ_GPTE / ss;     /* Size of partition table [sector] */
                top_bpt = sz_drv - sz_ptbl - 1;         /* Backup partition table start LBA */
                nxt_alloc = 2 + sz_ptbl;                        /* First allocatable LBA */
                sz_pool = top_bpt - nxt_alloc;          /* Size of allocatable area [sector] */
                bcc = 0xFFFFFFFF; sz_part = 1;
                pi = si = 0;    /* partition table index, map index */
                do {
                        if (pi * SZ_GPTE % ss == 0) memset(buf, 0, ss); /* Clean the buffer if needed */
                        if (sz_part != 0) {                             /* Is the size table not termintated? */
                                nxt_alloc = (nxt_alloc + align - 1) & ((QWORD)0 - align);       /* Align partition start LBA */
                                sz_part = plst[si++];           /* Get a partition size */
                                if (sz_part <= 100) {           /* Is the size in percentage? */
                                        sz_part = sz_pool * sz_part / 100;      /* Sectors in percentage */
                                        sz_part = (sz_part + align - 1) & ((QWORD)0 - align);   /* Align partition end LBA (only if in percentage) */
                                }
                                if (nxt_alloc + sz_part > top_bpt) {    /* Clip the size at end of the pool */
                                        sz_part = (nxt_alloc < top_bpt) ? top_bpt - nxt_alloc : 0;
                                }
                        }
                        if (sz_part != 0) {                             /* Add a partition? */
                                ofs = pi * SZ_GPTE % ss;
                                memcpy(buf + ofs + GPTE_PtGuid, GUID_MS_Basic, 16);     /* Set partition GUID (Microsoft Basic Data) */
                                rnd = make_rand(rnd, buf + ofs + GPTE_UpGuid, 16);      /* Set unique partition GUID */
                                st_64(buf + ofs + GPTE_FstLba, nxt_alloc);                      /* Set partition start LBA */
                                st_64(buf + ofs + GPTE_LstLba, nxt_alloc + sz_part - 1);        /* Set partition end LBA */
                                nxt_alloc += sz_part;                                                           /* Next allocatable LBA */
                        }
                        if ((pi + 1) * SZ_GPTE % ss == 0) {             /* Write the sector buffer if it is filled up */
                                for (i = 0; i < ss; bcc = crc32(bcc, buf[i++])) ;       /* Calculate table check sum */
                                if (disk_write(drv, buf, 2 + pi * SZ_GPTE / ss, 1) != RES_OK) return FR_DISK_ERR;               /* Write to primary table */
                                if (disk_write(drv, buf, top_bpt + pi * SZ_GPTE / ss, 1) != RES_OK) return FR_DISK_ERR; /* Write to secondary table */
                        }
                } while (++pi < GPT_ITEMS);

                /* Create primary GPT header */
                memset(buf, 0, ss);
                memcpy(buf + GPTH_Sign, "EFI PART" "\0\0\1\0" "\x5C\0\0", 16);  /* Signature, version (1.0) and size (92) */
                st_32(buf + GPTH_PtBcc, ~bcc);                  /* Table check sum */
                st_64(buf + GPTH_CurLba, 1);                    /* LBA of this header */
                st_64(buf + GPTH_BakLba, sz_drv - 1);   /* LBA of secondary header */
                st_64(buf + GPTH_FstLba, 2 + sz_ptbl);  /* LBA of first allocatable sector */
                st_64(buf + GPTH_LstLba, top_bpt - 1);  /* LBA of last allocatable sector */
                st_32(buf + GPTH_PteSize, SZ_GPTE);             /* Size of a table entry */
                st_32(buf + GPTH_PtNum, GPT_ITEMS);             /* Number of table entries */
                st_32(buf + GPTH_PtOfs, 2);                             /* LBA of this table */
                rnd = make_rand(rnd, buf + GPTH_DskGuid, 16);   /* Disk GUID */
                for (i = 0, bcc= 0xFFFFFFFF; i < 92; bcc = crc32(bcc, buf[i++])) ;      /* Calculate header check sum */
                st_32(buf + GPTH_Bcc, ~bcc);                    /* Header check sum */
                if (disk_write(drv, buf, 1, 1) != RES_OK) return FR_DISK_ERR;

                /* Create secondary GPT header */
                st_64(buf + GPTH_CurLba, sz_drv - 1);   /* LBA of this header */
                st_64(buf + GPTH_BakLba, 1);                    /* LBA of primary header */
                st_64(buf + GPTH_PtOfs, top_bpt);               /* LBA of this table */
                st_32(buf + GPTH_Bcc, 0);
                for (i = 0, bcc= 0xFFFFFFFF; i < 92; bcc = crc32(bcc, buf[i++])) ;      /* Calculate header check sum */
                st_32(buf + GPTH_Bcc, ~bcc);                    /* Header check sum */
                if (disk_write(drv, buf, sz_drv - 1, 1) != RES_OK) return FR_DISK_ERR;

                /* Create protective MBR */
                memset(buf, 0, ss);
                memcpy(buf + MBR_Table, gpt_mbr, 16);   /* Create a GPT partition */
                st_16(buf + BS_55AA, 0xAA55);
                if (disk_write(drv, buf, 0, 1) != RES_OK) return FR_DISK_ERR;

        } else
#endif
        {       /* Create partitions in MBR format */
                sz_drv32 = (DWORD)sz_drv;
                n_sc = N_SEC_TRACK;                             /* Determine drive CHS without any consideration of the drive geometry */
                for (n_hd = 8; n_hd != 0 && sz_drv32 / n_hd / n_sc > 1024; n_hd *= 2) ;
                if (n_hd == 0) n_hd = 255;              /* Number of heads needs to be <256 */

                memset(buf, 0, FF_MAX_SS);              /* Clear MBR */
                pte = buf + MBR_Table;  /* Partition table in the MBR */
                for (i = 0, nxt_alloc32 = n_sc; i < 4 && nxt_alloc32 != 0 && nxt_alloc32 < sz_drv32; i++, nxt_alloc32 += sz_part32) {
                        sz_part32 = (DWORD)plst[i];     /* Get partition size */
                        if (sz_part32 <= 100) sz_part32 = (sz_part32 == 100) ? sz_drv32 : sz_drv32 / 100 * sz_part32;   /* Size in percentage? */
                        if (nxt_alloc32 + sz_part32 > sz_drv32 || nxt_alloc32 + sz_part32 < nxt_alloc32) sz_part32 = sz_drv32 - nxt_alloc32;    /* Clip at drive size */
                        if (sz_part32 == 0) break;      /* End of table or no sector to allocate? */

                        st_32(pte + PTE_StLba, nxt_alloc32);    /* Partition start LBA sector */
                        st_32(pte + PTE_SizLba, sz_part32);             /* Size of partition [sector] */
                        pte[PTE_System] = sys;                                  /* System type */

                        cy = (UINT)(nxt_alloc32 / n_sc / n_hd); /* Partitio start CHS cylinder */
                        hd = (BYTE)(nxt_alloc32 / n_sc % n_hd); /* Partition start CHS head */
                        sc = (BYTE)(nxt_alloc32 % n_sc + 1);    /* Partition start CHS sector */
                        pte[PTE_StHead] = hd;
                        pte[PTE_StSec] = (BYTE)((cy >> 2 & 0xC0) | sc);
                        pte[PTE_StCyl] = (BYTE)cy;

                        cy = (UINT)((nxt_alloc32 + sz_part32 - 1) / n_sc / n_hd);       /* Partition end CHS cylinder */
                        hd = (BYTE)((nxt_alloc32 + sz_part32 - 1) / n_sc % n_hd);       /* Partition end CHS head */
                        sc = (BYTE)((nxt_alloc32 + sz_part32 - 1) % n_sc + 1);          /* Partition end CHS sector */
                        pte[PTE_EdHead] = hd;
                        pte[PTE_EdSec] = (BYTE)((cy >> 2 & 0xC0) | sc);
                        pte[PTE_EdCyl] = (BYTE)cy;

                        pte += SZ_PTE;          /* Next entry */
                }

                st_16(buf + BS_55AA, 0xAA55);           /* MBR signature */
                if (disk_write(drv, buf, 0, 1) != RES_OK) return FR_DISK_ERR;   /* Write it to the MBR */
        }

        return FR_OK;
}



FRESULT f_mkfs (
        const TCHAR* path,              /* Logical drive number */
        const MKFS_PARM* opt,   /* Format options */
        void* work,                             /* Pointer to working buffer (null: use len bytes of heap memory) */
        UINT len                                /* Size of working buffer [byte] */
)
{
        static const WORD cst[] = {1, 4, 16, 64, 256, 512, 0};  /* Cluster size boundary for FAT volume (4K sector unit) */
        static const WORD cst32[] = {1, 2, 4, 8, 16, 32, 0};    /* Cluster size boundary for FAT32 volume (128K sector unit) */
        static const MKFS_PARM defopt = {FM_ANY, 0, 0, 0, 0};   /* Default parameter */
        BYTE fsopt, fsty, sys, pdrv, ipart;
        BYTE *buf;
        BYTE *pte;
        WORD ss;        /* Sector size */
        DWORD sz_buf, sz_blk, n_clst, pau, nsect, n, vsn;
        LBA_t sz_vol, b_vol, b_fat, b_data;             /* Volume size, base LBA of volume, base LBA of FAT and base LBA of data */
        LBA_t sect, lba[2];
        DWORD sz_rsv, sz_fat, sz_dir, sz_au;    /* Size of reserved area, FAT area, directry area, data area and cluster */
        UINT n_fat, n_root, i;                                  /* Number of FATs, number of roor directory entries and some index */
        int vol;
        DSTATUS ds;
        FRESULT res;


        /* Check mounted drive and clear work area */
        vol = get_ldnumber(&path);                                      /* Get logical drive number to be formatted */
        if (vol < 0) return FR_INVALID_DRIVE;
        if (FatFs[vol]) FatFs[vol]->fs_type = 0;        /* Clear the fs object if mounted */
        pdrv = LD2PD(vol);              /* Hosting physical drive */
        ipart = LD2PT(vol);             /* Hosting partition (0:create as new, 1..:existing partition) */

        /* Initialize the hosting physical drive */
        ds = disk_initialize(pdrv);
        if (ds & STA_NOINIT) return FR_NOT_READY;
        if (ds & STA_PROTECT) return FR_WRITE_PROTECTED;

        /* Get physical drive parameters (sz_drv, sz_blk and ss) */
        if (!opt) opt = &defopt;        /* Use default parameter if it is not given */
        sz_blk = opt->align;
        if (sz_blk == 0) disk_ioctl(pdrv, GET_BLOCK_SIZE, &sz_blk);                                     /* Block size from the parameter or lower layer */
        if (sz_blk == 0 || sz_blk > 0x8000 || (sz_blk & (sz_blk - 1))) sz_blk = 1;      /* Use default if the block size is invalid */
#if FF_MAX_SS != FF_MIN_SS
        if (disk_ioctl(pdrv, GET_SECTOR_SIZE, &ss) != RES_OK) return FR_DISK_ERR;
        if (ss > FF_MAX_SS || ss < FF_MIN_SS || (ss & (ss - 1))) return FR_DISK_ERR;
#else
        ss = FF_MAX_SS;
#endif

        /* Options for FAT sub-type and FAT parameters */
        fsopt = opt->fmt & (FM_ANY | FM_SFD);
        n_fat = (opt->n_fat >= 1 && opt->n_fat <= 2) ? opt->n_fat : 1;
        n_root = (opt->n_root >= 1 && opt->n_root <= 32768 && (opt->n_root % (ss / SZDIRE)) == 0) ? opt->n_root : 512;
        sz_au = (opt->au_size <= 0x1000000 && (opt->au_size & (opt->au_size - 1)) == 0) ? opt->au_size : 0;
        sz_au /= ss;    /* Byte --> Sector */

        /* Get working buffer */
        sz_buf = len / ss;              /* Size of working buffer [sector] */
        if (sz_buf == 0) return FR_NOT_ENOUGH_CORE;
        buf = (BYTE*)work;              /* Working buffer */
#if FF_USE_LFN == 3
        if (!buf) buf = ff_memalloc(sz_buf * ss);       /* Use heap memory for working buffer */
#endif
        if (!buf) return FR_NOT_ENOUGH_CORE;

        /* Determine where the volume to be located (b_vol, sz_vol) */
        b_vol = sz_vol = 0;
        if (FF_MULTI_PARTITION && ipart != 0) { /* Is the volume associated with any specific partition? */
                /* Get partition location from the existing partition table */
                if (disk_read(pdrv, buf, 0, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);      /* Load MBR */
                if (ld_16(buf + BS_55AA) != 0xAA55) LEAVE_MKFS(FR_MKFS_ABORTED);        /* Check if MBR is valid */
#if FF_LBA64
                if (buf[MBR_Table + PTE_System] == 0xEE) {      /* GPT protective MBR? */
                        DWORD n_ent, ofs;
                        QWORD pt_lba;

                        /* Get the partition location from GPT */
                        if (disk_read(pdrv, buf, 1, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);      /* Load GPT header sector (next to MBR) */
                        if (!test_gpt_header(buf)) LEAVE_MKFS(FR_MKFS_ABORTED); /* Check if GPT header is valid */
                        n_ent = ld_32(buf + GPTH_PtNum);        /* Number of entries */
                        pt_lba = ld_64(buf + GPTH_PtOfs);       /* Table start sector */
                        ofs = i = 0;
                        while (n_ent) {         /* Find MS Basic partition with order of ipart */
                                if (ofs == 0 && disk_read(pdrv, buf, pt_lba++, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);   /* Get PT sector */
                                if (!memcmp(buf + ofs + GPTE_PtGuid, GUID_MS_Basic, 16) && ++i == ipart) {      /* MS basic data partition? */
                                        b_vol = ld_64(buf + ofs + GPTE_FstLba);
                                        sz_vol = ld_64(buf + ofs + GPTE_LstLba) - b_vol + 1;
                                        break;
                                }
                                n_ent--; ofs = (ofs + SZ_GPTE) % ss;    /* Next entry */
                        }
                        if (n_ent == 0) LEAVE_MKFS(FR_MKFS_ABORTED);    /* Partition not found */
                        fsopt |= 0x80;  /* Partitioning is in GPT */
                } else
#endif
                {       /* Get the partition location from MBR partition table */
                        pte = buf + (MBR_Table + (ipart - 1) * SZ_PTE);
                        if (ipart > 4 || pte[PTE_System] == 0) LEAVE_MKFS(FR_MKFS_ABORTED);     /* No partition? */
                        b_vol = ld_32(pte + PTE_StLba);         /* Get volume start sector */
                        sz_vol = ld_32(pte + PTE_SizLba);       /* Get volume size */
                }
        } else {        /* The volume is associated with a physical drive */
                if (disk_ioctl(pdrv, GET_SECTOR_COUNT, &sz_vol) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                if (!(fsopt & FM_SFD)) {        /* To be partitioned? */
                        /* Create a single-partition on the drive in this function */
#if FF_LBA64
                        if (sz_vol >= FF_MIN_GPT) {     /* Which partition type to create, MBR or GPT? */
                                fsopt |= 0x80;          /* Partitioning is in GPT */
                                b_vol = GPT_ALIGN / ss; sz_vol -= b_vol + GPT_ITEMS * SZ_GPTE / ss + 1; /* Estimated partition offset and size */
                        } else
#endif
                        {       /* Partitioning is in MBR */
                                if (sz_vol > N_SEC_TRACK) {
                                        b_vol = N_SEC_TRACK; sz_vol -= b_vol;   /* Estimated partition offset and size */
                                }
                        }
                }
        }
        if (sz_vol < MIN_VOLUME) LEAVE_MKFS(FR_MKFS_ABORTED);	/* Check if volume size is not too small */

        /* Now start to create an FAT volume at b_vol and sz_vol */

        do {    /* Pre-determine the FAT type */
                if (FF_FS_EXFAT && (fsopt & FM_EXFAT)) {        /* exFAT possible? */
                        if ((fsopt & FM_ANY) == FM_EXFAT || sz_vol >= 0x4000000 || sz_au > 128) {       /* exFAT only, vol >= 64M sectors or sz_au > 128 sectors? */
                                fsty = FS_EXFAT; break;
                        }
                }
#if FF_LBA64
                if (sz_vol >= 0x100000000) LEAVE_MKFS(FR_MKFS_ABORTED); /* Too large volume for FAT/FAT32 */
#endif
                if (sz_au > 128) sz_au = 128;   /* Invalid AU for FAT/FAT32? */
                if (fsopt & FM_FAT32) { /* FAT32 possible? */
                        if (!(fsopt & FM_FAT)) {        /* no-FAT? */
                                fsty = FS_FAT32; break;
                        }
                }
                if (!(fsopt & FM_FAT)) LEAVE_MKFS(FR_INVALID_PARAMETER);        /* no-FAT? */
                fsty = FS_FAT16;
        } while (0);

        vsn = (DWORD)sz_vol + GET_FATTIME();    /* VSN generated from current time and partition size */

#if FF_FS_EXFAT
        if (fsty == FS_EXFAT) { /* Create an exFAT volume */
                DWORD szb_bit, szb_case, sum, nbit, clu, clen[3];
                WCHAR ch, si;
                UINT j, st;

                if (sz_vol < 0x1000) LEAVE_MKFS(FR_MKFS_ABORTED);       /* Too small volume for exFAT? */
#if FF_USE_TRIM
                lba[0] = b_vol; lba[1] = b_vol + sz_vol - 1;    /* Inform storage device that the volume area may be erased */
                disk_ioctl(pdrv, CTRL_TRIM, lba);
#endif
                /* Determine FAT location, data location and number of clusters */
                if (sz_au == 0) {       /* AU auto-selection */
                        sz_au = 8;
                        if (sz_vol >= 0x80000) sz_au = 64;              /* >= 512Ks */
                        if (sz_vol >= 0x4000000) sz_au = 256;   /* >= 64Ms */
                }
                b_fat = b_vol + 32;                                                                             /* FAT start at offset 32 */
                sz_fat = (DWORD)((sz_vol / sz_au + 2) * 4 + ss - 1) / ss;       /* Number of FAT sectors */
                b_data = (b_fat + sz_fat + sz_blk - 1) & ~((LBA_t)sz_blk - 1);  /* Align data area to the erase block boundary */
                if (b_data - b_vol >= sz_vol / 2) LEAVE_MKFS(FR_MKFS_ABORTED);  /* Too small volume? */
                n_clst = (DWORD)((sz_vol - (b_data - b_vol)) / sz_au);  /* Number of clusters */
                if (n_clst <16) LEAVE_MKFS(FR_MKFS_ABORTED);                    /* Too few clusters? */
                if (n_clst > MAX_EXFAT) LEAVE_MKFS(FR_MKFS_ABORTED);    /* Too many clusters? */

                szb_bit = (n_clst + 7) / 8;                                                             /* Size of allocation bitmap */
                clen[0] = (szb_bit + sz_au * ss - 1) / (sz_au * ss);    /* Number of allocation bitmap clusters */

                /* Create a compressed up-case table */
                sect = b_data + sz_au * clen[0];        /* Table start sector */
                sum = 0;                                                        /* Table checksum to be stored in the 82 entry */
                st = 0; si = 0; i = 0; j = 0; szb_case = 0;
                do {
                        switch (st) {
                        case 0:
                                ch = (WCHAR)ff_wtoupper(si);    /* Get an up-case char */
                                if (ch != si) {
                                        si++; break;            /* Store the up-case char if exist */
                                }
                                for (j = 1; (WCHAR)(si + j) && (WCHAR)(si + j) == ff_wtoupper((WCHAR)(si + j)); j++) ;  /* Get run length of no-case block */
                                if (j >= 128) {
                                        ch = 0xFFFF; st = 2; break;     /* Compress the no-case block if run is >= 128 chars */
                                }
                                st = 1;                 /* Do not compress short run */
                                /* FALLTHROUGH */
                        case 1:
                                ch = si++;              /* Fill the short run */
                                if (--j == 0) st = 0;
                                break;

                        default:
                                ch = (WCHAR)j; si += (WCHAR)j;  /* Number of chars to skip */
                                st = 0;
                        }
                        sum = xsum32(buf[i + 0] = (BYTE)ch, sum);       /* Put it into the write buffer */
                        sum = xsum32(buf[i + 1] = (BYTE)(ch >> 8), sum);
                        i += 2; szb_case += 2;
                        if (si == 0 || i == sz_buf * ss) {              /* Write buffered data when buffer full or end of process */
                                n = (i + ss - 1) / ss;
                                if (disk_write(pdrv, buf, sect, n) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                                sect += n; i = 0;
                        }
                } while (si);
                clen[1] = (szb_case + sz_au * ss - 1) / (sz_au * ss);   /* Number of up-case table clusters */
                clen[2] = 1;    /* Number of root directory clusters */

                /* Initialize the allocation bitmap */
                sect = b_data; nsect = (szb_bit + ss - 1) / ss; /* Start of bitmap and number of bitmap sectors */
                nbit = clen[0] + clen[1] + clen[2];                             /* Number of clusters in-use by system (bitmap, up-case and root-dir) */
                do {
                        memset(buf, 0, sz_buf * ss);                            /* Initialize bitmap buffer */
                        for (i = 0; nbit != 0 && i / 8 < sz_buf * ss; buf[i / 8] |= 1 << (i % 8), i++, nbit--) ;        /* Mark used clusters */
                        n = (nsect > sz_buf) ? sz_buf : nsect;          /* Write the buffered data */
                        if (disk_write(pdrv, buf, sect, n) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        sect += n; nsect -= n;
                } while (nsect);

                /* Initialize the FAT */
                sect = b_fat; nsect = sz_fat;   /* Start of FAT and number of FAT sectors */
                j = nbit = clu = 0;
                do {
                        memset(buf, 0, sz_buf * ss); i = 0;     /* Clear work area and reset write offset */
                        if (clu == 0) { /* Initialize FAT [0] and FAT[1] */
                                st_32(buf + i, 0xFFFFFFF8); i += 4; clu++;
                                st_32(buf + i, 0xFFFFFFFF); i += 4; clu++;
                        }

                        do {                    /* Create chains of bitmap, up-case and root directory */
                                while (nbit != 0 && i < sz_buf * ss) {  /* Create a chain */
                                        st_32(buf + i, (nbit > 1) ? clu + 1 : 0xFFFFFFFF);
                                        i += 4; clu++; nbit--;
                                }
                                if (nbit == 0 && j < 3) nbit = clen[j++];       /* Get next chain length */
                        } while (nbit != 0 && i < sz_buf * ss);
                        n = (nsect > sz_buf) ? sz_buf : nsect;  /* Write the buffered data */
                        if (disk_write(pdrv, buf, sect, n) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        sect += n; nsect -= n;
                } while (nsect);

                /* Initialize the root directory */
                memset(buf, 0, sz_buf * ss);
                buf[SZDIRE * 0 + 0] = ET_VLABEL;                        /* Volume label entry (no label) */
                buf[SZDIRE * 1 + 0] = ET_BITMAP;                        /* Bitmap entry */
                st_32(buf + SZDIRE * 1 + 20, 2);                        /*  cluster */
                st_32(buf + SZDIRE * 1 + 24, szb_bit);          /*  size */
                buf[SZDIRE * 2 + 0] = ET_UPCASE;                        /* Up-case table entry */
                st_32(buf + SZDIRE * 2 + 4, sum);                       /*  sum */
                st_32(buf + SZDIRE * 2 + 20, 2 + clen[0]);      /*  cluster */
                st_32(buf + SZDIRE * 2 + 24, szb_case);         /*  size */
                sect = b_data + sz_au * (clen[0] + clen[1]); nsect = sz_au;     /* Start of the root directory and number of sectors */
                do {    /* Fill root directory sectors */
                        n = (nsect > sz_buf) ? sz_buf : nsect;
                        if (disk_write(pdrv, buf, sect, n) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        memset(buf, 0, ss);     /* Rest of entries are filled with zero */
                        sect += n; nsect -= n;
                } while (nsect);

                /* Create two set of the exFAT VBR blocks */
                sect = b_vol;
                for (n = 0; n < 2; n++) {
                        /* Main record (+0) */
                        memset(buf, 0, ss);
                        memcpy(buf + BS_JmpBoot, "\xEB\x76\x90" "EXFAT   ", 11);        /* Boot jump code (x86), OEM name */
                        st_64(buf + BPB_VolOfsEx, b_vol);                                               /* Volume offset in the physical drive [sector] */
                        st_64(buf + BPB_TotSecEx, sz_vol);                                              /* Volume size [sector] */
                        st_32(buf + BPB_FatOfsEx, (DWORD)(b_fat - b_vol));              /* FAT offset [sector] */
                        st_32(buf + BPB_FatSzEx, sz_fat);                                               /* FAT size [sector] */
                        st_32(buf + BPB_DataOfsEx, (DWORD)(b_data - b_vol));    /* Data offset [sector] */
                        st_32(buf + BPB_NumClusEx, n_clst);                                             /* Number of clusters */
                        st_32(buf + BPB_RootClusEx, 2 + clen[0] + clen[1]);             /* Root directory cluster number */
                        st_32(buf + BPB_VolIDEx, vsn);                                                  /* VSN */
                        st_16(buf + BPB_FSVerEx, 0x100);                                                /* Filesystem version (1.00) */
                        for (buf[BPB_BytsPerSecEx] = 0, i = ss; i >>= 1; buf[BPB_BytsPerSecEx]++) ;             /* Log2 of sector size [byte] */
                        for (buf[BPB_SecPerClusEx] = 0, i = sz_au; i >>= 1; buf[BPB_SecPerClusEx]++) ;  /* Log2 of cluster size [sector] */
                        buf[BPB_NumFATsEx] = 1;                                 /* Number of FATs */
                        buf[BPB_DrvNumEx] = 0x80;                               /* Drive number (for int13) */
                        st_16(buf + BS_BootCodeEx, 0xFEEB);     /* Boot code (x86) */
                        st_16(buf + BS_55AA, 0xAA55);                   /* Signature (placed here regardless of sector size) */
                        for (i = sum = 0; i < ss; i++) {                /* VBR checksum */
                                if (i != BPB_VolFlagEx && i != BPB_VolFlagEx + 1 && i != BPB_PercInUseEx) sum = xsum32(buf[i], sum);
                        }
                        if (disk_write(pdrv, buf, sect++, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        /* Extended bootstrap record (+1..+8) */
                        memset(buf, 0, ss);
                        st_16(buf + ss - 2, 0xAA55);    /* Signature (placed at end of sector) */
                        for (j = 1; j < 9; j++) {
                                for (i = 0; i < ss; sum = xsum32(buf[i++], sum)) ;      /* VBR checksum */
                                if (disk_write(pdrv, buf, sect++, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        }
                        /* OEM/Reserved record (+9..+10) */
                        memset(buf, 0, ss);
                        for ( ; j < 11; j++) {
                                for (i = 0; i < ss; sum = xsum32(buf[i++], sum)) ;      /* VBR checksum */
                                if (disk_write(pdrv, buf, sect++, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        }
                        /* Sum record (+11) */
                        for (i = 0; i < ss; i += 4) st_32(buf + i, sum);        /* Fill with checksum value */
                        if (disk_write(pdrv, buf, sect++, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                }

        } else
#endif  /* FF_FS_EXFAT */
        {       /* Create an FAT/FAT32 volume */
                do {
                        pau = sz_au;
                        /* Pre-determine number of clusters and FAT sub-type */
                        if (fsty == FS_FAT32) { /* FAT32 volume */
                                if (pau == 0) { /* AU auto-selection */
                                        n = (DWORD)sz_vol / 0x20000;    /* Volume size in unit of 128KS */
                                        for (i = 0, pau = 1; cst32[i] && cst32[i] <= n; i++, pau <<= 1) ;       /* Get from table */
                                }
                                n_clst = (DWORD)sz_vol / pau;   /* Number of clusters */
                                sz_fat = (n_clst * 4 + 8 + ss - 1) / ss;        /* FAT size [sector] */
                                sz_rsv = 32;    /* Number of reserved sectors */
                                sz_dir = 0;             /* No static directory */
                                if (n_clst <= MAX_FAT16 || n_clst > MAX_FAT32) LEAVE_MKFS(FR_MKFS_ABORTED);
                        } else {                                /* FAT volume */
                                if (pau == 0) { /* au auto-selection */
                                        n = (DWORD)sz_vol / 0x1000;     /* Volume size in unit of 4KS */
                                        for (i = 0, pau = 1; cst[i] && cst[i] <= n; i++, pau <<= 1) ;   /* Get from table */
                                }
                                n_clst = (DWORD)sz_vol / pau;
                                if (n_clst > MAX_FAT12) {
                                        n = n_clst * 2 + 4;             /* FAT size [byte] */
                                } else {
                                        fsty = FS_FAT12;
                                        n = (n_clst * 3 + 1) / 2 + 3;   /* FAT size [byte] */
                                }
                                sz_fat = (n + ss - 1) / ss;             /* FAT size [sector] */
                                sz_rsv = 1;                                             /* Number of reserved sectors */
                                sz_dir = (DWORD)n_root * SZDIRE / ss;   /* Root directory size [sector] */
                        }
                        b_fat = b_vol + sz_rsv;                                         /* FAT base */
                        b_data = b_fat + sz_fat * n_fat + sz_dir;       /* Data base */

                        /* Align data area to erase block boundary (for flash memory media) */
                        n = (DWORD)(((b_data + sz_blk - 1) & ~(sz_blk - 1)) - b_data);  /* Sectors to next nearest from current data base */
                        if (fsty == FS_FAT32) {         /* FAT32: Move FAT */
                                sz_rsv += n; b_fat += n;
                        } else {                                        /* FAT: Expand FAT */
                                if (n % n_fat) {        /* Adjust fractional error if needed */
                                        n--; sz_rsv++; b_fat++;
                                }
                                sz_fat += n / n_fat;
                        }

                        /* Determine number of clusters and final check of validity of the FAT sub-type */
                        if (sz_vol < b_data + pau * MIN_FAT12 - b_vol) LEAVE_MKFS(FR_MKFS_ABORTED);	/* Too small volume for this configuration? */
                        n_clst = ((DWORD)sz_vol - sz_rsv - sz_fat * n_fat - sz_dir) / pau;
                        if (fsty == FS_FAT32) {
                                if (n_clst <= MAX_FAT16) {      /* Too few clusters for FAT32? */
                                        if (sz_au == 0 && (sz_au = pau / 2) != 0) continue;     /* Adjust cluster size and retry */
                                        LEAVE_MKFS(FR_MKFS_ABORTED);
                                }
                        }
                        if (fsty == FS_FAT16) {
                                if (n_clst > MAX_FAT16) {       /* Too many clusters for FAT16 */
                                        if (sz_au == 0 && (pau * 2) <= 64) {
                                                sz_au = pau * 2; continue;      /* Adjust cluster size and retry */
                                        }
                                        if ((fsopt & FM_FAT32)) {
                                                fsty = FS_FAT32; continue;      /* Switch type to FAT32 and retry */
                                        }
                                        if (sz_au == 0 && (sz_au = pau * 2) <= 128) continue;   /* Adjust cluster size and retry */
                                        LEAVE_MKFS(FR_MKFS_ABORTED);
                                }
                                if  (n_clst <= MAX_FAT12) {     /* Too few clusters for FAT16 */
                                        if (sz_au == 0 && (sz_au = pau * 2) <= 128) continue;   /* Adjust cluster size and retry */
                                        LEAVE_MKFS(FR_MKFS_ABORTED);
                                }
                        }
                        if (fsty == FS_FAT12 && n_clst > MAX_FAT12) LEAVE_MKFS(FR_MKFS_ABORTED);        /* Too many clusters for FAT12 */

                        /* Ok, it is the valid cluster configuration */
                        break;
                } while (1);

#if FF_USE_TRIM
                lba[0] = b_vol; lba[1] = b_vol + sz_vol - 1;    /* Inform storage device that the volume area may be erased */
                disk_ioctl(pdrv, CTRL_TRIM, lba);
#endif
                /* Create FAT VBR */
                memset(buf, 0, ss);
                memcpy(buf + BS_JmpBoot, "\xEB\xFE\x90" "MSDOS5.0", 11);        /* Boot jump code (x86), OEM name */
                st_16(buf + BPB_BytsPerSec, ss);                                /* Sector size [byte] */
                buf[BPB_SecPerClus] = (BYTE)pau;                                /* Cluster size [sector] */
                st_16(buf + BPB_RsvdSecCnt, (WORD)sz_rsv);              /* Size of reserved area */
                buf[BPB_NumFATs] = (BYTE)n_fat;                                 /* Number of FATs */
                st_16(buf + BPB_RootEntCnt, (WORD)((fsty == FS_FAT32) ? 0 : n_root));   /* Number of root directory entries */
                if (sz_vol < 0x10000) {
                        st_16(buf + BPB_TotSec16, (WORD)sz_vol);        /* Volume size in 16-bit LBA */
                } else {
                        st_32(buf + BPB_TotSec32, (DWORD)sz_vol);       /* Volume size in 32-bit LBA */
                }
                buf[BPB_Media] = 0xF8;                                                  /* Media descriptor byte */
                st_16(buf + BPB_SecPerTrk, 63);                                 /* Number of sectors per track (for int13) */
                st_16(buf + BPB_NumHeads, 255);                                 /* Number of heads (for int13) */
                st_32(buf + BPB_HiddSec, (DWORD)b_vol);                 /* Volume offset in the physical drive [sector] */
                if (fsty == FS_FAT32) {
                        st_32(buf + BS_VolID32, vsn);                           /* VSN */
                        st_32(buf + BPB_FATSz32, sz_fat);                       /* FAT size [sector] */
                        st_32(buf + BPB_RootClus32, 2);                         /* Root directory cluster # (2) */
                        st_16(buf + BPB_FSInfo32, 1);                           /* Offset of FSINFO sector (VBR + 1) */
                        st_16(buf + BPB_BkBootSec32, 6);                        /* Offset of backup VBR (VBR + 6) */
                        buf[BS_DrvNum32] = 0x80;                                        /* Drive number (for int13) */
                        buf[BS_BootSig32] = 0x29;                                       /* Extended boot signature */
                        memcpy(buf + BS_VolLab32, "NO NAME    " "FAT32   ", 19);        /* Volume label, FAT signature */
                } else {
                        st_32(buf + BS_VolID, vsn);                                     /* VSN */
                        st_16(buf + BPB_FATSz16, (WORD)sz_fat);         /* FAT size [sector] */
                        buf[BS_DrvNum] = 0x80;                                          /* Drive number (for int13) */
                        buf[BS_BootSig] = 0x29;                                         /* Extended boot signature */
                        memcpy(buf + BS_VolLab, "NO NAME    " "FAT     ", 19);  /* Volume label, FAT signature */
                }
                st_16(buf + BS_55AA, 0xAA55);                                   /* Signature (offset is fixed here regardless of sector size) */
                if (disk_write(pdrv, buf, b_vol, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR); /* Write it to the VBR sector */

                /* Create FSINFO record if needed */
                if (fsty == FS_FAT32) {
                        disk_write(pdrv, buf, b_vol + 6, 1);            /* Write backup VBR (VBR + 6) */
                        memset(buf, 0, ss);
                        st_32(buf + FSI_LeadSig, 0x41615252);
                        st_32(buf + FSI_StrucSig, 0x61417272);
                        st_32(buf + FSI_Free_Count, n_clst - 1);        /* Number of free clusters */
                        st_32(buf + FSI_Nxt_Free, 2);                           /* Last allocated cluster# */
                        st_16(buf + BS_55AA, 0xAA55);
                        disk_write(pdrv, buf, b_vol + 7, 1);            /* Write backup FSINFO (VBR + 7) */
                        disk_write(pdrv, buf, b_vol + 1, 1);            /* Write original FSINFO (VBR + 1) */
                }

                /* Initialize FAT area */
                memset(buf, 0, sz_buf * ss);
                sect = b_fat;           /* FAT start sector */
                for (i = 0; i < n_fat; i++) {                   /* Initialize FATs each */
                        if (fsty == FS_FAT32) {
                                st_32(buf + 0, 0xFFFFFFF8);     /* FAT[0] */
                                st_32(buf + 4, 0xFFFFFFFF);     /* FAT[1] */
                                st_32(buf + 8, 0x0FFFFFFF);     /* FAT[2] (root directory at cluster# 2) */
                        } else {
                                st_32(buf + 0, (fsty == FS_FAT12) ? 0xFFFFF8 : 0xFFFFFFF8);     /* FAT[0] and FAT[1] */
                        }
                        nsect = sz_fat;         /* Number of FAT sectors */
                        do {    /* Fill FAT sectors */
                                n = (nsect > sz_buf) ? sz_buf : nsect;
                                if (disk_write(pdrv, buf, sect, (UINT)n) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                                memset(buf, 0, ss);     /* Rest of FAT area is initially zero */
                                sect += n; nsect -= n;
                        } while (nsect);
                }

                /* Initialize root directory (fill with zero) */
                nsect = (fsty == FS_FAT32) ? pau : sz_dir;      /* Number of root directory sectors */
                do {
                        n = (nsect > sz_buf) ? sz_buf : nsect;
                        if (disk_write(pdrv, buf, sect, (UINT)n) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);
                        sect += n; nsect -= n;
                } while (nsect);
        }

        /* A FAT volume has been created here */

        /* Determine system ID in the MBR partition table */
        if (FF_FS_EXFAT && fsty == FS_EXFAT) {
                sys = 0x07;             /* exFAT */
        } else if (fsty == FS_FAT32) {
                sys = 0x0C;             /* FAT32X */
        } else if (sz_vol >= 0x10000) {
                sys = 0x06;             /* FAT12/16 (large) */
        } else if (fsty == FS_FAT16) {
                sys = 0x04;             /* FAT16 */
        } else {
                sys = 0x01;             /* FAT12 */
        }

        /* Update partition information */
        if (FF_MULTI_PARTITION && ipart != 0) { /* Volume is in the existing partition */
                if (!FF_LBA64 || !(fsopt & 0x80)) {     /* Is the partition in MBR? */
                        /* Update system ID in the partition table */
                        if (disk_read(pdrv, buf, 0, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);      /* Read the MBR */
                        buf[MBR_Table + (ipart - 1) * SZ_PTE + PTE_System] = sys;                       /* Set system ID */
                        if (disk_write(pdrv, buf, 0, 1) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);     /* Write it back to the MBR */
                }
        } else {                                                                /* Volume as a new single partition */
                if (!(fsopt & FM_SFD)) {                        /* Create partition table if not in SFD format */
                        lba[0] = sz_vol; lba[1] = 0;
                        res = create_partition(pdrv, lba, sys, buf);
                        if (res != FR_OK) LEAVE_MKFS(res);
                }
        }

        if (disk_ioctl(pdrv, CTRL_SYNC, 0) != RES_OK) LEAVE_MKFS(FR_DISK_ERR);

        LEAVE_MKFS(FR_OK);
}




#if FF_MULTI_PARTITION
/*-----------------------------------------------------------------------*/
/* API: Create Partition Table on the Physical Drive                     */
/*-----------------------------------------------------------------------*/

FRESULT f_fdisk (
        BYTE pdrv,                      /* Physical drive number */
        const LBA_t ptbl[],     /* Pointer to the size table for each partitions */
        void* work                      /* Pointer to the working buffer (null: use heap memory) */
)
{
        BYTE *buf = (BYTE*)work;
        DSTATUS stat;
        FRESULT res;


        /* Initialize the physical drive */
        stat = disk_initialize(pdrv);
        if (stat & STA_NOINIT) return FR_NOT_READY;
        if (stat & STA_PROTECT) return FR_WRITE_PROTECTED;

#if FF_USE_LFN == 3
        if (!buf) buf = ff_memalloc(FF_MAX_SS); /* Use heap memory for working buffer */
#endif
        if (!buf) return FR_NOT_ENOUGH_CORE;

        res = create_partition(pdrv, ptbl, 0x07, buf);  /* Create partitions (system ID is temporary setting and determined by f_mkfs) */

        LEAVE_MKFS(res);
}

#endif /* FF_MULTI_PARTITION */
#endif /* !FF_FS_READONLY && FF_USE_MKFS */




#if FF_USE_STRFUNC
#if FF_USE_LFN && FF_LFN_UNICODE && (FF_STRF_ENCODE < 0 || FF_STRF_ENCODE > 3)
#error Wrong FF_STRF_ENCODE setting
#endif
/*-----------------------------------------------------------------------*/
/* API: Get a String from the File                                       */
/*-----------------------------------------------------------------------*/

TCHAR* f_gets (
        TCHAR* buff,    /* Pointer to the buffer to store read string */
        int len,                /* Size of string buffer (items) */
        FIL* fp                 /* Pointer to the file object */
)
{
        int nc = 0;
        TCHAR *p = buff;
        BYTE s[4];
        UINT rc;
        DWORD dc;
#if FF_USE_LFN && FF_LFN_UNICODE && FF_STRF_ENCODE <= 2
        WCHAR wc;
#endif
#if FF_USE_LFN && FF_LFN_UNICODE && FF_STRF_ENCODE == 3
        UINT ct;
#endif

#if FF_USE_LFN && FF_LFN_UNICODE                        /* With code conversion (Unicode API) */
        /* Make a room for the character and terminator  */
        if (FF_LFN_UNICODE == 1) len -= (FF_STRF_ENCODE == 0) ? 1 : 2;
        if (FF_LFN_UNICODE == 2) len -= (FF_STRF_ENCODE == 0) ? 3 : 4;
        if (FF_LFN_UNICODE == 3) len -= 1;
        while (nc < len) {
#if FF_STRF_ENCODE == 0                         /* Read a character in ANSI/OEM */
                f_read(fp, s, 1, &rc);          /* Get a code unit */
                if (rc != 1) break;                     /* EOF? */
                wc = s[0];
                if (dbc_1st((BYTE)wc)) {        /* DBC 1st byte? */
                        f_read(fp, s, 1, &rc);  /* Get 2nd byte */
                        if (rc != 1 || !dbc_2nd(s[0])) continue;        /* Wrong code? */
                        wc = wc << 8 | s[0];
                }
                dc = ff_oem2uni(wc, CODEPAGE);  /* Convert ANSI/OEM into Unicode */
                if (dc == 0) continue;          /* Conversion error? */
#elif FF_STRF_ENCODE == 1 || FF_STRF_ENCODE == 2        /* Read a character in UTF-16LE/BE */
                f_read(fp, s, 2, &rc);          /* Get a code unit */
                if (rc != 2) break;                     /* EOF? */
                dc = (FF_STRF_ENCODE == 1) ? ld_16(s) : s[0] << 8 | s[1];
                if (IsSurrogateL(dc)) continue; /* Broken surrogate pair? */
                if (IsSurrogateH(dc)) {         /* High surrogate? */
                        f_read(fp, s, 2, &rc);  /* Get low surrogate */
                        if (rc != 2) break;             /* EOF? */
                        wc = (FF_STRF_ENCODE == 1) ? ld_16(s) : s[0] << 8 | s[1];
                        if (!IsSurrogateL(wc)) continue;        /* Broken surrogate pair? */
                        dc = ((dc & 0x3FF) + 0x40) << 10 | (wc & 0x3FF);        /* Merge surrogate pair */
                }
#else   /* Read a character in UTF-8 */
                f_read(fp, s, 1, &rc);          /* Get a code unit */
                if (rc != 1) break;                     /* EOF? */
                dc = s[0];
                if (dc >= 0x80) {                       /* Multi-byte sequence? */
                        ct = 0;
                        if ((dc & 0xE0) == 0xC0) {      /* 2-byte sequence? */
                                dc &= 0x1F; ct = 1;
                        }
                        if ((dc & 0xF0) == 0xE0) {      /* 3-byte sequence? */
                                dc &= 0x0F; ct = 2;
                        }
                        if ((dc & 0xF8) == 0xF0) {      /* 4-byte sequence? */
                                dc &= 0x07; ct = 3;
                        }
                        if (ct == 0) continue;
                        f_read(fp, s, ct, &rc); /* Get trailing bytes */
                        if (rc != ct) break;
                        rc = 0;
                        do {    /* Merge the byte sequence */
                                if ((s[rc] & 0xC0) != 0x80) break;
                                dc = dc << 6 | (s[rc] & 0x3F);
                        } while (++rc < ct);
                        if (rc != ct || dc < 0x80 || IsSurrogate(dc) || dc >= 0x110000) continue;       /* Wrong encoding? */
                }
#endif
                /* A code point is available in dc to be output */

                if (FF_USE_STRFUNC == 2 && dc == '\r') continue;        /* Strip \r off if needed */
#if FF_LFN_UNICODE == 1 || FF_LFN_UNICODE == 3  /* Output it in UTF-16/32 encoding */
                if (FF_LFN_UNICODE == 1 && dc >= 0x10000) {     /* Out of BMP at UTF-16? */
                        *p++ = (TCHAR)(0xD800 | ((dc >> 10) - 0x40)); nc++;     /* Make and output high surrogate */
                        dc = 0xDC00 | (dc & 0x3FF);             /* Make low surrogate */
                }
                *p++ = (TCHAR)dc; nc++;
                if (dc == '\n') break;  /* End of line? */
#elif FF_LFN_UNICODE == 2               /* Output it in UTF-8 encoding */
                if (dc < 0x80) {        /* Single byte? */
                        *p++ = (TCHAR)dc;
                        nc++;
                        if (dc == '\n') break;  /* End of line? */
                } else if (dc < 0x800) {        /* 2-byte sequence? */
                        *p++ = (TCHAR)(0xC0 | (dc >> 6 & 0x1F));
                        *p++ = (TCHAR)(0x80 | (dc >> 0 & 0x3F));
                        nc += 2;
                } else if (dc < 0x10000) {      /* 3-byte sequence? */
                        *p++ = (TCHAR)(0xE0 | (dc >> 12 & 0x0F));
                        *p++ = (TCHAR)(0x80 | (dc >> 6 & 0x3F));
                        *p++ = (TCHAR)(0x80 | (dc >> 0 & 0x3F));
                        nc += 3;
                } else {                                        /* 4-byte sequence */
                        *p++ = (TCHAR)(0xF0 | (dc >> 18 & 0x07));
                        *p++ = (TCHAR)(0x80 | (dc >> 12 & 0x3F));
                        *p++ = (TCHAR)(0x80 | (dc >> 6 & 0x3F));
                        *p++ = (TCHAR)(0x80 | (dc >> 0 & 0x3F));
                        nc += 4;
                }
#endif
        }

#else                   /* Byte-by-byte read without any conversion (ANSI/OEM API) */
        len -= 1;       /* Make a room for the terminator */
        while (nc < len) {
                f_read(fp, s, 1, &rc);  /* Get a byte */
                if (rc != 1) break;             /* EOF? */
                dc = s[0];
                if (FF_USE_STRFUNC == 2 && dc == '\r') continue;
                *p++ = (TCHAR)dc; nc++;
                if (dc == '\n') break;
        }
#endif

        *p = 0;         /* Terminate the string */
        return nc ? buff : 0;   /* When no data read due to EOF or error, return with error. */
}




#if !FF_FS_READONLY
#include <stdarg.h>
#define SZ_PUTC_BUF     64
#define SZ_NUM_BUF      32

/*-----------------------------------------------------------------------*/
/* API: Put a Character to the File (with sub-functions)                 */
/*-----------------------------------------------------------------------*/

/* Output buffer and work area */

typedef struct {
        FIL *fp;                /* Pointer to the writing file */
        int idx, nchr;  /* Write index of buf[] (-1:error), number of written encoding units */
#if FF_USE_LFN && FF_LFN_UNICODE == 1
        WCHAR hs;
#elif FF_USE_LFN && FF_LFN_UNICODE == 2
        BYTE bs[4];
        UINT wi, ct;
#endif
        BYTE buf[SZ_PUTC_BUF];  /* Write buffer */
} putbuff;


/* Buffered file write with code conversion */

static void putc_bfd (putbuff* pb, TCHAR c)
{
        UINT n;
        int i, nc;
#if FF_USE_LFN && FF_LFN_UNICODE
        WCHAR hs, wc;
#if FF_LFN_UNICODE == 2
        DWORD dc;
        const TCHAR* tp;
#endif
#endif

        if (FF_USE_STRFUNC == 2 && c == '\n') {  /* LF -> CRLF conversion */
                putc_bfd(pb, '\r');
        }

        i = pb->idx;                    /* Write index of pb->buf[] */
        if (i < 0) return;              /* In write error? */
        nc = pb->nchr;                  /* Write unit counter */

#if FF_USE_LFN && FF_LFN_UNICODE
#if FF_LFN_UNICODE == 1         /* UTF-16 input */
        if (IsSurrogateH(c)) {  /* Is this a high-surrogate? */
                pb->hs = c; return;     /* Save it for next */
        }
        hs = pb->hs; pb->hs = 0;
        if (hs != 0) {                  /* Is there a leading high-surrogate? */
                if (!IsSurrogateL(c)) hs = 0;   /* Discard high-surrogate if a stray high-surrogate */
        } else {
                if (IsSurrogateL(c)) return;    /* Discard stray low-surrogate */
        }
        wc = c;
#elif FF_LFN_UNICODE == 2       /* UTF-8 input */
        for (;;) {
                if (pb->ct == 0) {      /* Not in the multi-byte sequence? */
                        pb->bs[pb->wi = 0] = (BYTE)c;   /* Save 1st byte */
                        if ((BYTE)c < 0x80) break;                                      /* Single byte code? */
                        if (((BYTE)c & 0xE0) == 0xC0) pb->ct = 1;       /* 2-byte sequence? */
                        if (((BYTE)c & 0xF0) == 0xE0) pb->ct = 2;       /* 3-byte sequence? */
                        if (((BYTE)c & 0xF8) == 0xF0) pb->ct = 3;       /* 4-byte sequence? */
                        return;                                                                         /* Invalid leading byte (discard it) */
                } else {                                /* In the multi-byte sequence */
                        if (((BYTE)c & 0xC0) != 0x80) { /* Broken sequence? */
                                pb->ct = 0; continue;           /* Discard the sequence */
                        }
                        pb->bs[++pb->wi] = (BYTE)c;     /* Save the trailing byte */
                        if (--pb->ct == 0) break;       /* End of the sequence? */
                        return;
                }
        }
        tp = (const TCHAR*)pb->bs;
        dc = tchar2uni(&tp);                    /* UTF-8 ==> UTF-16 */
        if (dc == 0xFFFFFFFF) return;   /* Wrong code? */
        hs = (WCHAR)(dc >> 16);
        wc = (WCHAR)dc;
#elif FF_LFN_UNICODE == 3       /* UTF-32 input */
        if (IsSurrogate(c) || c >= 0x110000) return;    /* Discard invalid code */
        if (c >= 0x10000) {             /* Out of BMP? */
                hs = (WCHAR)(0xD800 | ((c >> 10) - 0x40));      /* Make high surrogate */
                wc = 0xDC00 | (c & 0x3FF);                                      /* Make low surrogate */
        } else {
                hs = 0;
                wc = (WCHAR)c;
        }
#endif
        /* A code point in UTF-16 is available in hs and wc */

#if FF_STRF_ENCODE == 1         /* Write a code point in UTF-16LE */
        if (hs != 0) {  /* Surrogate pair? */
                st_16(&pb->buf[i], hs);
                i += 2;
                nc++;
        }
        st_16(&pb->buf[i], wc);
        i += 2;
#elif FF_STRF_ENCODE == 2       /* Write a code point in UTF-16BE */
        if (hs != 0) {  /* Surrogate pair? */
                pb->buf[i++] = (BYTE)(hs >> 8);
                pb->buf[i++] = (BYTE)hs;
                nc++;
        }
        pb->buf[i++] = (BYTE)(wc >> 8);
        pb->buf[i++] = (BYTE)wc;
#elif FF_STRF_ENCODE == 3       /* Write a code point in UTF-8 */
        if (hs != 0) {  /* 4-byte sequence? */
                nc += 3;
                hs = (hs & 0x3FF) + 0x40;
                pb->buf[i++] = (BYTE)(0xF0 | hs >> 8);
                pb->buf[i++] = (BYTE)(0x80 | (hs >> 2 & 0x3F));
                pb->buf[i++] = (BYTE)(0x80 | (hs & 3) << 4 | (wc >> 6 & 0x0F));
                pb->buf[i++] = (BYTE)(0x80 | (wc & 0x3F));
        } else {
                if (wc < 0x80) {        /* Single byte? */
                        pb->buf[i++] = (BYTE)wc;
                } else {
                        if (wc < 0x800) {       /* 2-byte sequence? */
                                nc += 1;
                                pb->buf[i++] = (BYTE)(0xC0 | wc >> 6);
                        } else {                        /* 3-byte sequence */
                                nc += 2;
                                pb->buf[i++] = (BYTE)(0xE0 | wc >> 12);
                                pb->buf[i++] = (BYTE)(0x80 | (wc >> 6 & 0x3F));
                        }
                        pb->buf[i++] = (BYTE)(0x80 | (wc & 0x3F));
                }
        }
#else                                           /* Write a code point in ANSI/OEM */
        if (hs != 0) return;
        wc = ff_uni2oem(wc, CODEPAGE);  /* UTF-16 ==> ANSI/OEM */
        if (wc == 0) return;
        if (wc >= 0x100) {
                pb->buf[i++] = (BYTE)(wc >> 8); nc++;
        }
        pb->buf[i++] = (BYTE)wc;
#endif

#else                                                   /* ANSI/OEM input (without re-encoding) */
        pb->buf[i++] = (BYTE)c;
#endif

        if (i >= (int)(sizeof pb->buf) - 4) {   /* Write buffered characters to the file */
                f_write(pb->fp, pb->buf, (UINT)i, &n);
                i = (n == (UINT)i) ? 0 : -1;
        }
        pb->idx = i;
        pb->nchr = nc + 1;
}


/* Flush characters left in the buffer and return number of characters written */

static int putc_flush (putbuff* pb)
{
        UINT nw;

        if (   pb->idx >= 0     /* Flush buffered characters to the file */
                && f_write(pb->fp, pb->buf, (UINT)pb->idx, &nw) == FR_OK
                && (UINT)pb->idx == nw) {
                return pb->nchr;
        }
        return -1;
}


/* Initialize write buffer */

static void putc_init (putbuff* pb, FIL* fp)
{
        memset(pb, 0, sizeof (putbuff));
        pb->fp = fp;
}



int f_putc (
        TCHAR c,        /* A character to be output */
        FIL* fp         /* Pointer to the file object */
)
{
        putbuff pb;


        putc_init(&pb, fp);
        putc_bfd(&pb, c);       /* Put the character */
        return putc_flush(&pb);
}




/*-----------------------------------------------------------------------*/
/* API: Put a String to the File                                         */
/*-----------------------------------------------------------------------*/

int f_puts (
        const TCHAR* str,       /* Pointer to the string to be output */
        FIL* fp                         /* Pointer to the file object */
)
{
        putbuff pb;


        putc_init(&pb, fp);
        while (*str) putc_bfd(&pb, *str++);             /* Put the string */
        return putc_flush(&pb);
}




/*-----------------------------------------------------------------------*/
/* API: Put a Formatted String to the File (with sub-functions)          */
/*-----------------------------------------------------------------------*/
#if FF_PRINT_FLOAT && FF_INTDEF == 2
#include <math.h>

static int ilog10 (double n)    /* Calculate log10(n) in integer output */
{
        int rv = 0;

        while (n >= 10) {       /* Decimate digit in right shift */
                if (n >= 100000) {
                        n /= 100000; rv += 5;
                } else {
                        n /= 10; rv++;
                }
        }
        while (n < 1) {         /* Decimate digit in left shift */
                if (n < 0.00001) {
                        n *= 100000; rv -= 5;
                } else {
                        n *= 10; rv--;
                }
        }
        return rv;
}


static double i10x (int n)      /* Calculate 10^n in integer input */
{
        double rv = 1;

        while (n > 0) {         /* Left shift */
                if (n >= 5) {
                        rv *= 100000; n -= 5;
                } else {
                        rv *= 10; n--;
                }
        }
        while (n < 0) {         /* Right shift */
                if (n <= -5) {
                        rv /= 100000; n += 5;
                } else {
                        rv /= 10; n++;
                }
        }
        return rv;
}


static void ftoa (
        char* buf,      /* Buffer to output the floating point string */
        double val,     /* Value to output */
        int prec,       /* Number of fractional digits */
        TCHAR fmt       /* Notation */
)
{
        int digit;
        int exp = 0, mag = 0;
        char sign = 0;
        double w;
        const char *er = 0;
        const char ds = FF_PRINT_FLOAT == 2 ? ',' : '.';


        if (isnan(val)) {                       /* Not a number? */
                er = "NaN";
        } else {
                if (prec < 0) prec = 6; /* Default precision? (6 fractional digits) */
                if (val < 0) {                  /* Negative? */
                        val = 0 - val; sign = '-';
                } else {
                        sign = '+';
                }
                if (isinf(val)) {               /* Infinite? */
                        er = "INF";
                } else {
                        if (fmt == 'f') {       /* Decimal notation? */
                                val += i10x(0 - prec) / 2;      /* Round (nearest) */
                                mag = ilog10(val);
                                if (mag < 0) mag = 0;
                                if (mag + prec + 3 >= SZ_NUM_BUF) er = "OV";    /* Buffer overflow? */
                        } else {                        /* E notation */
                                if (val != 0) {         /* Not a true zero? */
                                        val += i10x(ilog10(val) - prec) / 2;    /* Round (nearest) */
                                        exp = ilog10(val);
                                        if (exp > 99 || prec + 7 >= SZ_NUM_BUF) {       /* Buffer overflow or E > +99? */
                                                er = "OV";
                                        } else {
                                                if (exp < -99) exp = -99;
                                                val /= i10x(exp);       /* Normalize */
                                        }
                                }
                        }
                }
                if (!er) {      /* Not error condition */
                        if (sign == '-') *buf++ = sign; /* Add a - if negative value */
                        do {                            /* Put decimal number */
                                if (mag == -1) *buf++ = ds;     /* Insert a decimal separator when get into fractional part */
                                w = i10x(mag);                          /* Snip the highest digit d */
                                digit = (int)(val / w); val -= digit * w;
                                *buf++ = (char)('0' + digit);   /* Put the digit */
                        } while (--mag >= -prec);               /* Output all digits specified by prec */
                        if (fmt != 'f') {       /* Put exponent if needed */
                                *buf++ = (char)fmt;
                                if (exp < 0) {
                                        exp = 0 - exp; *buf++ = '-';
                                } else {
                                        *buf++ = '+';
                                }
                                *buf++ = (char)('0' + exp / 10);
                                *buf++ = (char)('0' + exp % 10);
                        }
                }
        }
        if (er) {       /* Error condition */
                if (sign) *buf++ = sign;                /* Add sign if needed */
                do {            /* Put error symbol */
                        *buf++ = *er++;
                } while (*er);
        }
        *buf = 0;       /* Term */
}
#endif  /* FF_PRINT_FLOAT && FF_INTDEF == 2 */



int f_printf (
        FIL* fp,                        /* Pointer to the file object */
        const TCHAR* fmt,       /* Pointer to the format string */
        ...                                     /* Optional arguments... */
)
{
        va_list arp;
        putbuff pb;
        UINT i, j, width, flag, radix;
        int prec;
#if FF_PRINT_LLI && FF_INTDEF == 2
        QWORD val;
#else
        DWORD val;
#endif
        TCHAR *tp;
        TCHAR chr, pad;
        TCHAR nul = 0;
        char digit, str[SZ_NUM_BUF];


        putc_init(&pb, fp);

        va_start(arp, fmt);

        for (;;) {
                chr = *fmt++;
                if (chr == 0) break;            /* End of format string */
                if (chr != '%') {                       /* Not an escape character (pass-through) */
                        putc_bfd(&pb, chr);
                        continue;
                }
                flag = width = 0; pad = ' '; prec = -1; /* Initialize the parameters */
                chr = *fmt++;
                if (chr == '0') {                       /* Flag: '0' padded */
                        pad = '0'; chr = *fmt++;
                } else if (chr == '-') {        /* Flag: Left aligned */
                        flag = 2; chr = *fmt++;
                }
                if (chr == '*') {                       /* Minimum width from an argument */
                        width = (UINT)va_arg(arp, int);
                        chr = *fmt++;
                } else {
                        while (IsDigit(chr)) {  /* Minimum width */
                                width = width * 10 + chr - '0';
                                chr = *fmt++;
                        }
                }
                if (chr == '.') {                       /* Precision */
                        chr = *fmt++;
                        if (chr == '*') {               /* Precision from an argument */
                                prec = va_arg(arp, int);
                                chr = *fmt++;
                        } else {
                                prec = 0;
                                while (IsDigit(chr)) {  /* Precision */
                                        prec = prec * 10 + chr - '0';
                                        chr = *fmt++;
                                }
                        }
                }
                if (chr == 'l') {                       /* Size: long int */
                        flag |= 4; chr = *fmt++;
#if FF_PRINT_LLI && FF_INTDEF == 2
                        if (chr == 'l') {               /* Size: long long int */
                                flag |= 8; chr = *fmt++;
                        }
#endif
                }
                if (chr == 0) break;            /* End of format string */
                switch (chr) {                          /* Atgument type is... */
                case 'b':                                       /* Unsigned binary */
                        radix = 2; break;

                case 'o':                                       /* Unsigned octal */
                        radix = 8; break;

                case 'd':                                       /* Signed decimal */
                case 'u':                                       /* Unsigned decimal */
                        radix = 10; break;

                case 'x':                                       /* Unsigned hexadecimal (lower case) */
                case 'X':                                       /* Unsigned hexadecimal (upper case) */
                        radix = 16; break;

                case 'c':                                       /* Character */
                        putc_bfd(&pb, (TCHAR)va_arg(arp, int));
                        continue;

                case 's':                                       /* String */
                        tp = va_arg(arp, TCHAR*);       /* Get a pointer argument */
                        if (!tp) tp = &nul;                     /* Null pointer generates a null string */
                        for (j = 0; tp[j]; j++) ;       /* j = tcslen(tp) */
                        if (prec >= 0 && j > (UINT)prec) j = (UINT)prec;        /* Limited length of string body */
                        for ( ; !(flag & 2) && j < width; j++) putc_bfd(&pb, pad);      /* Left padding */
                        while (*tp && prec--) putc_bfd(&pb, *tp++);             /* Body */
                        while (j++ < width) putc_bfd(&pb, ' ');                 /* Right padding */
                        continue;
#if FF_PRINT_FLOAT && FF_INTDEF == 2
                case 'f':                                       /* Floating point (decimal) */
                case 'e':                                       /* Floating point (e) */
                case 'E':                                       /* Floating point (E) */
                        ftoa(str, va_arg(arp, double), prec, chr);              /* Make a floating point string */
                        for (j = strlen(str); !(flag & 2) && j < width; j++) putc_bfd(&pb, pad);        /* Leading pads */
                        for (i = 0; str[i]; putc_bfd(&pb, str[i++])) ;  /* Body */
                        while (j++ < width) putc_bfd(&pb, ' ');                 /* Trailing pads */
                        continue;
#endif
                default:                                        /* Unknown type (pass-through) */
                        putc_bfd(&pb, chr);
                        continue;
                }

                /* Get an integer argument and put it in numeral */
#if FF_PRINT_LLI && FF_INTDEF == 2
                if (flag & 8) {         /* long long argument? */
                        val = (QWORD)va_arg(arp, long long);
                } else if (flag & 4) {  /* long argument? */
                        val = (chr == 'd') ? (QWORD)(long long)va_arg(arp, long) : (QWORD)va_arg(arp, unsigned long);
                } else {                        /* int/short/char argument */
                        val = (chr == 'd') ? (QWORD)(long long)va_arg(arp, int) : (QWORD)va_arg(arp, unsigned int);
                }
                if (chr == 'd' && (val & 0x8000000000000000)) { /* Negative value? */
                        val = 0 - val; flag |= 1;
                }
#else
                if (flag & 4) { /* long argument? */
                        val = (DWORD)va_arg(arp, long);
                } else {                /* int/short/char argument */
                        val = (chr == 'd') ? (DWORD)(long)va_arg(arp, int) : (DWORD)va_arg(arp, unsigned int);
                }
                if (chr == 'd' && (val & 0x80000000)) { /* Negative value? */
                        val = 0 - val; flag |= 1;
                }
#endif
                i = 0;
                do {    /* Make an integer number string */
                        digit = (char)(val % radix) + '0'; val /= radix;
                        if (digit > '9') digit += (chr == 'x') ? 0x27 : 0x07;
                        str[i++] = digit;
                } while (val && i < SZ_NUM_BUF);
                if (flag & 1) str[i++] = '-';   /* Sign */
                /* Write it */
                for (j = i; !(flag & 2) && j < width; j++) {    /* Leading pads */
                        putc_bfd(&pb, pad);
                }
                do {                                    /* Body */
                        putc_bfd(&pb, (TCHAR)str[--i]);
                } while (i);
                while (j++ < width) {   /* Trailing pads */
                        putc_bfd(&pb, ' ');
                }
        }

        va_end(arp);

        return putc_flush(&pb);
}

#endif /* !FF_FS_READONLY */
#endif /* FF_USE_STRFUNC */



#if FF_CODE_PAGE == 0
/*-----------------------------------------------------------------------*/
/* API: Set Active Codepage for the Path Name                            */
/*-----------------------------------------------------------------------*/

FRESULT f_setcp (
        WORD cp         /* Value to be set as active code page */
)
{
        static const WORD       validcp[22] = {  437,   720,   737,   771,   775,   850,   852,   855,   857,   860,   861,   862,   863,   864,   865,   866,   869,   932,   936,   949,   950, 0};
        static const BYTE *const tables[22] = {Ct437, Ct720, Ct737, Ct771, Ct775, Ct850, Ct852, Ct855, Ct857, Ct860, Ct861, Ct862, Ct863, Ct864, Ct865, Ct866, Ct869, Dc932, Dc936, Dc949, Dc950, 0};
        UINT i;


        for (i = 0; validcp[i] != 0 && validcp[i] != cp; i++) ; /* Find the code page */
        if (validcp[i] != cp) return FR_INVALID_PARAMETER;              /* Not found? */

        CodePage = cp;
        if (cp >= 900) {        /* DBCS */
                ExCvt = 0;
                DbcTbl = tables[i];
        } else {                        /* SBCS */
                ExCvt = tables[i];
                DbcTbl = 0;
        }
        return FR_OK;
}
#endif  /* FF_CODE_PAGE == 0 */


```

## File: `src\ff.h` (5115 tokens)
```cpp
/*----------------------------------------------------------------------------/
/  FatFs - Generic FAT Filesystem module  R0.16                               /
/-----------------------------------------------------------------------------/
/
/ Copyright (C) 2025, ChaN, all right reserved.
/
/ FatFs module is an open source software. Redistribution and use of FatFs in
/ source and binary forms, with or without modification, are permitted provided
/ that the following condition is met:

/ 1. Redistributions of source code must retain the above copyright notice,
/    this condition and the following disclaimer.
/
/ This software is provided by the copyright holder and contributors "AS IS"
/ and any warranties related to this software are DISCLAIMED.
/ The copyright owner or contributors be NOT LIABLE for any damages caused
/ by use of this software.
/
/----------------------------------------------------------------------------*/


#ifndef FF_DEFINED
#define FF_DEFINED      80386   /* Revision ID */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(FFCONF_DEF)
#include "ffconf.h"             /* FatFs configuration options */
#endif
#if FF_DEFINED != FFCONF_DEF
#error Wrong configuration file (ffconf.h).
#endif


/* Integer types used for FatFs API */

#if defined(_WIN32)             /* Windows VC++ (for development only) */
#define FF_INTDEF 2
#include <windows.h>
typedef unsigned __int64 QWORD;
#include <float.h>
#define isnan(v) _isnan(v)
#define isinf(v) (!_finite(v))

#elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) || defined(__cplusplus)        /* C99 or later */
#define FF_INTDEF 2
#include <stdint.h>
typedef unsigned int    UINT;   /* int must be 16-bit or 32-bit */
typedef unsigned char   BYTE;   /* char must be 8-bit */
typedef uint16_t                WORD;   /* 16-bit unsigned */
typedef uint32_t                DWORD;  /* 32-bit unsigned */
typedef uint64_t                QWORD;  /* 64-bit unsigned */
typedef WORD                    WCHAR;  /* UTF-16 code unit */

#else   /* Earlier than C99 */
#define FF_INTDEF 1
typedef unsigned int    UINT;   /* int must be 16-bit or 32-bit */
typedef unsigned char   BYTE;   /* char must be 8-bit */
typedef unsigned short  WORD;   /* short must be 16-bit */
typedef unsigned long   DWORD;  /* long must be 32-bit */
typedef WORD                    WCHAR;  /* UTF-16 code unit */
#endif


/* Type of file size and LBA variables */

#if FF_FS_EXFAT
#if FF_INTDEF != 2
#error exFAT feature wants C99 or later
#endif
typedef QWORD FSIZE_t;
#if FF_LBA64
typedef QWORD LBA_t;
#else
typedef DWORD LBA_t;
#endif
#else
#if FF_LBA64
#error exFAT needs to be enabled when enable 64-bit LBA
#endif
typedef DWORD FSIZE_t;
typedef DWORD LBA_t;
#endif



/* Type of path name strings on FatFs API (TCHAR) */

#if FF_USE_LFN && FF_LFN_UNICODE == 1   /* Unicode in UTF-16 encoding */
typedef WCHAR TCHAR;
#define _T(x) L ## x
#define _TEXT(x) L ## x
#elif FF_USE_LFN && FF_LFN_UNICODE == 2 /* Unicode in UTF-8 encoding */
typedef char TCHAR;
#define _T(x) u8 ## x
#define _TEXT(x) u8 ## x
#elif FF_USE_LFN && FF_LFN_UNICODE == 3 /* Unicode in UTF-32 encoding */
typedef DWORD TCHAR;
#define _T(x) U ## x
#define _TEXT(x) U ## x
#elif FF_USE_LFN && (FF_LFN_UNICODE < 0 || FF_LFN_UNICODE > 3)
#error Wrong FF_LFN_UNICODE setting
#else                                                                   /* ANSI/OEM code in SBCS/DBCS */
typedef char TCHAR;
#define _T(x) x
#define _TEXT(x) x
#endif



/* Definitions of volume management */

#if FF_MULTI_PARTITION          /* Multiple partition configuration */
typedef struct {
        BYTE pd;        /* Associated physical drive */
        BYTE pt;        /* Associated partition (0:Auto detect, 1-4:Forced partition) */
} PARTITION;
extern PARTITION VolToPart[];   /* Volume to partition mapping table */
#endif

#if FF_STR_VOLUME_ID
#ifndef FF_VOLUME_STRS
extern const char* VolumeStr[FF_VOLUMES];       /* User defined volume ID table */
#endif
#endif


/* Current working directory structure (FFXCWDS) */

#if FF_FS_EXFAT && FF_FS_RPATH
#if FF_PATH_DEPTH < 1
#error FF_PATH_DEPTH must not be zero
#endif
typedef struct {
        DWORD   d_scl;          /* Directory start cluster (0:root dir) */
        DWORD   d_size;         /* Size of directory (b7-b0: cluster chain status) (invalid if d_scl == 0) */
        DWORD   nxt_ofs;        /* Offset of entry of next dir in this directory (invalid if last link) */
} FFXCWDL;
typedef struct {
        UINT    depth;          /* Current directory depth (0:root dir) */
        FFXCWDL tbl[FF_PATH_DEPTH + 1]; /* Directory chain of current working directory path */
} FFXCWDS;
#endif


/* Filesystem object structure (FATFS) */

typedef struct {
        BYTE    fs_type;        /* Filesystem type (0:not mounted) */
        BYTE    pdrv;           /* Physical drive that holds this volume */
        BYTE    ldrv;           /* Logical drive number (used only when FF_FS_REENTRANT) */
        BYTE    n_fats;         /* Number of FATs (1 or 2) */
        BYTE    wflag;          /* win[] status (b0:dirty) */
        BYTE    fsi_flag;       /* Allocation information control (b7:disabled, b0:dirty) */
        WORD    id;                     /* Volume mount ID */
        WORD    n_rootdir;      /* Number of root directory entries (FAT12/16) */
        WORD    csize;          /* Cluster size [sectors] */
#if FF_MAX_SS != FF_MIN_SS
        WORD    ssize;          /* Sector size (512, 1024, 2048 or 4096) */
#endif
#if FF_USE_LFN
        WCHAR*  lfnbuf;         /* Pointer to LFN working buffer */
#endif
#if !FF_FS_READONLY
        DWORD   last_clst;      /* Last allocated cluster (invalid if >=n_fatent) */
        DWORD   free_clst;      /* Number of free clusters (invalid if >=fs->n_fatent-2) */
#endif
#if FF_FS_RPATH
        DWORD   cdir;           /* Current directory start cluster (0:root) */
#endif
        DWORD   n_fatent;       /* Number of FAT entries (number of clusters + 2) */
        DWORD   fsize;          /* Number of sectors per FAT */
        LBA_t   winsect;        /* Current sector appearing in the win[] */
        LBA_t   volbase;        /* Volume base sector */
        LBA_t   fatbase;        /* FAT base sector */
        LBA_t   dirbase;        /* Root directory base sector (FAT12/16) or cluster (FAT32/exFAT) */
        LBA_t   database;       /* Data base sector */
#if FF_FS_EXFAT
        LBA_t   bitbase;        /* Allocation bitmap base sector */
        BYTE*   dirbuf;         /* Pointer to directory entry block buffer */
#if FF_FS_RPATH
        FFXCWDS xcwds;          /* Crrent working directory structure */
        FFXCWDS xcwds2;         /* Working buffer to follow the path */
#endif
#endif
        BYTE    win[FF_MAX_SS]; /* Disk access window for directory, FAT (and file data in tiny cfg) */
} FATFS;



/* Object ID and allocation information (FFOBJID) */

typedef struct {
        FATFS*  fs;                     /* Pointer to the volume holding this object */
        WORD    id;                     /* Volume mount ID when this object was opened */
        BYTE    attr;           /* Object attribute */
        BYTE    stat;           /* Object chain status (exFAT: b1-0: =0:not contiguous, =2:contiguous, =3:fragmented in this session, b2:sub-directory stretched) */
        DWORD   sclust;         /* Object data cluster (0:no data or root directory) */
        FSIZE_t objsize;        /* Object size (valid when sclust != 0) */
#if FF_FS_EXFAT
        DWORD   n_cont;         /* Size of first fragment - 1 (valid when stat == 3) */
        DWORD   n_frag;         /* Size of last fragment needs to be written to FAT (valid when not zero) */
        DWORD   c_scl;          /* Cluster of directory holding this object (valid when sclust != 0) */
        DWORD   c_size;         /* Size of directory holding this object (b7-b0: allocation status, valid when c_scl != 0) */
        DWORD   c_ofs;          /* Offset of entry in the holding directory */
#endif
#if FF_FS_LOCK
        UINT    lockid;         /* File lock ID origin from 1 (index of file semaphore table Files[]) */
#endif
} FFOBJID;



/* File object structure (FIL) */

typedef struct {
        FFOBJID obj;            /* Object identifier (must be the 1st member to detect invalid object pointer) */
        BYTE    flag;           /* File status flags */
        BYTE    err;            /* Abort flag (error code) */
        FSIZE_t fptr;           /* File read/write pointer (0 on open) */
        DWORD   clust;          /* Current cluster of fptr (invalid when fptr is 0) */
        LBA_t   sect;           /* Sector number appearing in buf[] (0:invalid) */
#if !FF_FS_READONLY
        LBA_t   dir_sect;       /* Sector number containing the directory entry (not used in exFAT) */
        BYTE*   dir_ptr;        /* Pointer to the directory entry in the win[] (not used in exFAT) */
#endif
#if FF_USE_FASTSEEK
        DWORD*  cltbl;          /* Pointer to the cluster link map table (nulled on open; set by application) */
#endif
#if !FF_FS_TINY
        BYTE    buf[FF_MAX_SS]; /* File private data read/write window */
#endif
} FIL;



/* Directory object structure (DIR) */

typedef struct {
        FFOBJID obj;            /* Object identifier (must be the 1st member to detect invalid object pointer) */
        DWORD   dptr;           /* Current read/write offset */
        DWORD   clust;          /* Current cluster */
        LBA_t   sect;           /* Current sector (0:no more item to read) */
        BYTE*   dir;            /* Pointer to the directory item in the win[] in filesystem object */
        BYTE    fn[12];         /* SFN (in/out) {body[0-7],ext[8-10],status[11]} */
#if FF_USE_LFN
        DWORD   blk_ofs;        /* Offset of current entry block being processed (0xFFFFFFFF:invalid) */
#endif
#if FF_USE_FIND
        const TCHAR *pat;       /* Pointer to the name matching pattern */
#endif
} FF_DIR;



/* File/directory information structure (FILINFO) */

typedef struct {
        FSIZE_t fsize;                  /* File size (invalid for directory) */
        WORD    fdate;                  /* Date of file modification or directory creation */
        WORD    ftime;                  /* Time of file modification or directory creation */
#if FF_FS_CRTIME
        WORD    crdate;                 /* Date of object createion */
        WORD    crtime;                 /* Time of object createion */
#endif
        BYTE    fattrib;                /* Object attribute */
#if FF_USE_LFN
        TCHAR   altname[FF_SFN_BUF + 1];/* Alternative object name */
        TCHAR   fname[FF_LFN_BUF + 1];  /* Primary object name */
#else
        TCHAR   fname[12 + 1];  /* Object name */
#endif
} FILINFO;



/* Format parameter structure (MKFS_PARM) used for f_mkfs() */

typedef struct {
        BYTE fmt;                       /* Format option (FM_FAT, FM_FAT32, FM_EXFAT and FM_SFD) */
        BYTE n_fat;                     /* Number of FATs */
        UINT align;                     /* Data area alignment (sector) */
        UINT n_root;            /* Number of root directory entries */
        DWORD au_size;          /* Cluster size (byte) */
} MKFS_PARM;



/* File function return code (FRESULT) */

typedef enum {
        FR_OK = 0,                              /* (0) Function succeeded */
        FR_DISK_ERR,                    /* (1) A hard error occurred in the low level disk I/O layer */
        FR_INT_ERR,                             /* (2) Assertion failed */
        FR_NOT_READY,                   /* (3) The physical drive does not work */
        FR_NO_FILE,                             /* (4) Could not find the file */
        FR_NO_PATH,                             /* (5) Could not find the path */
        FR_INVALID_NAME,                /* (6) The path name format is invalid */
        FR_DENIED,                              /* (7) Access denied due to a prohibited access or directory full */
        FR_EXIST,                               /* (8) Access denied due to a prohibited access */
        FR_INVALID_OBJECT,              /* (9) The file/directory object is invalid */
        FR_WRITE_PROTECTED,             /* (10) The physical drive is write protected */
        FR_INVALID_DRIVE,               /* (11) The logical drive number is invalid */
        FR_NOT_ENABLED,                 /* (12) The volume has no work area */
        FR_NO_FILESYSTEM,               /* (13) Could not find a valid FAT volume */
        FR_MKFS_ABORTED,                /* (14) The f_mkfs function aborted due to some problem */
        FR_TIMEOUT,                             /* (15) Could not take control of the volume within defined period */
        FR_LOCKED,                              /* (16) The operation is rejected according to the file sharing policy */
        FR_NOT_ENOUGH_CORE,             /* (17) LFN working buffer could not be allocated, given buffer size is insufficient or too deep path */
        FR_TOO_MANY_OPEN_FILES, /* (18) Number of open files > FF_FS_LOCK */
        FR_INVALID_PARAMETER    /* (19) Given parameter is invalid */
} FRESULT;




/*--------------------------------------------------------------*/
/* FatFs Module Application Interface                           */
/*--------------------------------------------------------------*/

FRESULT f_open (FIL* fp, const TCHAR* path, BYTE mode);                         /* Open or create a file */
FRESULT f_close (FIL* fp);                                                                                      /* Close an open file object */
FRESULT f_read (FIL* fp, void* buff, UINT btr, UINT* br);                       /* Read data from the file */
FRESULT f_write (FIL* fp, const void* buff, UINT btw, UINT* bw);        /* Write data to the file */
FRESULT f_lseek (FIL* fp, FSIZE_t ofs);                                                         /* Move file pointer of the file object */
FRESULT f_truncate (FIL* fp);                                                                           /* Truncate the file */
FRESULT f_sync (FIL* fp);                                                                                       /* Flush cached data of the writing file */
FRESULT f_opendir (FF_DIR* dp, const TCHAR* path);                                              /* Open a directory */
FRESULT f_closedir (FF_DIR* dp);                                                                                /* Close an open directory */
FRESULT f_readdir (FF_DIR* dp, FILINFO* fno);                                                   /* Read a directory item */
FRESULT f_findfirst (FF_DIR* dp, FILINFO* fno, const TCHAR* path, const TCHAR* pattern);        /* Find first file */
FRESULT f_findnext (FF_DIR* dp, FILINFO* fno);                                                    /* Find next file */
FRESULT f_mkdir (const TCHAR* path);                                                            /* Create a sub directory */
FRESULT f_unlink (const TCHAR* path);                                                           /* Delete an existing file or directory */
FRESULT f_rename (const TCHAR* path_old, const TCHAR* path_new);        /* Rename/Move a file or directory */
FRESULT f_stat (const TCHAR* path, FILINFO* fno);                                       /* Get file status */
FRESULT f_chmod (const TCHAR* path, BYTE attr, BYTE mask);                      /* Change attribute of a file/dir */
FRESULT f_utime (const TCHAR* path, const FILINFO* fno);                        /* Change timestamp of a file/dir */
FRESULT f_chdir (const TCHAR* path);                                                            /* Change current directory */
FRESULT f_chdrive (const TCHAR* path);                                                          /* Change current drive */
FRESULT f_getcwd (TCHAR* buff, UINT len);                                                       /* Get current directory */
FRESULT f_getfree (const TCHAR* path, DWORD* nclst, FATFS** fatfs);     /* Get number of free clusters on the drive */
FRESULT f_getlabel (const TCHAR* path, TCHAR* label, DWORD* vsn);       /* Get volume label */
FRESULT f_setlabel (const TCHAR* label);                                                        /* Set volume label */
FRESULT f_forward (FIL* fp, UINT(*func)(const BYTE*,UINT), UINT btf, UINT* bf); /* Forward data to the stream */
FRESULT f_expand (FIL* fp, FSIZE_t fsz, BYTE opt);                                      /* Allocate a contiguous block to the file */
FRESULT f_mount (FATFS* fs, const TCHAR* path, BYTE opt);                       /* Mount/Unmount a logical drive */
FRESULT f_mkfs (const TCHAR* path, const MKFS_PARM* opt, void* work, UINT len); /* Create a FAT volume */
FRESULT f_fdisk (BYTE pdrv, const LBA_t ptbl[], void* work);            /* Divide a physical drive into some partitions */
FRESULT f_setcp (WORD cp);                                                                                      /* Set current code page */
int f_putc (TCHAR c, FIL* fp);                                                                          /* Put a character to the file */
int f_puts (const TCHAR* str, FIL* cp);                                                         /* Put a string to the file */
int f_printf (FIL* fp, const TCHAR* str, ...);                                          /* Put a formatted string to the file */
TCHAR* f_gets (TCHAR* buff, int len, FIL* fp);                                          /* Get a string from the file */

/* Some API fucntions are implemented as macro */

#define f_eof(fp) ((int)((fp)->fptr == (fp)->obj.objsize))
#define f_error(fp) ((fp)->err)
#define f_tell(fp) ((fp)->fptr)
#define f_size(fp) ((fp)->obj.objsize)
#define f_rewind(fp) f_lseek((fp), 0)
#define f_rewinddir(dp) f_readdir((dp), 0)
#define f_rmdir(path) f_unlink(path)
#define f_unmount(path) f_mount(0, path, 0)




/*--------------------------------------------------------------*/
/* Additional Functions                                         */
/*--------------------------------------------------------------*/

/* RTC function (provided by user) */
#if !FF_FS_READONLY && !FF_FS_NORTC
DWORD get_fattime (void);       /* Get current time */
#endif


/* LFN support functions (defined in ffunicode.c) */

#if FF_USE_LFN >= 1
WCHAR ff_oem2uni (WCHAR oem, WORD cp);  /* OEM code to Unicode conversion */
WCHAR ff_uni2oem (DWORD uni, WORD cp);  /* Unicode to OEM code conversion */
DWORD ff_wtoupper (DWORD uni);                  /* Unicode upper-case conversion */
#endif


/* O/S dependent functions (samples available in ffsystem.c) */

#if FF_USE_LFN == 3             /* Dynamic memory allocation */
void* ff_memalloc (UINT msize);         /* Allocate memory block */
void ff_memfree (void* mblock);         /* Free memory block */
#endif
#if FF_FS_REENTRANT             /* Sync functions */
int ff_mutex_create (int vol);          /* Create a sync object */
void ff_mutex_delete (int vol);         /* Delete a sync object */
int ff_mutex_take (int vol);            /* Lock sync object */
void ff_mutex_give (int vol);           /* Unlock sync object */
#endif




/*--------------------------------------------------------------*/
/* Flags and Offset Address                                     */
/*--------------------------------------------------------------*/

/* File access mode and open method flags (3rd argument of f_open function) */
#define FA_READ                         0x01
#define FA_WRITE                        0x02
#define FA_OPEN_EXISTING        0x00
#define FA_CREATE_NEW           0x04
#define FA_CREATE_ALWAYS        0x08
#define FA_OPEN_ALWAYS          0x10
#define FA_OPEN_APPEND          0x30

/* Fast seek controls (2nd argument of f_lseek function) */
#define CREATE_LINKMAP  ((FSIZE_t)0 - 1)

/* Format options (2nd argument of f_mkfs function) */
#define FM_FAT          0x01
#define FM_FAT32        0x02
#define FM_EXFAT        0x04
#define FM_ANY          0x07
#define FM_SFD          0x08

/* Filesystem type (FATFS.fs_type) */
#define FS_FAT12        1
#define FS_FAT16        2
#define FS_FAT32        3
#define FS_EXFAT        4

/* File attribute bits for directory entry (FILINFO.fattrib) */
#define AM_RDO  0x01    /* Read only */
#define AM_HID  0x02    /* Hidden */
#define AM_SYS  0x04    /* System */
#define AM_DIR  0x10    /* Directory */
#define AM_ARC  0x20    /* Archive */


#ifdef __cplusplus
}
#endif

#endif /* FF_DEFINED */

```

## File: `src\ffconf.h` (4491 tokens)
```cpp
#include "sdkconfig.h"

/*---------------------------------------------------------------------------
  Fallback definitions for CONFIG variables that may not be present in
  sdkconfig when their 'depends on' conditions are not met, or when the
  user has not re-run menuconfig after adding new Kconfig options.
  These MUST match the defaults in Kconfig.projbuild.
  ---------------------------------------------------------------------------*/

/* Function Configurations */
#ifndef CONFIG_FATFS_FS_READONLY
#define CONFIG_FATFS_FS_READONLY 0
#endif
#ifndef CONFIG_FATFS_USE_FIND
#define CONFIG_FATFS_USE_FIND 0
#endif
#ifndef CONFIG_FATFS_USE_MKFS
#define CONFIG_FATFS_USE_MKFS 1
#endif
#ifndef CONFIG_FATFS_USE_FASTSEEK
#define CONFIG_FATFS_USE_FASTSEEK 0
#endif
#ifndef CONFIG_FATFS_USE_EXPAND
#define CONFIG_FATFS_USE_EXPAND 0
#endif
#ifndef CONFIG_FATFS_USE_CHMOD
#define CONFIG_FATFS_USE_CHMOD 1
#endif
#ifndef CONFIG_FATFS_USE_LABEL
#define CONFIG_FATFS_USE_LABEL 0
#endif
#ifndef CONFIG_FATFS_USE_FORWARD
#define CONFIG_FATFS_USE_FORWARD 0
#endif
#ifndef CONFIG_FATFS_PRINT_LLI
#define CONFIG_FATFS_PRINT_LLI 0
#endif
#ifndef CONFIG_FATFS_PRINT_FLOAT
#define CONFIG_FATFS_PRINT_FLOAT 0
#endif

/* Locale and Namespace Configurations */
#ifndef CONFIG_FATFS_CODEPAGE
#define CONFIG_FATFS_CODEPAGE 437
#endif
#ifndef CONFIG_FATFS_MAX_LFN
#define CONFIG_FATFS_MAX_LFN 255
#endif
#ifndef CONFIG_FATFS_LFN_BUF
#define CONFIG_FATFS_LFN_BUF 255
#endif
#ifndef CONFIG_FATFS_SFN_BUF
#define CONFIG_FATFS_SFN_BUF 12
#endif

/* Drive/Volume Configurations */
#ifndef CONFIG_FATFS_VOLUMES
#define CONFIG_FATFS_VOLUMES 2
#endif
#ifndef CONFIG_FATFS_STR_VOLUME_ID
#define CONFIG_FATFS_STR_VOLUME_ID 0
#endif
#ifndef CONFIG_FATFS_MULTI_PARTITION
#define CONFIG_FATFS_MULTI_PARTITION 0
#endif
#ifndef CONFIG_FATFS_LBA64
#define CONFIG_FATFS_LBA64 0
#endif
#ifndef CONFIG_FATFS_MIN_GPT
#define CONFIG_FATFS_MIN_GPT 0x10000000
#endif
#ifndef CONFIG_FATFS_USE_TRIM
#define CONFIG_FATFS_USE_TRIM 0
#endif

/* System Configurations */
#ifndef CONFIG_FATFS_FS_EXFAT
#define CONFIG_FATFS_FS_EXFAT 0
#endif
#ifndef CONFIG_FATFS_FS_NORTC
#define CONFIG_FATFS_FS_NORTC 0
#endif
#ifndef CONFIG_FATFS_PATH_DEPTH
#define CONFIG_FATFS_PATH_DEPTH 10
#endif
#ifndef CONFIG_FATFS_FS_CRTIME
#define CONFIG_FATFS_FS_CRTIME 0
#endif
#ifndef CONFIG_FATFS_FS_NOFSINFO
#define CONFIG_FATFS_FS_NOFSINFO 0
#endif
#ifndef CONFIG_FATFS_FS_LOCK
#define CONFIG_FATFS_FS_LOCK 0
#endif
#ifndef CONFIG_FATFS_TIMEOUT_MS
#define CONFIG_FATFS_TIMEOUT_MS 10000
#endif
#ifndef CONFIG_FATFS_PER_FILE_CACHE
#define CONFIG_FATFS_PER_FILE_CACHE 1
#endif

/*---------------------------------------------------------------------------/
/  FatFs Functional Configurations  (R0.16 adapted for ESP8266_RTOS_SDK)
/---------------------------------------------------------------------------*/

#define FFCONF_DEF      80386   /* Revision ID */

/*---------------------------------------------------------------------------/
/ Function Configurations
/---------------------------------------------------------------------------*/

#define FF_FS_READONLY  CONFIG_FATFS_FS_READONLY
/* This option switches read-only configuration. (0:Read/Write or 1:Read-only)
/  Read-only configuration removes writing API functions, f_write(), f_sync(),
/  f_unlink(), f_mkdir(), f_chmod(), f_rename(), f_truncate(), f_getfree()
/  and optional writing functions as well. */


#if defined(CONFIG_FATFS_MINIMIZE_1)
#define FF_FS_MINIMIZE  1
#elif defined(CONFIG_FATFS_MINIMIZE_2)
#define FF_FS_MINIMIZE  2
#elif defined(CONFIG_FATFS_MINIMIZE_3)
#define FF_FS_MINIMIZE  3
#else
#define FF_FS_MINIMIZE  0
#endif
/* This option defines minimization level to remove some basic API functions.
/
/   0: Basic functions are fully enabled.
/   1: f_stat(), f_getfree(), f_unlink(), f_mkdir(), f_truncate() and f_rename()
/      are removed.
/   2: f_opendir(), f_readdir() and f_closedir() are removed in addition to 1.
/   3: f_lseek() function is removed in addition to 2. */


#define FF_USE_FIND             CONFIG_FATFS_USE_FIND
/* This option switches filtered directory read functions, f_findfirst() and
/  f_findnext(). (0:Disable, 1:Enable 2:Enable with matching altname[] too) */


#define FF_USE_MKFS             CONFIG_FATFS_USE_MKFS
/* This option switches f_mkfs(). (0:Disable or 1:Enable) */


#define FF_USE_FASTSEEK         CONFIG_FATFS_USE_FASTSEEK
/* This option switches fast seek feature. (0:Disable or 1:Enable) */


#define FF_USE_EXPAND           CONFIG_FATFS_USE_EXPAND
/* This option switches f_expand(). (0:Disable or 1:Enable) */


#define FF_USE_CHMOD            CONFIG_FATFS_USE_CHMOD
/* This option switches attribute control API functions, f_chmod() and f_utime().
/  (0:Disable or 1:Enable) Also FF_FS_READONLY needs to be 0 to enable this option. */


#define FF_USE_LABEL            CONFIG_FATFS_USE_LABEL
/* This option switches volume label API functions, f_getlabel() and f_setlabel().
/  (0:Disable or 1:Enable) */


#define FF_USE_FORWARD          CONFIG_FATFS_USE_FORWARD
/* This option switches f_forward(). (0:Disable or 1:Enable) */


#if defined(CONFIG_FATFS_USE_STRFUNC_WITH_CRLF)
#define FF_USE_STRFUNC  2
#elif defined(CONFIG_FATFS_USE_STRFUNC_WITHOUT_CRLF)
#define FF_USE_STRFUNC  1
#else
#define FF_USE_STRFUNC  0
#endif
#define FF_PRINT_LLI    CONFIG_FATFS_PRINT_LLI
#define FF_PRINT_FLOAT  CONFIG_FATFS_PRINT_FLOAT

#if defined(CONFIG_FATFS_STRF_ENCODE_ANSI)
#define FF_STRF_ENCODE  0
#elif defined(CONFIG_FATFS_STRF_ENCODE_UTF16LE)
#define FF_STRF_ENCODE  1
#elif defined(CONFIG_FATFS_STRF_ENCODE_UTF16BE)
#define FF_STRF_ENCODE  2
#else
#define FF_STRF_ENCODE  3
#endif
/* FF_USE_STRFUNC switches string API functions, f_gets(), f_putc(), f_puts() and
/  f_printf().
/
/   0: Disable. FF_PRINT_LLI, FF_PRINT_FLOAT and FF_STRF_ENCODE have no effect.
/   1: Enable without LF-CRLF conversion.
/   2: Enable with LF-CRLF conversion.
/
/  FF_PRINT_LLI = 1 makes f_printf() support long long argument and FF_PRINT_FLOAT = 1/2
/  makes f_printf() support floating point argument. These features want C99 or later.
/  When FF_LFN_UNICODE >= 1 with LFN enabled, string API functions convert the character
/  encoding in it. FF_STRF_ENCODE selects assumption of character encoding ON THE FILE
/  to be read/written via those functions.
/
/   0: ANSI/OEM in current CP
/   1: Unicode in UTF-16LE
/   2: Unicode in UTF-16BE
/   3: Unicode in UTF-8
*/


/*---------------------------------------------------------------------------/
/ Locale and Namespace Configurations
/---------------------------------------------------------------------------*/

#define FF_CODE_PAGE    CONFIG_FATFS_CODEPAGE
/* This option specifies the OEM code page to be used on the target system.
/  Incorrect code page setting can cause a file open failure.
/
/   437 - U.S.
/   720 - Arabic
/   737 - Greek
/   771 - KBL
/   775 - Baltic
/   850 - Latin 1
/   852 - Latin 2
/   855 - Cyrillic
/   857 - Turkish
/   860 - Portuguese
/   861 - Icelandic
/   862 - Hebrew
/   863 - Canadian French
/   864 - Arabic
/   865 - Nordic
/   866 - Russian
/   869 - Greek 2
/   932 - Japanese (DBCS)
/   936 - Simplified Chinese (DBCS)
/   949 - Korean (DBCS)
/   950 - Traditional Chinese (DBCS)
/     0 - Include all code pages above and configured by f_setcp()
*/


#if defined(CONFIG_FATFS_LFN_STACK)
#define FF_USE_LFN    2
#elif defined(CONFIG_FATFS_LFN_HEAP)
#define FF_USE_LFN    3
#else /* CONFIG_FATFS_LFN_NONE */
#define FF_USE_LFN    0
#endif

#ifdef CONFIG_FATFS_MAX_LFN
#define FF_MAX_LFN    CONFIG_FATFS_MAX_LFN
#endif

/* The FF_USE_LFN switches the support for LFN (long file name).
/
/   0: Disable LFN. FF_MAX_LFN has no effect.
/   1: Enable LFN with static working buffer on the BSS. Always NOT thread-safe.
/   2: Enable LFN with dynamic working buffer on the STACK.
/   3: Enable LFN with dynamic working buffer on the HEAP.
/
/  To enable the LFN, ffunicode.c needs to be added to the project. The LFN feature
/  requiers certain internal working buffer occupies (FF_MAX_LFN + 1) * 2 bytes and
/  additional (FF_MAX_LFN + 44) / 15 * 32 bytes when exFAT is enabled.
/  The FF_MAX_LFN defines size of the working buffer in UTF-16 code unit and it can
/  be in range of 12 to 255. It is recommended to be set 255 to fully support the LFN
/  specification.
/  When use stack for the working buffer, take care on stack overflow. When use heap
/  memory for the working buffer, memory management functions, ff_memalloc() and
/  ff_memfree() exemplified in ffsystem.c, need to be added to the project. */


#if defined(CONFIG_FATFS_API_ENCODING_UTF_8)
#define FF_LFN_UNICODE      2
#elif defined(CONFIG_FATFS_API_ENCODING_UTF_16)
#define FF_LFN_UNICODE      1
#elif defined(CONFIG_FATFS_API_ENCODING_UTF_32)
#define FF_LFN_UNICODE      3
#else /* CONFIG_FATFS_API_ENCODING_ANSI_OEM */
#define FF_LFN_UNICODE      0
#endif
/* This option switches the character encoding on the API when LFN is enabled.
/
/   0: ANSI/OEM in current CP (TCHAR = char)
/   1: Unicode in UTF-16 (TCHAR = WCHAR)
/   2: Unicode in UTF-8 (TCHAR = char)
/   3: Unicode in UTF-32 (TCHAR = DWORD)
/
/  Also behavior of string I/O functions will be affected by this option.
/  When LFN is not enabled, this option has no effect. */


#define FF_LFN_BUF              CONFIG_FATFS_LFN_BUF
#define FF_SFN_BUF              CONFIG_FATFS_SFN_BUF
/* This set of options defines size of file name members in the FILINFO structure
/  which is used to read out directory items. These values should be suffcient for
/  the file names to read. The maximum possible length of the read file name depends
/  on character encoding. When LFN is not enabled, these options have no effect. */


#if defined(CONFIG_FATFS_FS_RPATH_2)
#define FF_FS_RPATH             2
#elif defined(CONFIG_FATFS_FS_RPATH_1)
#define FF_FS_RPATH             1
#else
#define FF_FS_RPATH             0
#endif
/* This option configures support for relative path feature.
/
/   0: Disable relative path and remove related API functions.
/   1: Enable relative path and dot names. f_chdir() and f_chdrive() are available.
/   2: f_getcwd() is available in addition to 1.
*/


#define FF_PATH_DEPTH   CONFIG_FATFS_PATH_DEPTH
/*  This option defines maximum depth of directory in the exFAT volume. It is NOT
/   relevant to FAT/FAT32 volume.
/   When FF_FS_EXFAT == 0 or FF_FS_RPATH == 0, this option has no effect.
*/



/*---------------------------------------------------------------------------/
/ Drive/Volume Configurations
/---------------------------------------------------------------------------*/

#define FF_VOLUMES              CONFIG_FATFS_VOLUMES
/* Number of volumes (logical drives) to be used. (1-10) */


#define FF_STR_VOLUME_ID        CONFIG_FATFS_STR_VOLUME_ID
#define FF_VOLUME_STRS          "RAM","NAND","CF","SD","SD2","USB","USB2","USB3"
/* FF_STR_VOLUME_ID switches support for volume ID in arbitrary strings.
/  When FF_STR_VOLUME_ID is set to 1 or 2, arbitrary strings can be used as drive
/  number in the path name. FF_VOLUME_STRS defines the volume ID strings for each
/  logical drive. Number of items must not be less than FF_VOLUMES. Valid
/  characters for the volume ID strings are A-Z, a-z and 0-9, however, they are
/  compared in case-insensitive. If FF_STR_VOLUME_ID >= 1 and FF_VOLUME_STRS is
/  not defined, a user defined volume string table is needed as:
/
/  const char* VolumeStr[FF_VOLUMES] = {"ram","flash","sd","usb",...
*/


#define FF_MULTI_PARTITION      CONFIG_FATFS_MULTI_PARTITION
/* This option switches support for multiple volumes on the physical drive.
/  By default (0), each logical drive number is bound to the same physical drive
/  number and only an FAT volume found on the physical drive will be mounted.
/  When this feature is enabled (1), each logical drive number can be bound to
/  arbitrary physical drive and partition listed in the VolToPart[]. Also f_fdisk()
/  will be available. */

/* SD card sector size */
#define FF_SS_SDCARD      512
/* wear_levelling library sector size */
#define FF_SS_WL          CONFIG_WL_SECTOR_SIZE

#define FF_MIN_SS     MIN(FF_SS_SDCARD, FF_SS_WL)
#define FF_MAX_SS     MAX(FF_SS_SDCARD, FF_SS_WL)
/* This set of options configures the range of sector size to be supported. (512,
/  1024, 2048 or 4096) Always set both 512 for most systems, generic memory card and
/  harddisk. But a larger value may be required for on-board flash memory and some
/  type of optical media. When FF_MAX_SS is larger than FF_MIN_SS, FatFs is configured
/  for variable sector size mode and disk_ioctl() function needs to implement
/  GET_SECTOR_SIZE command. */


#define FF_LBA64                CONFIG_FATFS_LBA64
/* This option switches support for 64-bit LBA. (0:Disable or 1:Enable)
/  To enable the 64-bit LBA, also exFAT needs to be enabled. (FF_FS_EXFAT == 1) */


#define FF_MIN_GPT              CONFIG_FATFS_MIN_GPT
/* Minimum number of sectors to switch GPT as partitioning format in f_mkfs() and
/  f_fdisk(). 2^32 sectors maximum. This option has no effect when FF_LBA64 == 0. */


#define FF_USE_TRIM             CONFIG_FATFS_USE_TRIM
/* This option switches support for ATA-TRIM. (0:Disable or 1:Enable)
/  To enable this feature, also CTRL_TRIM command should be implemented to
/  the disk_ioctl(). */



/*---------------------------------------------------------------------------/
/ System Configurations
/---------------------------------------------------------------------------*/

#define FF_FS_TINY              (!CONFIG_FATFS_PER_FILE_CACHE)
/* This option switches tiny buffer configuration. (0:Normal or 1:Tiny)
/  At the tiny configuration, size of file object (FIL) is reduced FF_MAX_SS bytes.
/  Instead of private sector buffer eliminated from the file object, common sector
/  buffer in the filesystem object (FATFS) is used for the file data transfer. */


#define FF_FS_EXFAT             CONFIG_FATFS_FS_EXFAT
/* This option switches support for exFAT filesystem. (0:Disable or 1:Enable)
/  To enable exFAT, also LFN needs to be enabled. (FF_USE_LFN >= 1)
/  Note that enabling exFAT discards ANSI C (C89) compatibility. */


#define FF_FS_NORTC             CONFIG_FATFS_FS_NORTC
#ifdef CONFIG_FATFS_NORTC_MON
#define FF_NORTC_MON    CONFIG_FATFS_NORTC_MON
#else
#define FF_NORTC_MON    1
#endif
#ifdef CONFIG_FATFS_NORTC_MDAY
#define FF_NORTC_MDAY   CONFIG_FATFS_NORTC_MDAY
#else
#define FF_NORTC_MDAY   1
#endif
#ifdef CONFIG_FATFS_NORTC_YEAR
#define FF_NORTC_YEAR   CONFIG_FATFS_NORTC_YEAR
#else
#define FF_NORTC_YEAR   2025
#endif
/* The option FF_FS_NORTC switches timestamp feature. If the system does not have
/  an RTC or valid timestamp is not needed, set FF_FS_NORTC = 1 to disable the
/  timestamp feature. Every object modified by FatFs will have a fixed timestamp
/  defined by FF_NORTC_MON, FF_NORTC_MDAY and FF_NORTC_YEAR in local time.
/  To enable timestamp function (FF_FS_NORTC = 0), get_fattime() need to be added
/  to the project to read current time form real-time clock. FF_NORTC_MON,
/  FF_NORTC_MDAY and FF_NORTC_YEAR have no effect.
/  These options have no effect in read-only configuration (FF_FS_READONLY = 1). */


#define FF_FS_CRTIME    CONFIG_FATFS_FS_CRTIME
/* This option enables(1)/disables(0) the timestamp of the file created. When
/  set 1, the file created time is available in FILINFO structure. */


#define FF_FS_NOFSINFO  CONFIG_FATFS_FS_NOFSINFO
/* If you need to know the correct free space on the FAT32 volume, set bit 0 of
/  this option, and f_getfree() on the first time after volume mount will force
/  a full FAT scan. Bit 1 controls the use of last allocated cluster number.
/
/  bit0=0: Use free cluster count in the FSINFO if available.
/  bit0=1: Do not trust free cluster count in the FSINFO.
/  bit1=0: Use last allocated cluster number in the FSINFO if available.
/  bit1=1: Do not trust last allocated cluster number in the FSINFO.
*/


#define FF_FS_LOCK              CONFIG_FATFS_FS_LOCK
/* The option FF_FS_LOCK switches file lock function to control duplicated file open
/  and illegal operation to open objects. This option must be 0 when FF_FS_READONLY
/  is 1.
/
/  0:  Disable file lock function. To avoid volume corruption, application program
/      should avoid illegal open, remove and rename to the open objects.
/  >0: Enable file lock function. The value defines how many files/sub-directories
/      can be opened simultaneously under file lock control. Note that the file
/      lock control is independent of re-entrancy. */


#define FF_FS_REENTRANT 1
#define FF_FS_TIMEOUT   (CONFIG_FATFS_TIMEOUT_MS / portTICK_PERIOD_MS)
/* The option FF_FS_REENTRANT switches the re-entrancy (thread safe) of the FatFs
/  module itself. Note that regardless of this option, file access to different
/  volume is always re-entrant and volume control functions, f_mount(), f_mkfs()
/  and f_fdisk(), are always not re-entrant. Only file/directory access to
/  the same volume is under control of this feature.
/
/   0: Disable re-entrancy. FF_FS_TIMEOUT have no effect.
/   1: Enable re-entrancy. Also user provided synchronization handlers,
/      ff_mutex_create(), ff_mutex_delete(), ff_mutex_take() and ff_mutex_give(),
/      must be added to the project. Samples are available in ffsystem.c.
/
/  The FF_FS_TIMEOUT defines timeout period in unit of O/S time tick.
*/

#include <sys/param.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

/* Some memory allocation functions are declared here in addition to ff.h, so that
   they can be used also by external code when LFN feature is disabled.
 */
void* ff_memalloc (unsigned msize);
void ff_memfree(void*);


/*--- End of configuration options ---*/

/* Redefine names of disk IO functions to prevent name collisions */
#define disk_initialize     ff_disk_initialize
#define disk_status         ff_disk_status
#define disk_read           ff_disk_read
#define disk_write          ff_disk_write
#define disk_ioctl          ff_disk_ioctl

```

## File: `src\ffsystem.c` (1115 tokens)
```c
/*------------------------------------------------------------------------*/
/* OS Dependent Functions for FatFs  (R0.16, FreeRTOS/ESP8266_RTOS_SDK)  */
/* (C)ChaN, 2025                                                          */
/* ESP-IDF port Copyright 2016-2025 Espressif Systems (Shanghai) PTE LTD  */
/*------------------------------------------------------------------------*/

#include <string.h>
#include <stdlib.h>
#include "ff.h"

#ifdef CONFIG_FATFS_ALLOC_EXTRAM_FIRST
#include "esp_heap_caps.h"
#endif


/*------------------------------------------------------------------------*/
/* Allocate a memory block                                                 */
/*------------------------------------------------------------------------*/

void* ff_memalloc (    /* Returns pointer to the allocated memory block (null on not enough core) */
    unsigned msize     /* Number of bytes to allocate */
)
{
#ifdef CONFIG_FATFS_ALLOC_EXTRAM_FIRST
    return heap_caps_malloc_prefer(msize, 2, MALLOC_CAP_DEFAULT | MALLOC_CAP_SPIRAM,
                                            MALLOC_CAP_DEFAULT | MALLOC_CAP_INTERNAL);
#else
    return malloc(msize);
#endif
}


/*------------------------------------------------------------------------*/
/* Free a memory block                                                    */
/*------------------------------------------------------------------------*/

void ff_memfree (
    void* mblock    /* Pointer to the memory block to free (nothing to do for null) */
)
{
    free(mblock);   /* Free the memory block with POSIX API */
}



#if FF_FS_REENTRANT    /* Mutual exclusion */

/*------------------------------------------------------------------------*/
/* Volume mutex table — one FreeRTOS mutex per logical drive              */
/*------------------------------------------------------------------------*/

static SemaphoreHandle_t s_mutexes[FF_VOLUMES] = { NULL };


/*------------------------------------------------------------------------*/
/* Create a Synchronization Object                                        */
/*------------------------------------------------------------------------*/
/* This function is called in f_mount() function to create a new
/  synchronization object for the volume, such as semaphore and mutex.
/  When a 0 is returned, the f_mount() function fails with FR_INT_ERR.
*/


int ff_mutex_create (   /* 1:Function succeeded, 0:Could not create the sync object */
    int vol              /* Corresponding volume (logical drive number) */
)
{
    if (vol < 0 || vol >= FF_VOLUMES) return 0;
    s_mutexes[vol] = xSemaphoreCreateMutex();
    return (s_mutexes[vol] != NULL) ? 1 : 0;
}


/*------------------------------------------------------------------------*/
/* Delete a Synchronization Object                                        */
/*------------------------------------------------------------------------*/
/* This function is called in f_mount() function to delete a synchronization
/  object that created with ff_mutex_create() function.
*/

void ff_mutex_delete (
    int vol              /* Volume number tied to the logical drive to be deleted */
)
{
    if (vol < 0 || vol >= FF_VOLUMES) return;
    if (s_mutexes[vol] == NULL) return;
    vSemaphoreDelete(s_mutexes[vol]);
    s_mutexes[vol] = NULL;
}


/*------------------------------------------------------------------------*/
/* Request Grant to Access the Volume                                     */
/*------------------------------------------------------------------------*/
/* This function is called on entering file functions to lock the volume.
/  When a 0 is returned, the file function fails with FR_TIMEOUT.
*/

int ff_mutex_take (     /* 1:Got a grant to access the volume, 0:Could not get a grant */
    int vol              /* Volume number to wait */
)
{
    if (vol < 0 || vol >= FF_VOLUMES) return 0;
    return (xSemaphoreTake(s_mutexes[vol], FF_FS_TIMEOUT) == pdTRUE) ? 1 : 0;
}


/*------------------------------------------------------------------------*/
/* Release Grant to Access the Volume                                     */
/*------------------------------------------------------------------------*/
/* This function is called on leaving file functions to unlock the volume.
*/

void ff_mutex_give (
    int vol              /* Volume number to be signaled */
)
{
    if (vol < 0 || vol >= FF_VOLUMES) return;
    xSemaphoreGive(s_mutexes[vol]);
}

#endif /* FF_FS_REENTRANT */

```

## File: `src\ffunicode.c` (493748 tokens)
```c
/*------------------------------------------------------------------------*/
/* Unicode Handling Functions for FatFs R0.13 and Later                   */
/*------------------------------------------------------------------------*/
/* This module will occupy a huge memory in the .rodata section when the  */
/* FatFs is configured for LFN with DBCS. If the system has a Unicode     */
/* library for the code conversion, this module should be modified to use */
/* it to avoid silly memory consumption.                                  */
/*------------------------------------------------------------------------*/
/*
/ Copyright (C) 2022, ChaN, all right reserved.
/
/ FatFs module is an open source software. Redistribution and use of FatFs in
/ source and binary forms, with or without modification, are permitted provided
/ that the following condition is met:
/
/ 1. Redistributions of source code must retain the above copyright notice,
/    this condition and the following disclaimer.
/
/ This software is provided by the copyright holder and contributors "AS IS"
/ and any warranties related to this software are DISCLAIMED.
/ The copyright owner or contributors be NOT LIABLE for any damages caused
/ by use of this software.
*/


#include "ff.h"

#if FF_USE_LFN != 0	/* This module will be blanked if in non-LFN configuration */

#define MERGE2(a, b) a ## b
#define CVTBL(tbl, cp) MERGE2(tbl, cp)


/*------------------------------------------------------------------------*/
/* Code Conversion Tables                                                 */
/*------------------------------------------------------------------------*/




/*------------------------------------------------------------------------*/
/* OEM <==> Unicode Conversions for Static Code Page Configuration with   */
/* SBCS Fixed Code Page                                                   */
/*------------------------------------------------------------------------*/

#if FF_CODE_PAGE != 0 && FF_CODE_PAGE < 900
WCHAR ff_uni2oem (	/* Returns OEM code character, zero on error */
	DWORD	uni,	/* UTF-16 encoded character to be converted */
	WORD	cp		/* Code page for the conversion */
)
{
	WCHAR c = 0;
	const WCHAR* p = CVTBL(uc, FF_CODE_PAGE);


	if (uni < 0x80) {	/* ASCII? */
		c = (WCHAR)uni;

	} else {			/* Non-ASCII */
		if (uni < 0x10000 && cp == FF_CODE_PAGE) {	/* Is it in BMP and valid code page? */
			for (c = 0; c < 0x80 && uni != p[c]; c++) ;
			c = (c + 0x80) & 0xFF;
		}
	}

	return c;
}

WCHAR ff_oem2uni (	/* Returns Unicode character in UTF-16, zero on error */
	WCHAR	oem,	/* OEM code to be converted */
	WORD	cp		/* Code page for the conversion */
)
{
	WCHAR c = 0;
	const WCHAR* p = CVTBL(uc, FF_CODE_PAGE);


	if (oem < 0x80) {	/* ASCII? */
		c = oem;

	} else {			/* Extended char */
		if (cp == FF_CODE_PAGE) {	/* Is it a valid code page? */
			if (oem < 0x100) c = p[oem - 0x80];
		}
	}

	return c;
}

#endif



/*------------------------------------------------------------------------*/
/* OEM <==> Unicode Conversions for Static Code Page Configuration with   */
/* DBCS Fixed Code Page                                                   */
/*------------------------------------------------------------------------*/

#if FF_CODE_PAGE >= 900
WCHAR ff_uni2oem (	/* Returns OEM code character, zero on error */
	DWORD	uni,	/* UTF-16 encoded character to be converted */
	WORD	cp		/* Code page for the conversion */
)
{
	const WCHAR* p;
	WCHAR c = 0, uc;
	UINT i = 0, n, li, hi;


	if (uni < 0x80) {	/* ASCII? */
		c = (WCHAR)uni;

	} else {			/* Non-ASCII */
		if (uni < 0x10000 && cp == FF_CODE_PAGE) {	/* Is it in BMP and valid code page? */
			uc = (WCHAR)uni;
			p = CVTBL(uni2oem, FF_CODE_PAGE);
			hi = sizeof CVTBL(uni2oem, FF_CODE_PAGE) / 4 - 1;
			li = 0;
			for (n = 16; n; n--) {
				i = li + (hi - li) / 2;
				if (uc == p[i * 2]) break;
				if (uc > p[i * 2]) {
					li = i;
				} else {
					hi = i;
				}
			}
			if (n != 0) c = p[i * 2 + 1];
		}
	}

	return c;
}


WCHAR ff_oem2uni (	/* Returns Unicode character in UTF-16, zero on error */
	WCHAR	oem,	/* OEM code to be converted */
	WORD	cp		/* Code page for the conversion */
)
{
	const WCHAR* p;
	WCHAR c = 0;
	UINT i = 0, n, li, hi;


	if (oem < 0x80) {	/* ASCII? */
		c = oem;

	} else {			/* Extended char */
		if (cp == FF_CODE_PAGE) {	/* Is it valid code page? */
			p = CVTBL(oem2uni, FF_CODE_PAGE);
			hi = sizeof CVTBL(oem2uni, FF_CODE_PAGE) / 4 - 1;
			li = 0;
			for (n = 16; n; n--) {
				i = li + (hi - li) / 2;
				if (oem == p[i * 2]) break;
				if (oem > p[i * 2]) {
					li = i;
				} else {
					hi = i;
				}
			}
			if (n != 0) c = p[i * 2 + 1];
		}
	}

	return c;
}
#endif



/*------------------------------------------------------------------------*/
/* OEM <==> Unicode Conversions for Dynamic Code Page Configuration       */
/*------------------------------------------------------------------------*/

#if FF_CODE_PAGE == 0

static const WORD cp_code[]          = {  437,   720,   737,   771,   775,   850,   852,   855,   857,   860,   861,   862,   863,   864,   865,   866,   869, 0};
static const WCHAR* const cp_table[] = {uc437, uc720, uc737, uc771, uc775, uc850, uc852, uc855, uc857, uc860, uc861, uc862, uc863, uc864, uc865, uc866, uc869, 0};


WCHAR ff_uni2oem (	/* Returns OEM code character, zero on error */
	DWORD	uni,	/* UTF-16 encoded character to be converted */
	WORD	cp		/* Code page for the conversion */
)
{
	const WCHAR* p;
	WCHAR c = 0, uc;
	UINT i, n, li, hi;


	if (uni < 0x80) {	/* ASCII? */
		c = (WCHAR)uni;

	} else {			/* Non-ASCII */
		if (uni < 0x10000) { /* Is it in BMP? */
			uc = (WCHAR)uni;
			p = 0;
			if (cp < 900) {	/* SBCS */
				for (i = 0; cp_code[i] != 0 && cp_code[i] != cp; i++) ;		/* Get conversion table */
				p = cp_table[i];
				if (p) {	/* Is it valid code page ? */
					for (c = 0; c < 0x80 && uc != p[c]; c++) ;	/* Find OEM code in the table */
					c = (c + 0x80) & 0xFF;
				}
			} else {	/* DBCS */
				switch (cp) {	/* Get conversion table */
				case 932 : p = uni2oem932; hi = sizeof uni2oem932 / 4 - 1; break;
				case 936 : p = uni2oem936; hi = sizeof uni2oem936 / 4 - 1; break;
				case 949 : p = uni2oem949; hi = sizeof uni2oem949 / 4 - 1; break;
				case 950 : p = uni2oem950; hi = sizeof uni2oem950 / 4 - 1; break;
				}
				if (p) {	/* Is it valid code page? */
					li = 0;
					for (n = 16; n; n--) {	/* Find OEM code */
						i = li + (hi - li) / 2;
						if (uc == p[i * 2]) break;
						if (uc > p[i * 2]) {
							li = i;
						} else {
							hi = i;
						}
					}
					if (n != 0) c = p[i * 2 + 1];
				}
			}
		}
	}

	return c;
}


WCHAR ff_oem2uni (	/* Returns Unicode character in UTF-16, zero on error */
	WCHAR	oem,	/* OEM code to be converted (DBC if >=0x100) */
	WORD	cp		/* Code page for the conversion */
)
{
	const WCHAR* p;
	WCHAR c = 0;
	UINT i, n, li, hi;


	if (oem < 0x80) {	/* ASCII? */
		c = oem;

	} else {			/* Extended char */
		p = 0;
		if (cp < 900) {	/* SBCS */
			for (i = 0; cp_code[i] != 0 && cp_code[i] != cp; i++) ;		/* Get table */
			p = cp_table[i];
			if (p) {	/* Is it a valid CP ? */
				if (oem < 0x100) c = p[oem - 0x80];
			}
		} else {	/* DBCS */
			switch (cp) {
			case 932 : p = oem2uni932; hi = sizeof oem2uni932 / 4 - 1; break;
			case 936 : p = oem2uni936; hi = sizeof oem2uni936 / 4 - 1; break;
			case 949 : p = oem2uni949; hi = sizeof oem2uni949 / 4 - 1; break;
			case 950 : p = oem2uni950; hi = sizeof oem2uni950 / 4 - 1; break;
			}
			if (p) {
				li = 0;
				for (n = 16; n; n--) {
					i = li + (hi - li) / 2;
					if (oem == p[i * 2]) break;
					if (oem > p[i * 2]) {
						li = i;
					} else {
						hi = i;
					}
				}
				if (n != 0) c = p[i * 2 + 1];
			}
		}
	}

	return c;
}
#endif



/*------------------------------------------------------------------------*/
/* Unicode Up-case Conversion                                             */
/*------------------------------------------------------------------------*/

DWORD ff_wtoupper (	/* Returns up-converted code point */
	DWORD uni		/* Unicode code point to be up-converted */
)
{
	const WORD* p;
	WORD uc, bc, nc, cmd;
	static const WORD cvt1[] = {	/* Compressed up conversion table for U+0000 - U+0FFF */
		/* Basic Latin */
		0x0061,0x031A,
		/* Latin-1 Supplement */
		0x00E0,0x0317,
		0x00F8,0x0307,
		0x00FF,0x0001,0x0178,
		/* Latin Extended-A */
		0x0100,0x0130,
		0x0132,0x0106,
		0x0139,0x0110,
		0x014A,0x012E,
		0x0179,0x0106,
		/* Latin Extended-B */
		0x0180,0x004D,0x0243,0x0181,0x0182,0x0182,0x0184,0x0184,0x0186,0x0187,0x0187,0x0189,0x018A,0x018B,0x018B,0x018D,0x018E,0x018F,0x0190,0x0191,0x0191,0x0193,0x0194,0x01F6,0x0196,0x0197,0x0198,0x0198,0x023D,0x019B,0x019C,0x019D,0x0220,0x019F,0x01A0,0x01A0,0x01A2,0x01A2,0x01A4,0x01A4,0x01A6,0x01A7,0x01A7,0x01A9,0x01AA,0x01AB,0x01AC,0x01AC,0x01AE,0x01AF,0x01AF,0x01B1,0x01B2,0x01B3,0x01B3,0x01B5,0x01B5,0x01B7,0x01B8,0x01B8,0x01BA,0x01BB,0x01BC,0x01BC,0x01BE,0x01F7,0x01C0,0x01C1,0x01C2,0x01C3,0x01C4,0x01C5,0x01C4,0x01C7,0x01C8,0x01C7,0x01CA,0x01CB,0x01CA,
		0x01CD,0x0110,
		0x01DD,0x0001,0x018E,
		0x01DE,0x0112,
		0x01F3,0x0003,0x01F1,0x01F4,0x01F4,
		0x01F8,0x0128,
		0x0222,0x0112,
		0x023A,0x0009,0x2C65,0x023B,0x023B,0x023D,0x2C66,0x023F,0x0240,0x0241,0x0241,
		0x0246,0x010A,
		/* IPA Extensions */
		0x0253,0x0040,0x0181,0x0186,0x0255,0x0189,0x018A,0x0258,0x018F,0x025A,0x0190,0x025C,0x025D,0x025E,0x025F,0x0193,0x0261,0x0262,0x0194,0x0264,0x0265,0x0266,0x0267,0x0197,0x0196,0x026A,0x2C62,0x026C,0x026D,0x026E,0x019C,0x0270,0x0271,0x019D,0x0273,0x0274,0x019F,0x0276,0x0277,0x0278,0x0279,0x027A,0x027B,0x027C,0x2C64,0x027E,0x027F,0x01A6,0x0281,0x0282,0x01A9,0x0284,0x0285,0x0286,0x0287,0x01AE,0x0244,0x01B1,0x01B2,0x0245,0x028D,0x028E,0x028F,0x0290,0x0291,0x01B7,
		/* Greek, Coptic */
		0x037B,0x0003,0x03FD,0x03FE,0x03FF,
		0x03AC,0x0004,0x0386,0x0388,0x0389,0x038A,
		0x03B1,0x0311,
		0x03C2,0x0002,0x03A3,0x03A3,
		0x03C4,0x0308,
		0x03CC,0x0003,0x038C,0x038E,0x038F,
		0x03D8,0x0118,
		0x03F2,0x000A,0x03F9,0x03F3,0x03F4,0x03F5,0x03F6,0x03F7,0x03F7,0x03F9,0x03FA,0x03FA,
		/* Cyrillic */
		0x0430,0x0320,
		0x0450,0x0710,
		0x0460,0x0122,
		0x048A,0x0136,
		0x04C1,0x010E,
		0x04CF,0x0001,0x04C0,
		0x04D0,0x0144,
		/* Armenian */
		0x0561,0x0426,

		0x0000	/* EOT */
	};
	static const WORD cvt2[] = {	/* Compressed up conversion table for U+1000 - U+FFFF */
		/* Phonetic Extensions */
		0x1D7D,0x0001,0x2C63,
		/* Latin Extended Additional */
		0x1E00,0x0196,
		0x1EA0,0x015A,
		/* Greek Extended */
		0x1F00,0x0608,
		0x1F10,0x0606,
		0x1F20,0x0608,
		0x1F30,0x0608,
		0x1F40,0x0606,
		0x1F51,0x0007,0x1F59,0x1F52,0x1F5B,0x1F54,0x1F5D,0x1F56,0x1F5F,
		0x1F60,0x0608,
		0x1F70,0x000E,0x1FBA,0x1FBB,0x1FC8,0x1FC9,0x1FCA,0x1FCB,0x1FDA,0x1FDB,0x1FF8,0x1FF9,0x1FEA,0x1FEB,0x1FFA,0x1FFB,
		0x1F80,0x0608,
		0x1F90,0x0608,
		0x1FA0,0x0608,
		0x1FB0,0x0004,0x1FB8,0x1FB9,0x1FB2,0x1FBC,
		0x1FCC,0x0001,0x1FC3,
		0x1FD0,0x0602,
		0x1FE0,0x0602,
		0x1FE5,0x0001,0x1FEC,
		0x1FF3,0x0001,0x1FFC,
		/* Letterlike Symbols */
		0x214E,0x0001,0x2132,
		/* Number forms */
		0x2170,0x0210,
		0x2184,0x0001,0x2183,
		/* Enclosed Alphanumerics */
		0x24D0,0x051A,
		0x2C30,0x042F,
		/* Latin Extended-C */
		0x2C60,0x0102,
		0x2C67,0x0106, 0x2C75,0x0102,
		/* Coptic */
		0x2C80,0x0164,
		/* Georgian Supplement */
		0x2D00,0x0826,
		/* Full-width */
		0xFF41,0x031A,

		0x0000	/* EOT */
	};


	if (uni < 0x10000) {	/* Is it in BMP? */
		uc = (WORD)uni;
		p = uc < 0x1000 ? cvt1 : cvt2;
		for (;;) {
			bc = *p++;								/* Get the block base */
			if (bc == 0 || uc < bc) break;			/* Not matched? */
			nc = *p++; cmd = nc >> 8; nc &= 0xFF;	/* Get processing command and block size */
			if (uc < bc + nc) {	/* In the block? */
				switch (cmd) {
				case 0:	uc = p[uc - bc]; break;		/* Table conversion */
				case 1:	uc -= (uc - bc) & 1; break;	/* Case pairs */
				case 2: uc -= 16; break;			/* Shift -16 */
				case 3:	uc -= 32; break;			/* Shift -32 */
				case 4:	uc -= 48; break;			/* Shift -48 */
				case 5:	uc -= 26; break;			/* Shift -26 */
				case 6:	uc += 8; break;				/* Shift +8 */
				case 7: uc -= 80; break;			/* Shift -80 */
				case 8:	uc -= 0x1C60; break;		/* Shift -0x1C60 */
				}
				break;
			}
			if (cmd == 0) p += nc;	/* Skip table if needed */
		}
		uni = uc;
	}

	return uni;
}


#endif /* #if FF_USE_LFN != 0 */

```

## File: `vfs\esp_vfs_fat.h` (2595 tokens)
```cpp
// Copyright 2015-2016 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once
#include <stddef.h>
#include "esp_err.h"
#include "driver/gpio.h"
#include "driver/sdmmc_types.h"
#include "driver/sdspi_host.h"
#include "ff.h"
#include "wear_levelling.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Register FATFS with VFS component
 *
 * This function registers given FAT drive in VFS, at the specified base path.
 * If only one drive is used, fat_drive argument can be an empty string.
 * Refer to FATFS library documentation on how to specify FAT drive.
 * This function also allocates FATFS structure which should be used for f_mount
 * call.
 *
 * @note This function doesn't mount the drive into FATFS, it just connects
 *       POSIX and C standard library IO function with FATFS. You need to mount
 *       desired drive into FATFS separately.
 *
 * @param base_path  path prefix where FATFS should be registered
 * @param fat_drive  FATFS drive specification; if only one drive is used, can be an empty string
 * @param max_files  maximum number of files which can be open at the same time
 * @param[out] out_fs  pointer to FATFS structure which can be used for FATFS f_mount call is returned via this argument.
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_register was already called
 *      - ESP_ERR_NO_MEM if not enough memory or too many VFSes already registered
 */
esp_err_t esp_vfs_fat_register(const char* base_path, const char* fat_drive,
        size_t max_files, FATFS** out_fs);

/**
 * @brief Un-register FATFS from VFS
 *
 * @note FATFS structure returned by esp_vfs_fat_register is destroyed after
 *       this call. Make sure to call f_mount function to unmount it before
 *       calling esp_vfs_fat_unregister_ctx.
 *       Difference between this function and the one above is that this one
 *       will release the correct drive, while the one above will release
 *       the last registered one
 *
 * @param base_path     path prefix where FATFS is registered. This is the same
 *                      used when esp_vfs_fat_register was called
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_INVALID_STATE if FATFS is not registered in VFS
 */
esp_err_t esp_vfs_fat_unregister_path(const char* base_path);


/**
 * @brief Configuration arguments for esp_vfs_fat_sdmmc_mount and esp_vfs_fat_spiflash_mount functions
 */
typedef struct {
    /**
     * If FAT partition can not be mounted, and this parameter is true,
     * create partition table and format the filesystem.
     */
    bool format_if_mount_failed;
    int max_files;                  ///< Max number of open files
    /**
     * If format_if_mount_failed is set, and mount fails, format the card
     * with given allocation unit size. Must be a power of 2, between sector
     * size and 128 * sector size.
     * For SD cards, sector size is always 512 bytes. For wear_levelling,
     * sector size is determined by CONFIG_WL_SECTOR_SIZE option.
     *
     * Using larger allocation unit size will result in higher read/write
     * performance and higher overhead when storing small files.
     *
     * Setting this field to 0 will result in allocation unit set to the
     * sector size.
     */
    size_t allocation_unit_size;
} esp_vfs_fat_mount_config_t;

// Compatibility definition
typedef esp_vfs_fat_mount_config_t esp_vfs_fat_sdmmc_mount_config_t;

/**
 * @brief Convenience function to get FAT filesystem on SD card registered in VFS
 *
 * This is an all-in-one function which does the following:
 * - initializes SDMMC driver or SPI driver with configuration in host_config
 * - initializes SD card with configuration in slot_config
 * - mounts FAT partition on SD card using FATFS library, with configuration in mount_config
 * - registers FATFS library with VFS, with prefix given by base_prefix variable
 *
 * This function is intended to make example code more compact.
 * For real world applications, developers should implement the logic of
 * probing SD card, locating and mounting partition, and registering FATFS in VFS,
 * with proper error checking and handling of exceptional conditions.
 *
 * @param base_path     path where partition should be registered (e.g. "/sdcard")
 * @param host_config   Pointer to structure describing SDMMC host. When using
 *                      SDMMC peripheral, this structure can be initialized using
 *                      SDMMC_HOST_DEFAULT() macro. When using SPI peripheral,
 *                      this structure can be initialized using SDSPI_HOST_DEFAULT()
 *                      macro.
 * @param slot_config   Pointer to structure with slot configuration.
 *                      For SDMMC peripheral, pass a pointer to sdmmc_slot_config_t
 *                      structure initialized using SDMMC_SLOT_CONFIG_DEFAULT.
 *                      For SPI peripheral, pass a pointer to sdspi_slot_config_t
 *                      structure initialized using SDSPI_SLOT_CONFIG_DEFAULT.
 * @param mount_config  pointer to structure with extra parameters for mounting FATFS
 * @param[out] out_card  if not NULL, pointer to the card information structure will be returned via this argument
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_sdmmc_mount was already called
 *      - ESP_ERR_NO_MEM if memory can not be allocated
 *      - ESP_FAIL if partition can not be mounted
 *      - other error codes from SDMMC or SPI drivers, SDMMC protocol, or FATFS drivers
 */
esp_err_t esp_vfs_fat_sdmmc_mount(const char* base_path,
    const sdmmc_host_t* host_config,
    const void* slot_config,
    const esp_vfs_fat_mount_config_t* mount_config,
    sdmmc_card_t** out_card);

/**
 * @brief Unmount FAT filesystem and release resources acquired using esp_vfs_fat_sdmmc_mount
 *
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_sdmmc_mount hasn't been called
 */
esp_err_t esp_vfs_fat_sdmmc_unmount(void);

/**
 * @brief Convenience function to initialize FAT filesystem in SPI flash and register it in VFS
 *
 * This is an all-in-one function which does the following:
 *
 * - finds the partition with defined partition_label. Partition label should be
 *   configured in the partition table.
 * - initializes flash wear levelling library on top of the given partition
 * - mounts FAT partition using FATFS library on top of flash wear levelling
 *   library
 * - registers FATFS library with VFS, with prefix given by base_prefix variable
 *
 * This function is intended to make example code more compact.
 *
 * @param base_path        path where FATFS partition should be mounted (e.g. "/spiflash")
 * @param partition_label  label of the partition which should be used
 * @param mount_config     pointer to structure with extra parameters for mounting FATFS
 * @param[out] wl_handle   wear levelling driver handle
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_NOT_FOUND if the partition table does not contain FATFS partition with given label
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_spiflash_mount was already called
 *      - ESP_ERR_NO_MEM if memory can not be allocated
 *      - ESP_FAIL if partition can not be mounted
 *      - other error codes from wear levelling library, SPI flash driver, or FATFS drivers
 */
esp_err_t esp_vfs_fat_spiflash_mount(const char* base_path,
    const char* partition_label,
    const esp_vfs_fat_mount_config_t* mount_config,
    wl_handle_t* wl_handle);

/**
 * @brief Unmount FAT filesystem and release resources acquired using esp_vfs_fat_spiflash_mount
 *
 * @param base_path  path where partition should be registered (e.g. "/spiflash")
 * @param wl_handle  wear levelling driver handle returned by esp_vfs_fat_spiflash_mount
 *
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_spiflash_mount hasn't been called
 */
 esp_err_t esp_vfs_fat_spiflash_unmount(const char* base_path, wl_handle_t wl_handle);


/**
 * @brief Convenience function to initialize read-only FAT filesystem and register it in VFS
 *
 * This is an all-in-one function which does the following:
 *
 * - finds the partition with defined partition_label. Partition label should be
 *   configured in the partition table.
 * - mounts FAT partition using FATFS library
 * - registers FATFS library with VFS, with prefix given by base_prefix variable
 *
 * @note Wear levelling is not used when FAT is mounted in read-only mode using this function.
 *
 * @param base_path        path where FATFS partition should be mounted (e.g. "/spiflash")
 * @param partition_label  label of the partition which should be used
 * @param mount_config     pointer to structure with extra parameters for mounting FATFS
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_NOT_FOUND if the partition table does not contain FATFS partition with given label
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_rawflash_mount was already called for the same partition
 *      - ESP_ERR_NO_MEM if memory can not be allocated
 *      - ESP_FAIL if partition can not be mounted
 *      - other error codes from SPI flash driver, or FATFS drivers
 */
esp_err_t esp_vfs_fat_rawflash_mount(const char* base_path,
    const char* partition_label,
    const esp_vfs_fat_mount_config_t* mount_config);

/**
 * @brief Unmount FAT filesystem and release resources acquired using esp_vfs_fat_rawflash_mount
 *
 * @param base_path  path where partition should be registered (e.g. "/spiflash")
 * @param partition_label label of partition to be unmounted
 *
 * @return
 *      - ESP_OK on success
 *      - ESP_ERR_INVALID_STATE if esp_vfs_fat_spiflash_mount hasn't been called
 */
 esp_err_t esp_vfs_fat_rawflash_unmount(const char* base_path, const char* partition_label);


#ifdef __cplusplus
}
#endif

```

## File: `vfs\vfs_fat.c` (7277 tokens)
```c
// Copyright 2015-2016 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/errno.h>
#include <sys/fcntl.h>
#include <sys/lock.h>
#include "esp_vfs.h"
#include "esp_log.h"
#include "ff.h"
#include "diskio_impl.h"

typedef struct {
    char fat_drive[8];  /* FAT drive name */
    char base_path[ESP_VFS_PATH_MAX];   /* base path in VFS where partition is registered */
    size_t max_files;   /* max number of simultaneously open files; size of files[] array */
    _lock_t lock;       /* guard for access to this structure */
    FATFS fs;           /* fatfs library FS structure */
    char tmp_path_buf[FILENAME_MAX+3];  /* temporary buffer used to prepend drive name to the path */
    char tmp_path_buf2[FILENAME_MAX+3]; /* as above; used in functions which take two path arguments */
    bool *o_append;  /* O_APPEND is stored here for each max_files entries (because O_APPEND is not compatible with FA_OPEN_APPEND) */
    FIL files[0];   /* array with max_files entries; must be the final member of the structure */
} vfs_fat_ctx_t;

typedef struct {
    DIR dir;
    long offset;
    FF_DIR ffdir;
    FILINFO filinfo;
    struct dirent cur_dirent;
} vfs_fat_dir_t;

/* Date and time storage formats in FAT */
typedef union {
    struct {
        uint16_t mday : 5;  /* Day of month, 1 - 31 */
        uint16_t mon : 4;   /* Month, 1 - 12 */
        uint16_t year : 7;  /* Year, counting from 1980. E.g. 37 for 2017 */
    };
    uint16_t as_int;
} fat_date_t;

typedef union {
    struct {
        uint16_t sec : 5;   /* Seconds divided by 2. E.g. 21 for 42 seconds */
        uint16_t min : 6;   /* Minutes, 0 - 59 */
        uint16_t hour : 5;  /* Hour, 0 - 23 */
    };
    uint16_t as_int;
} fat_time_t;

static const char* TAG = "vfs_fat";

static ssize_t vfs_fat_write(void* p, int fd, const void * data, size_t size);
static off_t vfs_fat_lseek(void* p, int fd, off_t size, int mode);
static ssize_t vfs_fat_read(void* ctx, int fd, void * dst, size_t size);
static ssize_t vfs_fat_pread(void *ctx, int fd, void *dst, size_t size, off_t offset);
static ssize_t vfs_fat_pwrite(void *ctx, int fd, const void *src, size_t size, off_t offset);
static int vfs_fat_open(void* ctx, const char * path, int flags, int mode);
static int vfs_fat_close(void* ctx, int fd);
static int vfs_fat_fstat(void* ctx, int fd, struct stat * st);
static int vfs_fat_stat(void* ctx, const char * path, struct stat * st);
static int vfs_fat_fsync(void* ctx, int fd);
static int vfs_fat_link(void* ctx, const char* n1, const char* n2);
static int vfs_fat_unlink(void* ctx, const char *path);
static int vfs_fat_rename(void* ctx, const char *src, const char *dst);
static DIR* vfs_fat_opendir(void* ctx, const char* name);
static struct dirent* vfs_fat_readdir(void* ctx, DIR* pdir);
static int vfs_fat_readdir_r(void* ctx, DIR* pdir, struct dirent* entry, struct dirent** out_dirent);
static long vfs_fat_telldir(void* ctx, DIR* pdir);
static void vfs_fat_seekdir(void* ctx, DIR* pdir, long offset);
static int vfs_fat_closedir(void* ctx, DIR* pdir);
static int vfs_fat_mkdir(void* ctx, const char* name, mode_t mode);
static int vfs_fat_rmdir(void* ctx, const char* name);
static int vfs_fat_access(void* ctx, const char *path, int amode);
static int vfs_fat_truncate(void* ctx, const char *path, off_t length);
static int vfs_fat_utime(void* ctx, const char *path, const struct utimbuf *times);

static vfs_fat_ctx_t* s_fat_ctxs[FF_VOLUMES] = { NULL, NULL };
//backwards-compatibility with esp_vfs_fat_unregister()
static vfs_fat_ctx_t* s_fat_ctx = NULL;

static size_t find_context_index_by_path(const char* base_path)
{
    for(size_t i=0; i<FF_VOLUMES; i++) {
        if (s_fat_ctxs[i] && !strcmp(s_fat_ctxs[i]->base_path, base_path)) {
            return i;
        }
    }
    return FF_VOLUMES;
}

static size_t find_unused_context_index(void)
{
    for(size_t i=0; i<FF_VOLUMES; i++) {
        if (!s_fat_ctxs[i]) {
            return i;
        }
    }
    return FF_VOLUMES;
}

esp_err_t esp_vfs_fat_register(const char* base_path, const char* fat_drive, size_t max_files, FATFS** out_fs)
{
    size_t ctx = find_context_index_by_path(base_path);
    if (ctx < FF_VOLUMES) {
        return ESP_ERR_INVALID_STATE;
    }

    ctx = find_unused_context_index();
    if (ctx == FF_VOLUMES) {
        return ESP_ERR_NO_MEM;
    }

    const esp_vfs_t vfs = {
        .flags = ESP_VFS_FLAG_CONTEXT_PTR,
        .write_p = &vfs_fat_write,
        .lseek_p = &vfs_fat_lseek,
        .read_p = &vfs_fat_read,
        .pread_p = &vfs_fat_pread,
        .pwrite_p = &vfs_fat_pwrite,
        .open_p = &vfs_fat_open,
        .close_p = &vfs_fat_close,
        .fstat_p = &vfs_fat_fstat,
        .stat_p = &vfs_fat_stat,
        .fsync_p = &vfs_fat_fsync,
        .link_p = &vfs_fat_link,
        .unlink_p = &vfs_fat_unlink,
        .rename_p = &vfs_fat_rename,
        .opendir_p = &vfs_fat_opendir,
        .closedir_p = &vfs_fat_closedir,
        .readdir_p = &vfs_fat_readdir,
        .readdir_r_p = &vfs_fat_readdir_r,
        .seekdir_p = &vfs_fat_seekdir,
        .telldir_p = &vfs_fat_telldir,
        .mkdir_p = &vfs_fat_mkdir,
        .rmdir_p = &vfs_fat_rmdir,
        .access_p = &vfs_fat_access,
        .truncate_p = &vfs_fat_truncate,
        .utime_p = &vfs_fat_utime,
    };
    size_t ctx_size = sizeof(vfs_fat_ctx_t) + max_files * sizeof(FIL);
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ff_memalloc(ctx_size);
    if (fat_ctx == NULL) {
        return ESP_ERR_NO_MEM;
    }
    memset(fat_ctx, 0, ctx_size);
    fat_ctx->o_append = ff_memalloc(max_files * sizeof(bool));
    if (fat_ctx->o_append == NULL) {
        free(fat_ctx);
        return ESP_ERR_NO_MEM;
    }
    memset(fat_ctx->o_append, 0, max_files * sizeof(bool));
    fat_ctx->max_files = max_files;
    strlcpy(fat_ctx->fat_drive, fat_drive, sizeof(fat_ctx->fat_drive) - 1);
    strlcpy(fat_ctx->base_path, base_path, sizeof(fat_ctx->base_path) - 1);

    esp_err_t err = esp_vfs_register(base_path, &vfs, fat_ctx);
    if (err != ESP_OK) {
        free(fat_ctx->o_append);
        free(fat_ctx);
        return err;
    }

    _lock_init(&fat_ctx->lock);
    s_fat_ctxs[ctx] = fat_ctx;

    //compatibility
    s_fat_ctx = fat_ctx;

    *out_fs = &fat_ctx->fs;

    return ESP_OK;
}

esp_err_t esp_vfs_fat_unregister_path(const char* base_path)
{
    size_t ctx = find_context_index_by_path(base_path);
    if (ctx == FF_VOLUMES) {
        return ESP_ERR_INVALID_STATE;
    }
    vfs_fat_ctx_t* fat_ctx = s_fat_ctxs[ctx];
    esp_err_t err = esp_vfs_unregister(fat_ctx->base_path);
    if (err != ESP_OK) {
        return err;
    }
    _lock_close(&fat_ctx->lock);
    free(fat_ctx->o_append);
    free(fat_ctx);
    s_fat_ctxs[ctx] = NULL;
    return ESP_OK;
}

static int get_next_fd(vfs_fat_ctx_t* fat_ctx)
{
    for (size_t i = 0; i < fat_ctx->max_files; ++i) {
        if (fat_ctx->files[i].obj.fs == NULL) {
            return (int) i;
        }
    }
    return -1;
}

static int fat_mode_conv(int m)
{
    int res = 0;
    int acc_mode = m & O_ACCMODE;
    if (acc_mode == O_RDONLY) {
        res |= FA_READ;
    } else if (acc_mode == O_WRONLY) {
        res |= FA_WRITE;
    } else if (acc_mode == O_RDWR) {
        res |= FA_READ | FA_WRITE;
    }
    if ((m & O_CREAT) && (m & O_EXCL)) {
        res |= FA_CREATE_NEW;
    } else if ((m & O_CREAT) && (m & O_TRUNC)) {
        res |= FA_CREATE_ALWAYS;
    } else if (m & O_APPEND) {
        res |= FA_OPEN_ALWAYS;
    } else {
        res |= FA_OPEN_EXISTING;
    }
    return res;
}

static int fresult_to_errno(FRESULT fr)
{
    switch(fr) {
        case FR_DISK_ERR:       return EIO;
        case FR_INT_ERR:        return EIO;
        case FR_NOT_READY:      return ENODEV;
        case FR_NO_FILE:        return ENOENT;
        case FR_NO_PATH:        return ENOENT;
        case FR_INVALID_NAME:   return EINVAL;
        case FR_DENIED:         return EACCES;
        case FR_EXIST:          return EEXIST;
        case FR_INVALID_OBJECT: return EBADF;
        case FR_WRITE_PROTECTED: return EACCES;
        case FR_INVALID_DRIVE:  return ENXIO;
        case FR_NOT_ENABLED:    return ENODEV;
        case FR_NO_FILESYSTEM:  return ENODEV;
        case FR_MKFS_ABORTED:   return EINTR;
        case FR_TIMEOUT:        return ETIMEDOUT;
        case FR_LOCKED:         return EACCES;
        case FR_NOT_ENOUGH_CORE: return ENOMEM;
        case FR_TOO_MANY_OPEN_FILES: return ENFILE;
        case FR_INVALID_PARAMETER: return EINVAL;
        case FR_OK: return 0;
    }
    assert(0 && "unhandled FRESULT");
    return ENOTSUP;
}

static void file_cleanup(vfs_fat_ctx_t* ctx, int fd)
{
    memset(&ctx->files[fd], 0, sizeof(FIL));
}

/**
 * @brief Prepend drive letters to path names
 * This function returns new path path pointers, pointing to a temporary buffer
 * inside ctx.
 * @note Call this function with ctx->lock acquired. Paths are valid while the
 *       lock is held.
 * @param ctx vfs_fat_ctx_t context
 * @param[inout] path as input, pointer to the path; as output, pointer to the new path
 * @param[inout] path2 as input, pointer to the path; as output, pointer to the new path
 */
static void prepend_drive_to_path(vfs_fat_ctx_t * ctx, const char ** path, const char ** path2){
    snprintf(ctx->tmp_path_buf, sizeof(ctx->tmp_path_buf), "%s%s", ctx->fat_drive, *path);
    *path = ctx->tmp_path_buf;
    if(path2){
        snprintf(ctx->tmp_path_buf2, sizeof(ctx->tmp_path_buf2), "%s%s", ((vfs_fat_ctx_t*)ctx)->fat_drive, *path2);
        *path2 = ctx->tmp_path_buf2;
    }
}

static int vfs_fat_open(void* ctx, const char * path, int flags, int mode)
{
    ESP_LOGV(TAG, "%s: path=\"%s\", flags=%x, mode=%x", __func__, path, flags, mode);
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &path, NULL);
    int fd = get_next_fd(fat_ctx);
    if (fd < 0) {
        _lock_release(&fat_ctx->lock);
        ESP_LOGE(TAG, "open: no free file descriptors");
        errno = ENFILE;
        return -1;
    }
    FRESULT res = f_open(&fat_ctx->files[fd], path, fat_mode_conv(flags));
    if (res != FR_OK) {
        file_cleanup(fat_ctx, fd);
        _lock_release(&fat_ctx->lock);
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    // O_APPEND need to be stored because it is not compatible with FA_OPEN_APPEND:
    //  - FA_OPEN_APPEND means to jump to the end of file only after open()
    //  - O_APPEND means to jump to the end only before each write()
    // Other VFS drivers handles O_APPEND well (to the best of my knowledge),
    // therefore this flag is stored here (at this VFS level) in order to save
    // memory.
    fat_ctx->o_append[fd] = (flags & O_APPEND) == O_APPEND;
    _lock_release(&fat_ctx->lock);
    return fd;
}

static ssize_t vfs_fat_write(void* ctx, int fd, const void * data, size_t size)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    FIL* file = &fat_ctx->files[fd];
    FRESULT res;
    if (fat_ctx->o_append[fd]) {
        if ((res = f_lseek(file, f_size(file))) != FR_OK) {
            ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
            errno = fresult_to_errno(res);
            return -1;
        }
    }
    unsigned written = 0;
    res = f_write(file, data, size, &written);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        if (written == 0) {
            return -1;
        }
    }
    return written;
}

static ssize_t vfs_fat_read(void* ctx, int fd, void * dst, size_t size)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    FIL* file = &fat_ctx->files[fd];
    unsigned read = 0;
    FRESULT res = f_read(file, dst, size, &read);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        if (read == 0) {
            return -1;
        }
    }
    return read;
}

static ssize_t vfs_fat_pread(void *ctx, int fd, void *dst, size_t size, off_t offset)
{
    ssize_t ret = -1;
    vfs_fat_ctx_t *fat_ctx = (vfs_fat_ctx_t *) ctx;
    _lock_acquire(&fat_ctx->lock);
    FIL *file = &fat_ctx->files[fd];
    const off_t prev_pos = f_tell(file);

    FRESULT f_res = f_lseek(file, offset);
    if (f_res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, f_res);
        errno = fresult_to_errno(f_res);
        goto pread_release;
    }

    unsigned read = 0;
    f_res = f_read(file, dst, size, &read);
    if (f_res == FR_OK) {
        ret = read;
    } else {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, f_res);
        errno = fresult_to_errno(f_res);
        // No return yet - need to restore previous position
    }

    f_res = f_lseek(file, prev_pos);
    if (f_res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, f_res);
        if (ret >= 0) {
            errno = fresult_to_errno(f_res);
        } // else f_read failed so errno shouldn't be overwritten
        ret = -1; // in case the read was successful but the seek wasn't
    }

pread_release:
    _lock_release(&fat_ctx->lock);
    return ret;
}

static ssize_t vfs_fat_pwrite(void *ctx, int fd, const void *src, size_t size, off_t offset)
{
    ssize_t ret = -1;
    vfs_fat_ctx_t *fat_ctx = (vfs_fat_ctx_t *) ctx;
    _lock_acquire(&fat_ctx->lock);
    FIL *file = &fat_ctx->files[fd];
    const off_t prev_pos = f_tell(file);

    FRESULT f_res = f_lseek(file, offset);
    if (f_res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, f_res);
        errno = fresult_to_errno(f_res);
        goto pwrite_release;
    }

    unsigned wr = 0;
    f_res = f_write(file, src, size, &wr);
    if (f_res == FR_OK) {
        ret = wr;
    } else {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, f_res);
        errno = fresult_to_errno(f_res);
        // No return yet - need to restore previous position
    }

    f_res = f_lseek(file, prev_pos);
    if (f_res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, f_res);
        if (ret >= 0) {
            errno = fresult_to_errno(f_res);
        } // else f_write failed so errno shouldn't be overwritten
        ret = -1; // in case the write was successful but the seek wasn't
    }

pwrite_release:
    _lock_release(&fat_ctx->lock);
    return ret;
}

static int vfs_fat_fsync(void* ctx, int fd)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    FIL* file = &fat_ctx->files[fd];
    FRESULT res = f_sync(file);
    _lock_release(&fat_ctx->lock);
    int rc = 0;
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        rc = -1;
    }
    return rc;
}

static int vfs_fat_close(void* ctx, int fd)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    FIL* file = &fat_ctx->files[fd];
    FRESULT res = f_close(file);
    file_cleanup(fat_ctx, fd);
    _lock_release(&fat_ctx->lock);
    int rc = 0;
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        rc = -1;
    }
    return rc;
}

static off_t vfs_fat_lseek(void* ctx, int fd, off_t offset, int mode)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    FIL* file = &fat_ctx->files[fd];
    off_t new_pos;
    if (mode == SEEK_SET) {
        new_pos = offset;
    } else if (mode == SEEK_CUR) {
        off_t cur_pos = f_tell(file);
        new_pos = cur_pos + offset;
    } else if (mode == SEEK_END) {
        off_t size = f_size(file);
        new_pos = size + offset;
    } else {
        errno = EINVAL;
        return -1;
    }
    FRESULT res = f_lseek(file, new_pos);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return new_pos;
}

static int vfs_fat_fstat(void* ctx, int fd, struct stat * st)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    FIL* file = &fat_ctx->files[fd];
    st->st_size = f_size(file);
    st->st_mode = S_IRWXU | S_IRWXG | S_IRWXO | S_IFREG;
    st->st_mtime = 0;
    st->st_atime = 0;
    st->st_ctime = 0;
    return 0;
}

static inline mode_t get_stat_mode(bool is_dir)
{
    return S_IRWXU | S_IRWXG | S_IRWXO |
            ((is_dir) ? S_IFDIR : S_IFREG);
}

static int vfs_fat_stat(void* ctx, const char * path, struct stat * st)
{
    if (strcmp(path, "/") == 0) {
        /* FatFS f_stat function does not work for the drive root.
         * Just pretend that this is a directory.
         */
        memset(st, 0, sizeof(*st));
        st->st_mode = get_stat_mode(true);
        return 0;
    }

    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &path, NULL);
    FILINFO info;
    FRESULT res = f_stat(path, &info);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }

    memset(st, 0, sizeof(*st));
    st->st_size = info.fsize;
    st->st_mode = get_stat_mode((info.fattrib & AM_DIR) != 0);
    fat_date_t fdate = { .as_int = info.fdate };
    fat_time_t ftime = { .as_int = info.ftime };
    struct tm tm = {
        .tm_mday = fdate.mday,
        .tm_mon = fdate.mon - 1,    /* unlike tm_mday, tm_mon is zero-based */
        .tm_year = fdate.year + 80,
        .tm_sec = ftime.sec * 2,
        .tm_min = ftime.min,
        .tm_hour = ftime.hour
    };
    st->st_mtime = mktime(&tm);
    st->st_atime = 0;
    st->st_ctime = 0;
    return 0;
}

static int vfs_fat_unlink(void* ctx, const char *path)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &path, NULL);
    FRESULT res = f_unlink(path);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return 0;
}

static int vfs_fat_link(void* ctx, const char* n1, const char* n2)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &n1, &n2);
    const size_t copy_buf_size = fat_ctx->fs.csize;
    FRESULT res;
    FIL* pf1 = (FIL*) ff_memalloc(sizeof(FIL));
    FIL* pf2 = (FIL*) ff_memalloc(sizeof(FIL));
    void* buf = ff_memalloc(copy_buf_size);
    if (buf == NULL || pf1 == NULL || pf2 == NULL) {
        _lock_release(&fat_ctx->lock);
        ESP_LOGD(TAG, "alloc failed, pf1=%p, pf2=%p, buf=%p", pf1, pf2, buf);
        free(pf1);
        free(pf2);
        free(buf);
        errno = ENOMEM;
        return -1;
    }
    memset(pf1, 0, sizeof(*pf1));
    memset(pf2, 0, sizeof(*pf2));
    res = f_open(pf1, n1, FA_READ | FA_OPEN_EXISTING);
    if (res != FR_OK) {
        _lock_release(&fat_ctx->lock);
        goto fail1;
    }
    res = f_open(pf2, n2, FA_WRITE | FA_CREATE_NEW);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        goto fail2;
    }
    size_t size_left = f_size(pf1);
    while (size_left > 0) {
        size_t will_copy = (size_left < copy_buf_size) ? size_left : copy_buf_size;
        size_t read;
        res = f_read(pf1, buf, will_copy, &read);
        if (res != FR_OK) {
            goto fail3;
        } else if (read != will_copy) {
            res = FR_DISK_ERR;
            goto fail3;
        }
        size_t written;
        res = f_write(pf2, buf, will_copy, &written);
        if (res != FR_OK) {
            goto fail3;
        } else if (written != will_copy) {
            res = FR_DISK_ERR;
            goto fail3;
        }
        size_left -= will_copy;
    }
fail3:
    f_close(pf2);
    free(pf2);
fail2:
    f_close(pf1);
    free(pf1);
fail1:
    free(buf);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return 0;
}

static int vfs_fat_rename(void* ctx, const char *src, const char *dst)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &src, &dst);
    FRESULT res = f_rename(src, dst);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return 0;
}

static DIR* vfs_fat_opendir(void* ctx, const char* name)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &name, NULL);
    vfs_fat_dir_t* fat_dir = ff_memalloc(sizeof(vfs_fat_dir_t));
    if (!fat_dir) {
        _lock_release(&fat_ctx->lock);
        errno = ENOMEM;
        return NULL;
    }
    memset(fat_dir, 0, sizeof(*fat_dir));

    FRESULT res = f_opendir(&fat_dir->ffdir, name);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        free(fat_dir);
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return NULL;
    }
    return (DIR*) fat_dir;
}

static int vfs_fat_closedir(void* ctx, DIR* pdir)
{
    assert(pdir);
    vfs_fat_dir_t* fat_dir = (vfs_fat_dir_t*) pdir;
    FRESULT res = f_closedir(&fat_dir->ffdir);
    free(pdir);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return 0;
}

static struct dirent* vfs_fat_readdir(void* ctx, DIR* pdir)
{
    vfs_fat_dir_t* fat_dir = (vfs_fat_dir_t*) pdir;
    struct dirent* out_dirent;
    int err = vfs_fat_readdir_r(ctx, pdir, &fat_dir->cur_dirent, &out_dirent);
    if (err != 0) {
        errno = err;
        return NULL;
    }
    return out_dirent;
}

static int vfs_fat_readdir_r(void* ctx, DIR* pdir,
        struct dirent* entry, struct dirent** out_dirent)
{
    assert(pdir);
    vfs_fat_dir_t* fat_dir = (vfs_fat_dir_t*) pdir;
    FRESULT res = f_readdir(&fat_dir->ffdir, &fat_dir->filinfo);
    if (res != FR_OK) {
        *out_dirent = NULL;
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        return fresult_to_errno(res);
    }
    if (fat_dir->filinfo.fname[0] == 0) {
        // end of directory
        *out_dirent = NULL;
        return 0;
    }
    entry->d_ino = 0;
    if (fat_dir->filinfo.fattrib & AM_DIR) {
        entry->d_type = DT_DIR;
    } else {
        entry->d_type = DT_REG;
    }
    strlcpy(entry->d_name, fat_dir->filinfo.fname,
            sizeof(entry->d_name));
    fat_dir->offset++;
    *out_dirent = entry;
    return 0;
}

static long vfs_fat_telldir(void* ctx, DIR* pdir)
{
    assert(pdir);
    vfs_fat_dir_t* fat_dir = (vfs_fat_dir_t*) pdir;
    return fat_dir->offset;
}

static void vfs_fat_seekdir(void* ctx, DIR* pdir, long offset)
{
    assert(pdir);
    vfs_fat_dir_t* fat_dir = (vfs_fat_dir_t*) pdir;
    FRESULT res;
    if (offset < fat_dir->offset) {
        res = f_rewinddir(&fat_dir->ffdir);
        if (res != FR_OK) {
            ESP_LOGD(TAG, "%s: rewinddir fresult=%d", __func__, res);
            errno = fresult_to_errno(res);
            return;
        }
        fat_dir->offset = 0;
    }
    while (fat_dir->offset < offset) {
        res = f_readdir(&fat_dir->ffdir, &fat_dir->filinfo);
        if (res != FR_OK) {
            ESP_LOGD(TAG, "%s: f_readdir fresult=%d", __func__, res);
            errno = fresult_to_errno(res);
            return;
        }
        fat_dir->offset++;
    }
}

static int vfs_fat_mkdir(void* ctx, const char* name, mode_t mode)
{
    (void) mode;
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &name, NULL);
    FRESULT res = f_mkdir(name);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return 0;
}

static int vfs_fat_rmdir(void* ctx, const char* name)
{
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &name, NULL);
    FRESULT res = f_unlink(name);
    _lock_release(&fat_ctx->lock);
    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }
    return 0;
}

static int vfs_fat_access(void* ctx, const char *path, int amode)
{
    FILINFO info;
    int ret = 0;
    FRESULT res;

    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;

    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &path, NULL);
    res = f_stat(path, &info);
    _lock_release(&fat_ctx->lock);

    if (res == FR_OK) {
        if (((amode & W_OK) == W_OK) && ((info.fattrib & AM_RDO) == AM_RDO)) {
            ret = -1;
            errno = EACCES;
        }
        // There is no flag to test readable or executable: we assume that if
        // it exists then it is readable and executable
    } else {
        ret = -1;
        errno = ENOENT;
    }

    return ret;
}

static int vfs_fat_truncate(void* ctx, const char *path, off_t length)
{
    FRESULT res;
    FIL* file;

    int ret = 0;
    
    vfs_fat_ctx_t* fat_ctx = (vfs_fat_ctx_t*) ctx;

    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &path, NULL);

    file = (FIL*) ff_memalloc(sizeof(FIL));
    if (file == NULL) {
        _lock_release(&fat_ctx->lock);
        ESP_LOGD(TAG, "truncate alloc failed");
        errno = ENOMEM;
        ret = -1;
        goto out;
    }
    memset(file, 0, sizeof(*file));

    res = f_open(file, path, FA_WRITE);

    if (res != FR_OK) {
        _lock_release(&fat_ctx->lock);
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        ret = -1;
        goto out;
    }

    res = f_size(file);

    if (res < length) {
        _lock_release(&fat_ctx->lock);
        ESP_LOGD(TAG, "truncate does not support extending size");
        errno = EPERM;
        ret = -1;
        goto close;
    }

    res = f_lseek(file, length);
    if (res != FR_OK) {
        _lock_release(&fat_ctx->lock);
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        ret = -1;
        goto close;
    }

    res = f_truncate(file);
    _lock_release(&fat_ctx->lock);

    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        ret = -1;
    }

close:
    res = f_close(file);

    if (res != FR_OK) {
        ESP_LOGE(TAG, "closing file opened for truncate failed");
        // Overwrite previous errors, since not being able to close
        // an opened file is a more critical issue.
        errno = fresult_to_errno(res);
        ret = -1;
    }

out:
    free(file);
    return ret;
}

static int vfs_fat_utime(void *ctx, const char *path, const struct utimbuf *times)
{
    FILINFO filinfo_time;

    {
        struct tm tm_time;

        if (times) {
            localtime_r(&times->modtime, &tm_time);
        } else {
            // use current time
            struct timeval tv;
            gettimeofday(&tv, NULL);
            localtime_r(&tv.tv_sec, &tm_time);
        }

        if (tm_time.tm_year < 80) {
            // FATFS cannot handle years before 1980
            errno = EINVAL;
            return -1;
        }

        fat_date_t fdate;
        fat_time_t ftime;

        // this time transformation is esentially the reverse of the one in vfs_fat_stat()
        fdate.mday = tm_time.tm_mday;
        fdate.mon = tm_time.tm_mon + 1;     // January in fdate.mon is 1, and 0 in tm_time.tm_mon
        fdate.year = tm_time.tm_year - 80;  // tm_time.tm_year=0 is 1900, tm_time.tm_year=0 is 1980
        ftime.sec = tm_time.tm_sec / 2,     // ftime.sec counts seconds by 2
        ftime.min = tm_time.tm_min;
        ftime.hour = tm_time.tm_hour;

        filinfo_time.fdate = fdate.as_int;
        filinfo_time.ftime = ftime.as_int;
    }

    vfs_fat_ctx_t *fat_ctx = (vfs_fat_ctx_t *) ctx;
    _lock_acquire(&fat_ctx->lock);
    prepend_drive_to_path(fat_ctx, &path, NULL);
    FRESULT res = f_utime(path, &filinfo_time);
    _lock_release(&fat_ctx->lock);

    if (res != FR_OK) {
        ESP_LOGD(TAG, "%s: fresult=%d", __func__, res);
        errno = fresult_to_errno(res);
        return -1;
    }

    return 0;
}

```

## File: `vfs\vfs_fat_internal.h` (278 tokens)
```cpp
// Copyright 2018 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include "esp_vfs_fat.h"
#include <sys/param.h>
#include <stddef.h>

static inline size_t esp_vfs_fat_get_allocation_unit_size(
        size_t sector_size, size_t requested_size)
{
    size_t alloc_unit_size = requested_size;
    const size_t max_sectors_per_cylinder = 128;
    const size_t max_size = sector_size * max_sectors_per_cylinder;
    alloc_unit_size = MAX(alloc_unit_size, sector_size);
    alloc_unit_size = MIN(alloc_unit_size, max_size);
    return alloc_unit_size;
}

```

## File: `vfs\vfs_fat_spiflash.c` (1821 tokens)
```c
// Copyright 2015-2017 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <stdlib.h>
#include <string.h>
#include "esp_log.h"
#include "esp_vfs.h"
#include "esp_vfs_fat.h"
#include "vfs_fat_internal.h"
#include "diskio_impl.h"

#include "diskio_rawflash.h"

#include "wear_levelling.h"
#include "diskio_wl.h"

static const char *TAG = "vfs_fat_spiflash";
esp_err_t esp_vfs_fat_spiflash_mount(const char* base_path,
    const char* partition_label,
    const esp_vfs_fat_mount_config_t* mount_config,
    wl_handle_t* wl_handle)
{
    esp_err_t result = ESP_OK;
    const size_t workbuf_size = 4096;
    void *workbuf = NULL;

    esp_partition_subtype_t subtype = partition_label ?
            ESP_PARTITION_SUBTYPE_ANY : ESP_PARTITION_SUBTYPE_DATA_FAT;
    const esp_partition_t *data_partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA,
                                                subtype, partition_label);
    if (data_partition == NULL) {
        ESP_LOGE(TAG, "Failed to find FATFS partition (type='data', subtype='fat', partition_label='%s'). Check the partition table.", partition_label);
        return ESP_ERR_NOT_FOUND;
    }

    result = wl_mount(data_partition, wl_handle);
    if (result != ESP_OK) {
        ESP_LOGE(TAG, "failed to mount wear levelling layer. result = %i", result);
        return result;
    }
    // connect driver to FATFS
    BYTE pdrv = 0xFF;
    if (ff_diskio_get_drive(&pdrv) != ESP_OK) {
        ESP_LOGD(TAG, "the maximum count of volumes is already mounted");
        return ESP_ERR_NO_MEM;
    }
    ESP_LOGD(TAG, "using pdrv=%i", pdrv);
    char drv[3] = {(char)('0' + pdrv), ':', 0};

    result = ff_diskio_register_wl_partition(pdrv, *wl_handle);
    if (result != ESP_OK) {
        ESP_LOGE(TAG, "ff_diskio_register_wl_partition failed pdrv=%i, error - 0x(%x)", pdrv, result);
        goto fail;
    }
    FATFS *fs;
    result = esp_vfs_fat_register(base_path, drv, mount_config->max_files, &fs);
    if (result == ESP_ERR_INVALID_STATE) {
        // it's okay, already registered with VFS
    } else if (result != ESP_OK) {
        ESP_LOGD(TAG, "esp_vfs_fat_register failed 0x(%x)", result);
        goto fail;
    }

    // Try to mount partition
    FRESULT fresult = f_mount(fs, drv, 1);
    if (fresult != FR_OK) {
        ESP_LOGW(TAG, "f_mount failed (%d)", fresult);
        if (!((fresult == FR_NO_FILESYSTEM || fresult == FR_INT_ERR)
              && mount_config->format_if_mount_failed)) {
            result = ESP_FAIL;
            goto fail;
        }
        workbuf = ff_memalloc(workbuf_size);
        if (workbuf == NULL) {
            result = ESP_ERR_NO_MEM;
            goto fail;
        }
        size_t alloc_unit_size = esp_vfs_fat_get_allocation_unit_size(
                CONFIG_WL_SECTOR_SIZE,
                mount_config->allocation_unit_size);
        ESP_LOGI(TAG, "Formatting FATFS partition, allocation unit size=%d", alloc_unit_size);
        fresult = f_mkfs(drv, &(MKFS_PARM){.fmt = FM_ANY | FM_SFD, .au_size = alloc_unit_size}, workbuf, workbuf_size);
        if (fresult != FR_OK) {
            result = ESP_FAIL;
            ESP_LOGE(TAG, "f_mkfs failed (%d)", fresult);
            goto fail;
        }
        free(workbuf);
        workbuf = NULL;
        ESP_LOGI(TAG, "Mounting again");
        fresult = f_mount(fs, drv, 0);
        if (fresult != FR_OK) {
            result = ESP_FAIL;
            ESP_LOGE(TAG, "f_mount failed after formatting (%d)", fresult);
            goto fail;
        }
    }
    return ESP_OK;

fail:
    free(workbuf);
    esp_vfs_fat_unregister_path(base_path);
    ff_diskio_unregister(pdrv);
    return result;
}

esp_err_t esp_vfs_fat_spiflash_unmount(const char *base_path, wl_handle_t wl_handle)
{
    BYTE pdrv = ff_diskio_get_pdrv_wl(wl_handle);
    if (pdrv == 0xff) {
        return ESP_ERR_INVALID_STATE;
    }
    char drv[3] = {(char)('0' + pdrv), ':', 0};

    f_mount(0, drv, 0);
    ff_diskio_unregister(pdrv);
    ff_diskio_clear_pdrv_wl(wl_handle);
    // release partition driver
    esp_err_t err_drv = wl_unmount(wl_handle);
    esp_err_t err = esp_vfs_fat_unregister_path(base_path);
    if (err == ESP_OK) err = err_drv;
    return err;
}

esp_err_t esp_vfs_fat_rawflash_mount(const char* base_path,
    const char* partition_label,
    const esp_vfs_fat_mount_config_t* mount_config)
{
    esp_err_t result = ESP_OK;

    const esp_partition_t *data_partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA,
            ESP_PARTITION_SUBTYPE_DATA_FAT, partition_label);
    if (data_partition == NULL) {
        ESP_LOGE(TAG, "Failed to find FATFS partition (type='data', subtype='fat', partition_label='%s'). Check the partition table.", partition_label);
        return ESP_ERR_NOT_FOUND;
    }

    // connect driver to FATFS
    BYTE pdrv = 0xFF;
    if (ff_diskio_get_drive(&pdrv) != ESP_OK) {
        ESP_LOGD(TAG, "the maximum count of volumes is already mounted");
        return ESP_ERR_NO_MEM;
    }
    ESP_LOGD(TAG, "using pdrv=%i", pdrv);
    char drv[3] = {(char)('0' + pdrv), ':', 0};

    result = ff_diskio_register_raw_partition(pdrv, data_partition);
    if (result != ESP_OK) {
        ESP_LOGE(TAG, "ff_diskio_register_raw_partition failed pdrv=%i, error - 0x(%x)", pdrv, result);
        goto fail;
    }

    FATFS *fs;
    result = esp_vfs_fat_register(base_path, drv, mount_config->max_files, &fs);
    if (result == ESP_ERR_INVALID_STATE) {
        // it's okay, already registered with VFS
    } else if (result != ESP_OK) {
        ESP_LOGD(TAG, "esp_vfs_fat_register failed 0x(%x)", result);
        goto fail;
    }

    // Try to mount partition
    FRESULT fresult = f_mount(fs, drv, 1);
    if (fresult != FR_OK) {
        ESP_LOGW(TAG, "f_mount failed (%d)", fresult);
        result = ESP_FAIL;
        goto fail;
    }
    return ESP_OK;

fail:
    esp_vfs_fat_unregister_path(base_path);
    ff_diskio_unregister(pdrv);
    return result;
}


esp_err_t esp_vfs_fat_rawflash_unmount(const char *base_path, const char* partition_label)
{
    const esp_partition_t *data_partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA,
            ESP_PARTITION_SUBTYPE_DATA_FAT, partition_label);

    if (data_partition == NULL) {
        ESP_LOGE(TAG, "Failed to find FATFS partition (type='data', subtype='fat', partition_label='%s'). Check the partition table.", partition_label);
        return ESP_ERR_NOT_FOUND;
    }

    BYTE pdrv = ff_diskio_get_pdrv_raw(data_partition);
    if (pdrv == 0xff) {
        return ESP_ERR_INVALID_STATE;
    }
    char drv[3] = {(char)('0' + pdrv), ':', 0};

    f_mount(0, drv, 0);
    ff_diskio_unregister(pdrv);
    esp_err_t err = esp_vfs_fat_unregister_path(base_path);
    return err;
}

```

