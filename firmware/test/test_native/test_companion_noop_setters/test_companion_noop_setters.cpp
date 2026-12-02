#include <unity.h>
#include "companion/CompanionNoopSetters.h"

#include <cstring>
#include <vector>

using namespace mclite;

void setUp() {}
void tearDown() {}

static std::vector<uint8_t> latlonFrame(int32_t lat, int32_t lon, bool withAlt) {
    std::vector<uint8_t> f(withAlt ? 13 : 9, 0);
    f[0] = 14;  // CMD_SET_ADVERT_LATLON
    memcpy(&f[1], &lat, 4);
    memcpy(&f[5], &lon, 4);
    if (withAlt) { int32_t alt = 123; memcpy(&f[9], &alt, 4); }
    return f;
}

// ---- SET_ADVERT_LATLON ----

void test_latlon_zero_is_noop() {
    auto f = latlonFrame(0, 0, false);
    TEST_ASSERT_TRUE(isNoopSetAdvertLatLon(f.data(), f.size()));
}

void test_latlon_zero_with_altitude_is_noop() {
    auto f = latlonFrame(0, 0, true);   // altitude is ignored, as in MeshCore
    TEST_ASSERT_TRUE(isNoopSetAdvertLatLon(f.data(), f.size()));
}

void test_latlon_real_location_is_refused() {
    auto f = latlonFrame(51434000, 6762000, false);   // Duisburg, 1e6 scale
    TEST_ASSERT_FALSE(isNoopSetAdvertLatLon(f.data(), f.size()));
}

void test_latlon_only_one_axis_changed_is_refused() {
    auto a = latlonFrame(1, 0, false);
    auto b = latlonFrame(0, -1, false);
    TEST_ASSERT_FALSE(isNoopSetAdvertLatLon(a.data(), a.size()));
    TEST_ASSERT_FALSE(isNoopSetAdvertLatLon(b.data(), b.size()));
}

void test_latlon_short_frame_is_not_noop() {
    auto f = latlonFrame(0, 0, false);
    TEST_ASSERT_FALSE(isNoopSetAdvertLatLon(f.data(), 8));
    TEST_ASSERT_FALSE(isNoopSetAdvertLatLon(f.data(), 1));
}

// ---- SET_OTHER_PARAMS ----

void test_other_full_unchanged_is_noop() {
    uint8_t f[] = {38, 1, 0, 0, 0};
    TEST_ASSERT_TRUE(isNoopSetOtherParams(f, sizeof(f)));
}

void test_other_short_forms_unchanged_are_noop() {
    uint8_t f[] = {38, 1, 0, 0, 0};
    TEST_ASSERT_TRUE(isNoopSetOtherParams(f, 2));   // manual_add only (pre-v5 app)
    TEST_ASSERT_TRUE(isNoopSetOtherParams(f, 3));   // + telemetry
    TEST_ASSERT_TRUE(isNoopSetOtherParams(f, 4));   // + loc policy
}

void test_other_extra_trailing_bytes_ignored() {
    uint8_t f[] = {38, 1, 0, 0, 0, 0xFF};
    TEST_ASSERT_TRUE(isNoopSetOtherParams(f, sizeof(f)));
}

void test_other_auto_add_is_refused() {
    uint8_t f[] = {38, 0, 0, 0, 0};
    TEST_ASSERT_FALSE(isNoopSetOtherParams(f, sizeof(f)));
}

void test_other_telemetry_change_is_refused() {
    uint8_t f[] = {38, 1, 0x01, 0, 0};
    TEST_ASSERT_FALSE(isNoopSetOtherParams(f, sizeof(f)));
}

void test_other_loc_policy_change_is_refused() {
    uint8_t f[] = {38, 1, 0, 1, 0};
    TEST_ASSERT_FALSE(isNoopSetOtherParams(f, sizeof(f)));
}

void test_other_multi_acks_change_is_refused() {
    uint8_t f[] = {38, 1, 0, 0, 1};
    TEST_ASSERT_FALSE(isNoopSetOtherParams(f, sizeof(f)));
}

void test_other_empty_frame_is_not_noop() {
    uint8_t f[] = {38};
    TEST_ASSERT_FALSE(isNoopSetOtherParams(f, sizeof(f)));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_latlon_zero_is_noop);
    RUN_TEST(test_latlon_zero_with_altitude_is_noop);
    RUN_TEST(test_latlon_real_location_is_refused);
    RUN_TEST(test_latlon_only_one_axis_changed_is_refused);
    RUN_TEST(test_latlon_short_frame_is_not_noop);
    RUN_TEST(test_other_full_unchanged_is_noop);
    RUN_TEST(test_other_short_forms_unchanged_are_noop);
    RUN_TEST(test_other_extra_trailing_bytes_ignored);
    RUN_TEST(test_other_auto_add_is_refused);
    RUN_TEST(test_other_telemetry_change_is_refused);
    RUN_TEST(test_other_loc_policy_change_is_refused);
    RUN_TEST(test_other_multi_acks_change_is_refused);
    RUN_TEST(test_other_empty_frame_is_not_noop);
    return UNITY_END();
}
