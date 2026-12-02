#pragma once

// Setters MCLite refuses by design, but must accept when they change nothing (#55).
//
// The MeshCore phone app's Settings "Save" re-sends every field, including the advert
// location (CMD_SET_ADVERT_LATLON) and the "other params" (CMD_SET_OTHER_PARAMS), even
// when the user didn't touch them. It stops at the first error, so refusing an
// unchanged field blocked the name/radio/TX-power changes MCLite does support.
//
// So: if the app writes back exactly what RESP_CODE_SELF_INFO reported, reply OK and do
// nothing. Any real change is still refused (location is GPS-based, contacts are
// manual-add, telemetry is per-contact).
//
// Header-only and dependency-free so it can be unit tested natively.

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace mclite {
namespace companion_selfinfo {
// Values reported in RESP_CODE_SELF_INFO (CompanionService::cmdAppStart).
constexpr int32_t ADV_LAT          = 0;   // MCLite does not report a fixed location
constexpr int32_t ADV_LON          = 0;
constexpr uint8_t MULTI_ACKS       = 0;
constexpr uint8_t ADVERT_LOC_POLICY = 0;
constexpr uint8_t TELEMETRY_MODES  = 0;
constexpr uint8_t MANUAL_ADD       = 1;   // contacts are curated, never auto-added
}  // namespace companion_selfinfo

// CMD_SET_ADVERT_LATLON frame: [0]=cmd [1..4]=lat i32 [5..8]=lon i32 [9..12]=alt (optional,
// ignored, as in MeshCore). True when the frame is well-formed and sets the reported 0,0.
inline bool isNoopSetAdvertLatLon(const uint8_t* frame, size_t len) {
    if (len < 9) return false;
    int32_t lat, lon;
    memcpy(&lat, &frame[1], 4);
    memcpy(&lon, &frame[5], 4);
    return lat == companion_selfinfo::ADV_LAT && lon == companion_selfinfo::ADV_LON;
}

// CMD_SET_OTHER_PARAMS frame: [0]=cmd [1]=manual_add, then optional [2]=telemetry mode
// bits, [3]=advert_loc_policy, [4]=multi_acks. True when every byte present matches.
inline bool isNoopSetOtherParams(const uint8_t* frame, size_t len) {
    if (len < 2) return false;
    if (frame[1] != companion_selfinfo::MANUAL_ADD) return false;
    if (len >= 3 && frame[2] != companion_selfinfo::TELEMETRY_MODES) return false;
    if (len >= 4 && frame[3] != companion_selfinfo::ADVERT_LOC_POLICY) return false;
    if (len >= 5 && frame[4] != companion_selfinfo::MULTI_ACKS) return false;
    return true;
}

}  // namespace mclite
