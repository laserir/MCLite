#include <unity.h>
#include "../../../src/util/battery_text.h"

using namespace mclite;

void setUp() {}
void tearDown() {}

static char buf[16];

void test_off_is_empty() {
    strcpy(buf, "x");
    formatBatteryText("off", 77, 3920, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("", buf);
}

void test_unknown_mode_is_empty() {
    strcpy(buf, "x");
    formatBatteryText("bogus", 77, 3920, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("", buf);
}

void test_percent() {
    formatBatteryText("percent", 77, 3920, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("77%", buf);
    formatBatteryText("percent", 100, 4200, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("100%", buf);
}

void test_voltage() {
    formatBatteryText("voltage", 77, 3920, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("3.92V", buf);
}

void test_voltage_pads_and_rounds() {
    formatBatteryVoltage(4049, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("4.05V", buf);
    formatBatteryVoltage(4004, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("4.00V", buf);
    formatBatteryVoltage(3996, buf, sizeof(buf));   // carries into the volts
    TEST_ASSERT_EQUAL_STRING("4.00V", buf);
    formatBatteryVoltage(0, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("0.00V", buf);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_off_is_empty);
    RUN_TEST(test_unknown_mode_is_empty);
    RUN_TEST(test_percent);
    RUN_TEST(test_voltage);
    RUN_TEST(test_voltage_pads_and_rounds);
    return UNITY_END();
}
