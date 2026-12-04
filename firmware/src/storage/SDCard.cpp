#include "SDCard.h"
#include "util/log.h"
#include "hal/boards/board.h"
#include <SPI.h>
#include <Arduino.h>
#include <driver/gpio.h>

// FatFs disk-I/O layer (ESP-IDF) and the Arduino SD library's own sector driver.
extern "C" {
#include "ff.h"
#include "diskio_impl.h"
}
// Defined in the Arduino SD library (sd_diskio.cpp) with C++ linkage; not in its header.
DSTATUS ff_sd_initialize(uint8_t pdrv);
DSTATUS ff_sd_status(uint8_t pdrv);
DRESULT ff_sd_read(uint8_t pdrv, uint8_t* buffer, DWORD sector, UINT count);
DRESULT ff_sd_write(uint8_t pdrv, const uint8_t* buffer, DWORD sector, UINT count);
DRESULT ff_sd_ioctl(uint8_t pdrv, uint8_t cmd, void* buff);

namespace mclite {

// ---- SD card compatibility (#54) ----------------------------------------------------
//
// 1. Multi-sector reads. The SD library reads 2+ sectors with READ_MULTIPLE_BLOCK and
//    then sends STOP_TRANSMISSION. It takes the first reply byte with bit 7 clear as the
//    card's answer, but a slower card can still be clocking out file data at that point,
//    and text (config.json) is all bit-7-clear bytes. The stray byte is taken as an error
//    ("sdReadSectors(): command failed"), so the read fails although the data arrived.
//    Some cards (a Gigastone 8 GB SDHC) failed every text read this way while mounting
//    (single-sector reads) worked. We re-register the FatFs driver for our drive with a
//    read that splits multi-sector requests into single-sector reads, which never send
//    STOP_TRANSMISSION. Writes are untouched (they end with a stop token, not a command).
//
// 2. Cards that don't answer the first reset command (CMD0) at all (a Lexar 32 GB SDHC).
//    The cause isn't known yet, so a failed mount retries once with the usual suspects
//    addressed: pull-up on MISO, extra wake-up clocks with CS high, a longer settle delay
//    and a slow clock. Each step is logged so a serial log tells us what helped.

static DRESULT sdReadSingleSectors(uint8_t pdrv, uint8_t* buffer, DWORD sector, UINT count) {
    for (UINT i = 0; i < count; i++) {
        DRESULT r = ff_sd_read(pdrv, buffer + (size_t)i * 512, sector + i, 1);
        if (r != RES_OK) return r;
    }
    return RES_OK;
}

static const ff_diskio_impl_t kSingleSectorReadImpl = {
    .init   = &ff_sd_initialize,
    .status = &ff_sd_status,
    .read   = &sdReadSingleSectors,
    .write  = &ff_sd_write,
    .ioctl  = &ff_sd_ioctl,
};

// SD.begin() registers its driver on the first free FatFs drive, which it picks with
// ff_diskio_get_drive(). Asking the same question first tells us which drive it will use.
static uint8_t nextFreeDrive() {
    BYTE pdrv = 0xFF;
    if (ff_diskio_get_drive(&pdrv) != ESP_OK) return 0xFF;
    return pdrv;
}

static constexpr uint32_t SD_FREQ_HZ          = 25000000;
static constexpr uint32_t SD_FREQ_RECOVERY_HZ =  4000000;
// SD.begin's 5th argument is the max number of simultaneously open files (not a retry
// count). MCLite never holds two SD files open at once.
static constexpr uint8_t  SD_MAX_OPEN_FILES   = 1;

SDCard& SDCard::instance() {
    static SDCard inst;
    return inst;
}

bool SDCard::init() {
#ifdef PLATFORM_TDECK
    // T-Deck shares SPI between display, SD, LoRa — deassert TFT + LoRa CS
    pinMode(TDECK_LORA_CS, OUTPUT);
    digitalWrite(TDECK_LORA_CS, HIGH);
    pinMode(TDECK_TFT_CS, OUTPUT);
    digitalWrite(TDECK_TFT_CS, HIGH);

    SPI.begin(TDECK_SPI_SCK, TDECK_SPI_MISO, TDECK_SPI_MOSI, TDECK_SD_CS);
    const uint8_t cs = TDECK_SD_CS, miso = TDECK_SPI_MISO;
#elif defined(PLATFORM_TWATCH)
    // T-Watch's display is on a separate QSPI bus — only LoRa shares SPI
    pinMode(TWATCH_LORA_CS, OUTPUT);
    digitalWrite(TWATCH_LORA_CS, HIGH);

    SPI.begin(TWATCH_SPI_SCK, TWATCH_SPI_MISO, TWATCH_SPI_MOSI, TWATCH_SD_CS);
    const uint8_t cs = TWATCH_SD_CS, miso = TWATCH_SPI_MISO;
#endif
    uint32_t freq = SD_FREQ_HZ;
    uint8_t pdrv = nextFreeDrive();
    _mounted = SD.begin(cs, SPI, freq, "/sd", SD_MAX_OPEN_FILES);

    if (!_mounted) {
        LOGLN("[SD] Mount failed, retrying with MISO pull-up + wake-up clocks + 4 MHz");
        SD.end();
        gpio_pullup_en((gpio_num_t)miso);          // pad pull-up only; keeps the SPI routing
        digitalWrite(cs, HIGH);
        SPI.beginTransaction(SPISettings(400000, MSBFIRST, SPI_MODE0));
        for (int i = 0; i < 20; i++) SPI.transfer(0xFF);   // 160 clocks with CS high
        SPI.endTransaction();
        delay(250);
        freq = SD_FREQ_RECOVERY_HZ;
        pdrv = nextFreeDrive();
        _mounted = SD.begin(cs, SPI, freq, "/sd", SD_MAX_OPEN_FILES);
    }

    if (_mounted) {
        if (pdrv != 0xFF) {
            ff_diskio_register(pdrv, &kSingleSectorReadImpl);
            LOGF("[SD] Single-sector reads on drive %u\n", (unsigned)pdrv);
        } else {
            LOGLN("[SD] WARN: drive unknown, multi-sector reads left on");
        }
        LOGF("[SD] Mounted at %lu Hz, type %u, size: %lluMB\n",
             (unsigned long)freq, (unsigned)SD.cardType(), SD.totalBytes() / (1024 * 1024));
    } else {
        LOGLN("[SD] Mount failed");
    }
    return _mounted;
}

bool SDCard::fileExists(const char* path) {
    if (!_mounted) return false;
    return SD.exists(path);
}

bool SDCard::dirExists(const char* path) {
    if (!_mounted) return false;
    File f = SD.open(path);
    if (!f) return false;
    bool isDir = f.isDirectory();
    f.close();
    return isDir;
}

File SDCard::openRaw(const char* path) {
    if (!_mounted) return File();
    return SD.open(path, FILE_READ);
}

String SDCard::readFile(const char* path, size_t maxSize) {
    if (!_mounted) return "";
    File f = SD.open(path, FILE_READ);
    if (!f) return "";
    if (f.size() > maxSize) {
        LOGF("[SD] File too large: %s (%u bytes, max %u)\n", path, (unsigned)f.size(), (unsigned)maxSize);
        f.close();
        return "";
    }
    String content = f.readString();
    f.close();
    return content;
}

bool SDCard::writeFile(const char* path, const String& content) {
    if (!_mounted) return false;
    File f = SD.open(path, FILE_WRITE);
    if (!f) return false;
    size_t written = f.print(content);
    f.close();
    return written == content.length();
}

bool SDCard::writeAtomic(const char* path, const String& content) {
    if (!_mounted) return false;

    String tmp = String(path) + ".tmp";
    String bak = String(path) + ".bak";

    // Stage to tmp. Truncates if a stale tmp from a prior failed write exists.
    File f = SD.open(tmp.c_str(), FILE_WRITE);
    if (!f) {
        LOGF("[SD] writeAtomic: cannot open %s\n", tmp.c_str());
        return false;
    }
    size_t written = f.print(content);
    f.close();
    if (written != content.length()) {
        LOGF("[SD] writeAtomic: short write %u/%u\n",
                      (unsigned)written, (unsigned)content.length());
        SD.remove(tmp.c_str());
        return false;
    }

    // If a previous file exists, rotate it to .bak (replacing any older bak).
    if (SD.exists(path)) {
        if (SD.exists(bak.c_str())) SD.remove(bak.c_str());
        if (!SD.rename(path, bak.c_str())) {
            LOGF("[SD] writeAtomic: rename %s -> %s failed\n",
                          path, bak.c_str());
            SD.remove(tmp.c_str());
            return false;
        }
    }

    // Promote tmp to the live name.
    if (!SD.rename(tmp.c_str(), path)) {
        LOGF("[SD] writeAtomic: rename %s -> %s failed\n",
                      tmp.c_str(), path);
        // bak still exists from the previous step (or never existed) — leave
        // the world recoverable. boot fallback in ConfigManager will pick up
        // the bak.
        SD.remove(tmp.c_str());
        return false;
    }

    // Drop the now-redundant .bak. It was a transactional artifact: kept
    // only long enough to survive a power loss between the two renames
    // above. Steady state is just <path> with no shadow file. If this
    // remove fails (rare), the stale .bak is harmless — the next save's
    // step 2 will clean it before rotating again.
    SD.remove(bak.c_str());
    return true;
}

bool SDCard::appendFile(const char* path, const String& content) {
    if (!_mounted) return false;
    File f = SD.open(path, FILE_APPEND);
    if (!f) return false;
    size_t written = f.print(content);
    f.close();
    return written == content.length();
}

bool SDCard::mkdir(const char* path) {
    if (!_mounted) return false;
    return SD.mkdir(path);
}

bool SDCard::remove(const char* path) {
    if (!_mounted) return false;
    return SD.remove(path);
}

}  // namespace mclite
