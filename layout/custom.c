// custom.c: QMK code on top of the Oryx export, for what Oryx cannot do.
// Lives only on branch `main`; `ml fetch` never touches this file.
// Pulled in via `SRC += custom.c` in rules.mk.
//
// 1. Layer colours always on: even if "toggle layer colours" was ever pressed
//    (that flag is stored in EEPROM), the Oryx layer colours are drawn anyway.
// 2. Caps Word: the Caps Word key and both Shift keys glow red while it is on.
// 3. Portuguese (pt-PT) on the Swedish layout:
//    AltGr + C = ç, AltGr + Shift + C = Ç (the Swedish layout's dead cedilla, AltGr + comma,
//    followed by c / C). AltGr + O = º. AltGr + A = ª is in the Swedish layout already.
// 4. ^ ~ ` on the Symbols layer come out straight away: the Swedish layout makes them
//    dead keys, so a space is sent after them. (´ on Primary stays dead, for é.)
//
// Per-key colours (layer keys in their target layer's colour, unused keys off) are set
// in Oryx itself, so they show on the shared layout page.

#include QMK_KEYBOARD_H
#include "oryx.h"
#include "keymap_swedish.h"

static uint16_t altgr_key_down; // C or O while its AltGr version is held

static bool is_dead_symbol(uint16_t keycode) {
    return keycode == SE_CIRC || keycode == SE_TILD || keycode == SE_GRV;
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    // 3. AltGr + C = ç / Ç, AltGr + O = º
    if (keycode == KC_C || keycode == KC_O) {
        if (record->event.pressed && (get_mods() & MOD_BIT(KC_RIGHT_ALT))) {
            uint8_t mods  = get_mods();
            bool    shift = mods & MOD_MASK_SHIFT;
            clear_mods();
            if (keycode == KC_C) {
                tap_code16(RALT(KC_COMMA)); // dead cedilla on the Swedish layout
                tap_code16(shift ? S(KC_C) : KC_C);
            } else {
                tap_code16(RALT(S(KC_A))); // º on the Swedish layout
            }
            set_mods(mods);
            altgr_key_down = keycode;
            return false;
        }
        if (!record->event.pressed && altgr_key_down == keycode) {
            altgr_key_down = 0;
            return false;
        }
    }
    // 4. Dead-key symbols without the dead-key wait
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

// Runs once per frame, after the whole frame is drawn: first Oryx's own hook
// (rgb_matrix_indicators_user, which paints the layer colour on every key),
// then our overlay on top of it. (The _advanced_ hook runs per chunk of LEDs,
// and Oryx repaints all of them afterwards, which hid most of our colours.)
static void overlay(uint8_t led_min, uint8_t led_max);

bool rgb_matrix_indicators_kb(void) {
    if (!rgb_matrix_indicators_user()) return false; // false = live training owns the LEDs
    if (rawhid_state.rgb_control) return true;
    overlay(0, RGB_MATRIX_LED_COUNT);
    return true;
}

static void overlay(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);

    // 1. Draw the layer colour even when the EEPROM "layer colours off" flag is set.
    if (keyboard_config.disable_layer_led && layer <= 2) {
        set_layer_color(layer);
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED || led < led_min || led >= led_max) continue;

            // 2. Caps Word indicator (keys found on Primary, so it follows the layout).
            if (is_caps_word_on() &&
                (key_is(row, col, 0, CW_TOGG) || is_shift_key(row, col))) {
                rgb_matrix_set_color(led, CAPS_WORD_RGB);
            }
        }
    }
}
