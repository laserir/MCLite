#include "SDCard.h"
#include "util/log.h"
#include "hal/boards/board.h"
#include <SPI.h>
#include <Arduino.h>

namespace mclite {

SDCard& SDCard::instance() {
    static SDCard inst;
    return inst;
}

// SD SPI clock. 25 MHz was unreliable on some SDHC cards (#54): one Lexar 32 GB card
// failed to mount, and a Gigastone 8 GB card mounted and wrote config.json correctly but
// read it back garbled in the same boot. Reads fail first at high clocks because the SD
// pins go through the ESP32-S3 GPIO matrix (not the fast IOMUX SPI pins) and, on the
// T-Deck, share the bus with the display and LoRa. 10 MHz leaves margin; 4 MHz is a
// last-resort retry when a card won't mount at all.
static constexpr uint32_t SD_FREQ_HZ          = 10000000;
static constexpr uint32_t SD_FREQ_FALLBACK_HZ =  4000000;
// SD.begin's 5th argument is the max number of simultaneously open files (not a retry
// count). MCLite never holds two SD files open at once.
static constexpr uint8_t  SD_MAX_OPEN_FILES   = 1;

bool SDCard::init() {
#ifdef PLATFORM_TDECK
    // T-Deck shares SPI between display, SD, LoRa — deassert TFT + LoRa CS
    pinMode(TDECK_LORA_CS, OUTPUT);
    digitalWrite(TDECK_LORA_CS, HIGH);
    pinMode(TDECK_TFT_CS, OUTPUT);
    digitalWrite(TDECK_TFT_CS, HIGH);

    SPI.begin(TDECK_SPI_SCK, TDECK_SPI_MISO, TDECK_SPI_MOSI, TDECK_SD_CS);
    const uint8_t cs = TDECK_SD_CS;
#elif defined(PLATFORM_TWATCH)
    // T-Watch's display is on a separate QSPI bus — only LoRa shares SPI
    pinMode(TWATCH_LORA_CS, OUTPUT);
    digitalWrite(TWATCH_LORA_CS, HIGH);

    SPI.begin(TWATCH_SPI_SCK, TWATCH_SPI_MISO, TWATCH_SPI_MOSI, TWATCH_SD_CS);
    const uint8_t cs = TWATCH_SD_CS;
#endif
    uint32_t freq = SD_FREQ_HZ;
    _mounted = SD.begin(cs, SPI, freq, "/sd", SD_MAX_OPEN_FILES);
    if (!_mounted) {
        SD.end();
        freq = SD_FREQ_FALLBACK_HZ;
        LOGF("[SD] Mount failed at %lu Hz, retrying at %lu Hz\n",
             (unsigned long)SD_FREQ_HZ, (unsigned long)freq);
        _mounted = SD.begin(cs, SPI, freq, "/sd", SD_MAX_OPEN_FILES);
    }
    if (_mounted) {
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
