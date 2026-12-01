// custom.c — QMK extras on top of the Oryx export (Linear: DOT-40).
// Lives only on branch `main`; `ml fetch` never touches this file.
// Pulled in via `SRC += custom.c` in rules.mk.
//
// 1. Layer colours always on: even if "toggle layer colours" was ever pressed
//    (that flag is stored in EEPROM), the Oryx layer colour is drawn anyway.
// 2. On every layer above Primary, keys that do nothing there (transparent)
//    go dark, so only the keys that matter on that layer light up.
// 3. Caps Word: the Caps Word key and both Shift keys glow red while it's on.

#include QMK_KEYBOARD_H
#include "oryx.h"

void set_layer_color(int layer); // defined by Oryx in keymap.c

#define CAPS_WORD_RGB 255, 0, 0

static bool key_is(uint8_t row, uint8_t col, uint8_t layer, uint16_t keycode) {
    return keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col}) == keycode;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (rawhid_state.rgb_control) {
        return true; // Oryx/Keymapp live training owns the LEDs right now
    }

    uint8_t layer = get_highest_layer(layer_state);

    // 1. Draw the layer colour even when the EEPROM "layer colours off" flag is set.
    if (keyboard_config.disable_layer_led && layer <= 2) {
        set_layer_color(layer);
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED || led < led_min || led >= led_max) continue;

            // 2. Dark keys on upper layers where the key falls through.
            if (layer > 0 && key_is(row, col, layer, KC_TRANSPARENT)) {
                rgb_matrix_set_color(led, 0, 0, 0);
            }

            // 3. Caps Word indicator (keys found on Primary, so it follows the layout).
            if (is_caps_word_on() &&
                (key_is(row, col, 0, CW_TOGG) || key_is(row, col, 0, KC_LEFT_SHIFT) ||
                 key_is(row, col, 0, KC_RIGHT_SHIFT))) {
                rgb_matrix_set_color(led, CAPS_WORD_RGB);
            }
        }
    }
    return false;
}
