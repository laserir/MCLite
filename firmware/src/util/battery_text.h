#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace mclite {

// "3.92V" from millivolts, rounded to 10 mV.
inline void formatBatteryVoltage(uint16_t mv, char* out, size_t len) {
    const unsigned cv = ((unsigned)mv + 5) / 10;
    snprintf(out, len, "%u.%02uV", cv / 100, cv % 100);
}

// Text shown next to the status-bar battery icon for display.battery_text:
// "percent" -> "77%", "voltage" -> "3.92V", anything else -> "".
inline void formatBatteryText(const char* mode, uint8_t pct, uint16_t mv, char* out, size_t len) {
    if (!strcmp(mode, "percent"))      snprintf(out, len, "%u%%", (unsigned)pct);
    else if (!strcmp(mode, "voltage")) formatBatteryVoltage(mv, out, len);
    else if (len)                      out[0] = '\0';
}

}  // namespace mclite
