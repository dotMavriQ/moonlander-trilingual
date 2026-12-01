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
//    AltGr + O = º (primeiro); AltGr + A = ª (primeira) is Swedish already.
// 5. ^ ~ ` on the Symbols layer come out straight away: Swedish makes them
//    dead keys, so a space is sent after them. (´ on Primary stays dead, for é.)
// 6. Layer keys glow in the colour of the layer they lead to (orange → Symbols,
//    pink → layer 2); on that layer itself they glow teal, the way back.

#include QMK_KEYBOARD_H
#include "oryx.h"
#include "keymap_swedish.h"

static uint16_t altgr_key_down; // C or O while its AltGr version is held

static bool is_dead_symbol(uint16_t keycode) {
    return keycode == SE_CIRC || keycode == SE_TILD || keycode == SE_GRV;
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    // 4. AltGr + C = ç / Ç, AltGr + O = º (AltGr + A = ª is already Swedish)
    if (keycode == KC_C || keycode == KC_O) {
        if (record->event.pressed && (get_mods() & MOD_BIT(KC_RIGHT_ALT))) {
            uint8_t mods  = get_mods();
            bool    shift = mods & MOD_MASK_SHIFT;
            clear_mods();
            if (keycode == KC_C) {
                tap_code16(RALT(KC_COMMA)); // dead cedilla on Swedish
                tap_code16(shift ? S(KC_C) : KC_C);
            } else {
                tap_code16(RALT(S(KC_A))); // º on Swedish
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

// Oryx's per-layer colours and its brightness-scaled HSV→RGB (both in keymap.c).
extern const uint8_t ledmap[][RGB_MATRIX_LED_COUNT][3];
RGB hsv_to_rgb_with_value(HSV hsv);

static RGB layer_rgb(uint8_t layer, uint8_t led) {
    HSV hsv = {pgm_read_byte(&ledmap[layer][led][0]), pgm_read_byte(&ledmap[layer][led][1]),
               pgm_read_byte(&ledmap[layer][led][2])};
    return hsv_to_rgb_with_value(hsv);
}

// What a key really does right now: the top active layer that isn't transparent.
static uint16_t effective_keycode(uint8_t row, uint8_t col) {
    for (int8_t l = get_highest_layer(layer_state); l >= 0; l--) {
        if (l > 0 && !layer_state_is(l)) continue;
        uint16_t kc = keymap_key_to_keycode(l, (keypos_t){.row = row, .col = col});
        if (kc != KC_TRANSPARENT) return kc;
    }
    return KC_NO;
}

// Layer a key switches to, or -1 if it isn't a layer key.
static int8_t layer_key_target(uint16_t kc) {
    if (IS_QK_LAYER_TAP(kc)) return QK_LAYER_TAP_GET_LAYER(kc);
    if (IS_QK_MOMENTARY(kc)) return QK_MOMENTARY_GET_LAYER(kc);
    if (IS_QK_TOGGLE_LAYER(kc)) return QK_TOGGLE_LAYER_GET_LAYER(kc);
    return -1;
}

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

            // 2. Dark keys on upper layers where the key falls through.
            if (layer > 0 && key_is(row, col, layer, KC_TRANSPARENT)) {
                rgb_matrix_set_color(led, 0, 0, 0);
            }

            // 6. Layer keys glow in the colour of where they take you
            //    (on the layer they lead to, they show the Primary colour: the way back).
            int8_t target = layer_key_target(effective_keycode(row, col));
            if (target >= 0) {
                RGB c = layer_rgb(target == layer ? 0 : target, led);
                rgb_matrix_set_color(led, c.r, c.g, c.b);
            }

            // 3. Caps Word indicator (keys found on Primary, so it follows the layout).
            if (is_caps_word_on() &&
                (key_is(row, col, 0, CW_TOGG) || is_shift_key(row, col))) {
                rgb_matrix_set_color(led, CAPS_WORD_RGB);
            }
        }
    }
}
