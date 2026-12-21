#pragma once

#include <stddef.h>
#include <stdint.h>

// Key layout of the T-Watch chat keyboard (#65). LVGL's stock layout puts up to
// 12 keys in a row, about 35 px each on this screen; this one never exceeds 10.
//
// Plain data with no LVGL behind it, so the native tests can check it. Icon
// strings repeat LV_SYMBOL_*; ChatScreen.cpp asserts that they still match.
namespace mclite {
namespace chatkbd {

#define CHATKBD_SYM_BACKSPACE "\xEF\x95\x9A"
#define CHATKBD_SYM_CLOSE     "\xEF\x84\x9C"   // keyboard icon: hides the keyboard
#define CHATKBD_SYM_LEFT      "\xEF\x81\x93"
#define CHATKBD_SYM_RIGHT     "\xEF\x81\x94"
#define CHATKBD_SYM_OK        "\xEF\x80\x8C"

enum class KeyKind : uint8_t {
    CHAR,    // types its label, with an enlarged popover while pressed
    SPACE,   // types a space, no popover
    FN,      // control key, drawn in the muted style
    GAP,     // invisible spacer: keeps the bottom row out of the rounded corners
    BREAK,   // end of row, not a key
};

struct Key {
    const char* text;
    uint8_t     width;   // relative units, ROW_UNITS per row
    KeyKind     kind;
};

constexpr int ROW_UNITS = 20;
constexpr int MAX_KEYS_PER_ROW = 10;

#define K(c)       {c, 2, KeyKind::CHAR}
#define FN(s, w)   {s, w, KeyKind::FN}
#define SPACE(w)   {" ", w, KeyKind::SPACE}
#define GAP(w)     {"gap", w, KeyKind::GAP}
#define BREAK_ROW  {"\n", 0, KeyKind::BREAK}

// The nine-key middle row shares the full width, so its keys are slightly wider.
constexpr Key LOWER[] = {
    K("q"), K("w"), K("e"), K("r"), K("t"), K("y"), K("u"), K("i"), K("o"), K("p"), BREAK_ROW,
    K("a"), K("s"), K("d"), K("f"), K("g"), K("h"), K("j"), K("k"), K("l"), BREAK_ROW,
    FN("ABC", 3), K("z"), K("x"), K("c"), K("v"), K("b"), K("n"), K("m"), FN(CHATKBD_SYM_BACKSPACE, 3), BREAK_ROW,
    GAP(2), FN("1#", 3), FN(CHATKBD_SYM_CLOSE, 2), K(","), SPACE(4), K("."), FN(CHATKBD_SYM_OK, 3), GAP(2),
};

constexpr Key UPPER[] = {
    K("Q"), K("W"), K("E"), K("R"), K("T"), K("Y"), K("U"), K("I"), K("O"), K("P"), BREAK_ROW,
    K("A"), K("S"), K("D"), K("F"), K("G"), K("H"), K("J"), K("K"), K("L"), BREAK_ROW,
    FN("abc", 3), K("Z"), K("X"), K("C"), K("V"), K("B"), K("N"), K("M"), FN(CHATKBD_SYM_BACKSPACE, 3), BREAK_ROW,
    GAP(2), FN("1#", 3), FN(CHATKBD_SYM_CLOSE, 2), K(","), SPACE(4), K("."), FN(CHATKBD_SYM_OK, 3), GAP(2),
};

// Five rows, so everything the stock keyboard could type fits on a single page.
constexpr Key SYMBOLS[] = {
    K("1"), K("2"), K("3"), K("4"), K("5"), K("6"), K("7"), K("8"), K("9"), K("0"), BREAK_ROW,
    K("@"), K("#"), K("&"), K("/"), K("-"), K("_"), K(":"), K(";"), K("!"), K("?"), BREAK_ROW,
    K("+"), K("*"), K("="), K("%"), K("("), K(")"), K("["), K("]"), K("{"), K("}"), BREAK_ROW,
    K("<"), K(">"), K("\\"), K("$"), K("\""), K("'"), K("~"), K("^"), FN(CHATKBD_SYM_BACKSPACE, 4), BREAK_ROW,
    GAP(2), FN("abc", 2), FN(CHATKBD_SYM_CLOSE, 2), FN(CHATKBD_SYM_LEFT, 2), K(","), SPACE(2), K("."),
    FN(CHATKBD_SYM_RIGHT, 2), FN(CHATKBD_SYM_OK, 2), GAP(2),
};

#undef K
#undef FN
#undef SPACE
#undef GAP
#undef BREAK_ROW

constexpr size_t LOWER_LEN   = sizeof(LOWER) / sizeof(LOWER[0]);
constexpr size_t UPPER_LEN   = sizeof(UPPER) / sizeof(UPPER[0]);
constexpr size_t SYMBOLS_LEN = sizeof(SYMBOLS) / sizeof(SYMBOLS[0]);

// Room for the largest page plus LVGL's terminating "".
constexpr size_t MAX_MAP_LEN = SYMBOLS_LEN + 1;
static_assert(LOWER_LEN < MAX_MAP_LEN && UPPER_LEN < MAX_MAP_LEN, "MAX_MAP_LEN too small");

}  // namespace chatkbd
}  // namespace mclite
