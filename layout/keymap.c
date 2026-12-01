#include QMK_KEYBOARD_H
#include "version.h"
#include "i18n.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

enum custom_keycodes {
  RGB_SLD = ZSA_SAFE_RANGE,
  HSV_0_245_245,
  HSV_74_255_206,
  HSV_152_255_255,
};




const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_moonlander(
    KC_EQUAL,       KC_1,           KC_2,           KC_3,           KC_4,           KC_5,           KC_LEFT,                                        KC_RIGHT,       KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           KC_MINUS,       
    KC_DELETE,      KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,           TG(1),                                          TG(1),          KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           SE_AA,          
    KC_BSPC,        KC_A,           KC_S,           KC_D,           KC_F,           KC_G,           KC_HYPR,                                                                        KC_MEH,         KC_H,           KC_J,           KC_K,           KC_L,           LT(2, SE_OSLH), MT(MOD_LGUI, SE_ADIA),
    KC_LEFT_SHIFT,  MT(MOD_LCTL, KC_Z),KC_X,           KC_C,           KC_V,           KC_B,                                           KC_N,           KC_M,           KC_COMMA,       KC_DOT,         KC_SLASH,       MT(MOD_RSFT, SE_APOS),
    LT(1, SE_DIAE), CW_TOGG,        KC_TRANSPARENT, KC_LEFT,        KC_RIGHT,       MT(MOD_LALT, KC_APPLICATION),                                                                                                MT(MOD_LCTL, KC_ESCAPE),KC_UP,          KC_DOWN,        SE_APOS,        MT(MOD_RCTL, SE_LESS),MO(1),          
    KC_SPACE,       KC_BSPC,        KC_LEFT_GUI,                    KC_RIGHT_ALT,   KC_TAB,         KC_ENTER
  ),
  [1] = LAYOUT_moonlander(
    KC_ESCAPE,      KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,         
    SE_APOS,        KC_EXLM,        SE_AT,          SE_LCBR,        SE_RCBR,        SE_PIPE,        KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_UP,          KC_7,           KC_8,           KC_9,           SE_ASTR,        KC_F12,         
    SE_DQUO,        KC_HASH,        SE_DLR,         SE_LPRN,        SE_RPRN,        SE_GRV,         SE_GRTR,                                                                        SE_UNDS,        KC_DOWN,        KC_4,           KC_5,           KC_6,           KC_KP_PLUS,     KC_TRANSPARENT, 
    KC_TRANSPARENT, SE_LESS,        SE_CIRC,        SE_LBRC,        SE_RBRC,        SE_TILD,                                        SE_AMPR,        KC_1,           KC_2,           KC_3,           SE_BSLS,        KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_COMMA,       HSV_0_245_245,  HSV_74_255_206, HSV_152_255_255,RGB_MODE_FORWARD,                                                                                                KC_TRANSPARENT, KC_TRANSPARENT, KC_DOT,         KC_0,           SE_EQL,         KC_TRANSPARENT, 
    RGB_VAD,        RGB_VAI,        KC_TRANSPARENT,                 RGB_SLD,        RGB_HUD,        RGB_HUI
  ),
  [2] = LAYOUT_moonlander(
    AU_TOGG,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, QK_BOOT,        
    MU_TOGG,        KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_UP,       KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    MU_NEXT,        KC_TRANSPARENT, KC_MS_LEFT,     KC_MS_DOWN,     KC_MS_RIGHT,    KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PLAY_PAUSE,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PREV_TRACK,KC_MEDIA_NEXT_TRACK,KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_BTN1,     KC_MS_BTN2,     KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_AUDIO_VOL_UP,KC_AUDIO_VOL_DOWN,KC_AUDIO_MUTE,  KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_WWW_BACK
  ),
};





extern rgb_config_t rgb_matrix_config;

RGB hsv_to_rgb_with_value(HSV hsv) {
  RGB rgb = hsv_to_rgb( hsv );
  float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
  return (RGB){ f * rgb.r, f * rgb.g, f * rgb.b };
}

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}

const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [0] = { {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191}, {122,204,191} },

    [1] = { {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255}, {17,255,255} },

    [2] = { {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255}, {234,235,255} },

};

void set_layer_color(int layer) {
  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color( i, 0, 0, 0 );
    } else {
        RGB rgb = hsv_to_rgb_with_value(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
  }
}

bool rgb_matrix_indicators_user(void) {
  if (rawhid_state.rgb_control) {
      return false;
  }
  if (!keyboard_config.disable_layer_led) { 
    switch (biton32(layer_state)) {
      case 0:
        set_layer_color(0);
        break;
      case 1:
        set_layer_color(1);
        break;
      case 2:
        set_layer_color(2);
        break;
     default:
        if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
          rgb_matrix_set_color_all(0, 0, 0);
        }
    }
  } else {
    if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
      rgb_matrix_set_color_all(0, 0, 0);
    }
  }

  return true;
}




bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case QK_MODS ... QK_MODS_MAX:
    // Mouse and consumer keys (volume, media) with modifiers work inconsistently across operating systems,
    // this makes sure that modifiers are always applied to the key that was pressed.
    if (IS_MOUSE_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode)) || IS_CONSUMER_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode))) {
      if (record->event.pressed) {
        add_mods(QK_MODS_GET_MODS(keycode));
        send_keyboard_report();
        wait_ms(2);
        register_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
        return false;
      } else {
        wait_ms(2);
        del_mods(QK_MODS_GET_MODS(keycode));
      }
    }
    break;

    case RGB_SLD:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
        }
        return false;
    case HSV_0_245_245:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
            rgblight_sethsv(0,245,245);
        }
        return false;
    case HSV_74_255_206:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
            rgblight_sethsv(74,255,206);
        }
        return false;
    case HSV_152_255_255:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
            rgblight_sethsv(152,255,255);
        }
        return false;
  }
  return true;
}

