#include <Arduino.h>
#include <unity.h>
#include <string.h>

#include "ui/ChatKeyboardLayout.h"

using namespace mclite::chatkbd;

void setUp() {}
void tearDown() {}

struct Page { const char* name; const Key* keys; size_t len; };
static const Page PAGES[] = {
    {"lower", LOWER, LOWER_LEN}, {"upper", UPPER, UPPER_LEN}, {"symbols", SYMBOLS, SYMBOLS_LEN},
};

static int countOn(const Page& p, const char* text) {
    int n = 0;
    for (size_t i = 0; i < p.len; i++) if (strcmp(p.keys[i].text, text) == 0) n++;
    return n;
}

void test_no_row_has_more_than_ten_keys() {
    for (const auto& p : PAGES) {
        int n = 0;
        for (size_t i = 0; i < p.len; i++) {
            if (p.keys[i].kind == KeyKind::BREAK) { n = 0; continue; }
            TEST_ASSERT_LESS_OR_EQUAL_INT_MESSAGE(MAX_KEYS_PER_ROW, ++n, p.name);
        }
    }
}

// Only the nine-key letter row may differ: it spreads over the full width.
void test_rows_fill_the_width() {
    for (const auto& p : PAGES) {
        int units = 0, keys = 0;
        for (size_t i = 0; i <= p.len; i++) {
            if (i == p.len || p.keys[i].kind == KeyKind::BREAK) {
                TEST_ASSERT_EQUAL_INT_MESSAGE(keys == 9 && units == 18 ? 18 : ROW_UNITS, units, p.name);
                units = keys = 0;
                continue;
            }
            units += p.keys[i].width;
            keys++;
        }
    }
}

// LVGL reads an empty string as the end of the map, and stores widths in 4 bits.
void test_keys_are_valid_for_lvgl() {
    for (const auto& p : PAGES) {
        for (size_t i = 0; i < p.len; i++) {
            const Key& k = p.keys[i];
            TEST_ASSERT_TRUE_MESSAGE(k.text[0] != '\0', p.name);
            TEST_ASSERT_EQUAL_MESSAGE(k.kind == KeyKind::BREAK, strcmp(k.text, "\n") == 0, p.name);
            if (k.kind != KeyKind::BREAK) TEST_ASSERT_TRUE_MESSAGE(k.width >= 1 && k.width <= 15, p.name);
            if (k.kind == KeyKind::CHAR)  TEST_ASSERT_EQUAL_MESSAGE(1, strlen(k.text), p.name);
        }
    }
}

// The display corners are rounded, so the outer ends of the bottom row stay empty.
void test_bottom_row_clears_the_corners() {
    for (const auto& p : PAGES) {
        size_t first = p.len;
        while (first > 0 && p.keys[first - 1].kind != KeyKind::BREAK) first--;
        TEST_ASSERT_TRUE_MESSAGE(p.keys[first].kind == KeyKind::GAP, p.name);
        TEST_ASSERT_TRUE_MESSAGE(p.keys[p.len - 1].kind == KeyKind::GAP, p.name);
        TEST_ASSERT_EQUAL_MESSAGE(p.keys[first].width, p.keys[p.len - 1].width, p.name);
    }
}

void test_every_page_has_the_essential_keys() {
    for (const auto& p : PAGES) {
        for (const char* k : {CHATKBD_SYM_BACKSPACE, CHATKBD_SYM_CLOSE, CHATKBD_SYM_OK, " ", ",", "."}) {
            TEST_ASSERT_EQUAL_INT_MESSAGE(1, countOn(p, k), p.name);
        }
    }
}

void test_every_page_can_be_reached_and_left() {
    TEST_ASSERT_EQUAL_INT(1, countOn(PAGES[0], "ABC"));
    TEST_ASSERT_EQUAL_INT(1, countOn(PAGES[0], "1#"));
    TEST_ASSERT_EQUAL_INT(1, countOn(PAGES[1], "abc"));
    TEST_ASSERT_EQUAL_INT(1, countOn(PAGES[1], "1#"));
    TEST_ASSERT_EQUAL_INT(1, countOn(PAGES[2], "abc"));
}

// Everything LVGL's stock keyboard could type must still be typable, once per page.
void test_no_character_lost_from_the_stock_keyboard() {
    const char* expect[] = {
        "abcdefghijklmnopqrstuvwxyz", "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        "1234567890+&/*=%!?#<>\\@$(){}[];\"'_-:.,",
    };
    for (int i = 0; i < 3; i++) {
        for (const char* c = expect[i]; *c; c++) {
            const char s[2] = {*c, '\0'};
            TEST_ASSERT_EQUAL_INT_MESSAGE(1, countOn(PAGES[i], s), s);
        }
    }
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_no_row_has_more_than_ten_keys);
    RUN_TEST(test_rows_fill_the_width);
    RUN_TEST(test_keys_are_valid_for_lvgl);
    RUN_TEST(test_bottom_row_clears_the_corners);
    RUN_TEST(test_every_page_has_the_essential_keys);
    RUN_TEST(test_every_page_can_be_reached_and_left);
    RUN_TEST(test_no_character_lost_from_the_stock_keyboard);
    return UNITY_END();
}
