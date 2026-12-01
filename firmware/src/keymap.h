#pragma once
#include <Keyboard.h>
#include "config.h"

constexpr uint16_t KC_NONE     = 0x0000;
constexpr uint16_t KC_FN       = 0xF001;
constexpr uint16_t KC_RGB_MODE = 0xF002;
constexpr uint16_t KC_RGB_BR_U = 0xF003;
constexpr uint16_t KC_RGB_BR_D = 0xF004;
constexpr uint16_t KC_OLED_TOG = 0xF005;

constexpr uint16_t KC_MUTE     = 0xF101;
constexpr uint16_t KC_VOL_DN   = 0xF102;
constexpr uint16_t KC_VOL_UP   = 0xF103;
constexpr uint16_t KC_PLAY     = 0xF104;
constexpr uint16_t KC_PREV     = 0xF105;
constexpr uint16_t KC_NEXT     = 0xF106;

static const uint16_t KEYMAP_BASE[NUM_ROWS][NUM_COLS] = {
    { KEY_ESC,        KEY_F1,       KEY_F2,       KEY_F3,  KEY_F4,  KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9,        KEY_F10, KEY_F11,        KEY_F12,        KEY_PRINT_SCREEN, KEY_DELETE },
    { '`',            '1',          '2',          '3',     '4',     '5',    '6',    '7',    '8',    '9',           '0',     '-',            '=',            KEY_BACKSPACE,    KEY_HOME },
    { KEY_TAB,        'q',          'w',          'e',     'r',     't',    'y',    'u',    'i',    'o',           'p',     '[',            ']',            '\\',             KEY_PAGE_UP },
    { KEY_CAPS_LOCK,  'a',          's',          'd',     'f',     'g',    'h',    'j',    'k',    'l',           ';',     '\'',           KEY_RETURN,     KC_NONE,          KEY_PAGE_DOWN },
    { KEY_LEFT_SHIFT, 'z',          'x',          'c',     'v',     'b',    'n',    'm',    ',',    '.',           '/',     KEY_RIGHT_SHIFT,KC_NONE,        KEY_UP_ARROW,     KEY_END },
    { KEY_LEFT_CTRL,  KEY_LEFT_GUI, KEY_LEFT_ALT, KC_NONE, KC_NONE, ' ',    KC_NONE,KC_NONE,KC_NONE,KEY_RIGHT_ALT, KC_FN,   KEY_RIGHT_CTRL, KEY_LEFT_ARROW, KEY_DOWN_ARROW,   KEY_RIGHT_ARROW }
};

static const uint16_t KEYMAP_FN[NUM_ROWS][NUM_COLS] = {
    { KC_OLED_TOG, KC_MUTE, KC_VOL_DN, KC_VOL_UP, KC_NONE, KC_PREV,     KC_PLAY, KC_NEXT, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KEY_INSERT,  KEY_PAUSE },
    { KC_NONE,     KC_NONE, KC_NONE,   KC_NONE,   KC_NONE, KC_NONE,     KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE,     KC_NONE },
    { KC_NONE,     KC_NONE, KC_NONE,   KC_NONE,   KC_NONE, KC_NONE,     KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE,     KC_NONE },
    { KC_NONE,     KC_NONE, KC_NONE,   KC_NONE,   KC_NONE, KC_NONE,     KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE,     KC_NONE },
    { KC_NONE,     KC_NONE, KC_NONE,   KC_NONE,   KC_NONE, KC_NONE,     KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_RGB_BR_U, KC_NONE },
    { KC_NONE,     KC_NONE, KC_NONE,   KC_NONE,   KC_NONE, KC_RGB_MODE, KC_NONE, KC_NONE, KC_NONE, KC_NONE, KC_FN,   KC_NONE, KC_NONE, KC_RGB_BR_D, KC_NONE }
};

static const int8_t LED_INDEX[NUM_ROWS][NUM_COLS] = {
    {  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14 },
    { 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29 },
    { 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44 },
    { 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, -1, 58 },
    { 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, -1, 71, 72 },
    { 73, 74, 75, -1, -1, 76, -1, -1, -1, 77, 78, 79, 80, 81, 82 }
};
