// custom.c — QMK extras on top of the Oryx export (Linear: DOT-40).
// Lives only on branch `main`; `ml fetch` never touches this file.
// Pulled in via `SRC += custom.c` in rules.mk.
//
// 1. Layer colours always on: even if "toggle layer colours" was ever pressed
//    (that flag is stored in EEPROM), the Oryx layer colour is drawn anyway.
// 2. On every layer above Primary, keys that do nothing there (transparent)
//    go dark, so only the keys that matter on that layer light up.
// 3. Caps Word: the Caps Word key and both Shift keys glow red while it's on.
// 4. AltGr + C = ç, AltGr + Shift + C = Ç (pt-PT cedilla). On the Swedish
//    layout that's AltGr+, (dead cedilla) followed by c / C.
// 5. ^ ~ ` on the Symbols layer come out straight away: Swedish makes them
//    dead keys, so a space is sent after them. (´ on Primary stays dead, for é.)

#include QMK_KEYBOARD_H
#include "oryx.h"
#include "keymap_swedish.h"

static bool cedilla_down;

static bool is_dead_symbol(uint16_t keycode) {
    return keycode == SE_CIRC || keycode == SE_TILD || keycode == SE_GRV;
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    // 4. Cedilla
    if (keycode == KC_C) {
        if (record->event.pressed && (get_mods() & MOD_BIT(KC_RIGHT_ALT))) {
            uint8_t mods  = get_mods();
            bool    shift = mods & MOD_MASK_SHIFT;
            clear_mods();
            tap_code16(RALT(KC_COMMA)); // dead cedilla on Swedish
            tap_code16(shift ? S(KC_C) : KC_C);
            set_mods(mods);
            cedilla_down = true;
            return false;
        }
        if (!record->event.pressed && cedilla_down) {
            cedilla_down = false;
            return false;
        }
    }
    // 5. Dead-key symbols without the dead-key wait
    if (is_dead_symbol(keycode)) {
        if (record->event.pressed) {
            tap_code16(keycode);
            tap_code(KC_SPACE);
        }
        return false;
    }
    return true;
}

void set_layer_color(int layer); // defined by Oryx in keymap.c

#define CAPS_WORD_RGB 255, 0, 0

static bool key_is(uint8_t row, uint8_t col, uint8_t layer, uint16_t keycode) {
    return keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col}) == keycode;
}

// A Shift key: plain Shift, or a tap/hold key whose hold is Shift (e.g. ' / Right Shift).
static bool is_shift_key(uint8_t row, uint8_t col) {
    uint16_t kc = keymap_key_to_keycode(0, (keypos_t){.row = row, .col = col});
    if (kc == KC_LEFT_SHIFT || kc == KC_RIGHT_SHIFT) return true;
    return IS_QK_MOD_TAP(kc) && (QK_MOD_TAP_GET_MODS(kc) & MOD_LSFT) &&
           !(QK_MOD_TAP_GET_MODS(kc) & (MOD_LCTL | MOD_LALT | MOD_LGUI));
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
                (key_is(row, col, 0, CW_TOGG) || is_shift_key(row, col))) {
                rgb_matrix_set_color(led, CAPS_WORD_RGB);
            }
        }
    }
    return false;
}
