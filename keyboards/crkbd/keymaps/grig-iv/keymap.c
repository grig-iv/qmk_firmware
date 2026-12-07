// clang-format off

#include QMK_KEYBOARD_H

#ifdef CONSOLE_ENABLE
#include "print.h"
#endif

enum layers {
  BASE,
  SYM,
  FUN,
  NUM,
  NAV,
  GAME,
};

enum custom_keycodes {
    CH_LNG = SAFE_RANGE
};


// Thumb row mods
#define TMB_LL LT(FUN, KC_DEL)
#define TMB_LM KC_SPC
#define TMB_LR LT(NUM, KC_BSPC)
#define TMB_RL LT(SYM, KC_ENT)
#define TMB_RM LT(NAV, KC_ESC)
#define TMB_RR ALGR_T(KC_TAB)

// Base
#define GUI_W LGUI_T(KC_W)
#define ALT_F LALT_T(KC_F)
#define CTRL_D LCTL_T(KC_D)
#define CTRL_H RCTL_T(KC_H)
#define SFT_SLSH RSFT_T(KC_SLSH)
#define SFT_Z LSFT_T(KC_Z)
#define ALT_U LALT_T(KC_U)
#define GUI_Y RGUI_T(KC_Y)

// Nav
#define B_PREV C(KC_PGUP)
#define B_NEXT C(KC_PGDN)


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [BASE] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.        ,-----------------------------------------------------.
      KC_VOLU,    KC_Q,   GUI_W,   ALT_F,    KC_P,    KC_B,             KC_J,    KC_L,   ALT_U,   GUI_Y,    KC_Z, _______,
      KC_MPLY,    KC_A,    KC_R,    KC_S,    KC_T,    KC_G,             KC_M,    KC_N,    KC_E,    KC_I,    KC_O,LAG(KC_S),
      KC_VOLD, KC_LSFT,    KC_X,    KC_C,  CTRL_D,    KC_V,             KC_K,  CTRL_H, KC_COMM,  KC_DOT, KC_RSFT, _______,
                                  TMB_LL,  TMB_LM,  TMB_LR,           TMB_RL,  TMB_RM,  TMB_RR
   ),                        //`--------------------------'        `--------------------------'

  [SYM] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.        ,-----------------------------------------------------.
      _______,  KC_GRV, KC_LCBR, KC_RCBR, KC_TILD, KC_CIRC,          KC_HASH, KC_DLR,  KC_PERC,   KC_AT, KC_BSLS, _______,
      _______, KC_DQUO, KC_LPRN, KC_RPRN, KC_SCLN, KC_AMPR,            KC_LT, KC_MINS, KC_PLUS,  KC_EQL,   KC_GT, _______,
      _______, KC_QUOT, KC_LBRC, KC_RBRC, KC_COLN, KC_PIPE,          KC_ASTR, KC_UNDS, KC_EXLM, KC_QUES, KC_SLSH, _______,
                                 _______, _______, _______,          _______, _______, _______
   ),                        //`--------------------------'        `--------------------------'

  [NUM] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.        ,-----------------------------------------------------.
      _______, _______,    KC_7,    KC_8,    KC_9,  KC_ESC,          XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, _______,
      _______,    KC_0,    KC_4,    KC_5,    KC_6,  KC_ENT,            KC_LT, KC_MINS, KC_PLUS,   KC_EQL,   KC_GT, _______,
      _______, C(KC_Z),    KC_1,    KC_2,    KC_3, C(KC_V),          KC_ASTR, KC_UNDS, KC_COMM,   KC_DOT, KC_BSLS, _______,
                                 _______, _______, _______,          _______, _______, _______
   ),                        //`--------------------------'        `--------------------------'

  [FUN] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.        ,-----------------------------------------------------.
      _______,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,            KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10, _______,
      _______, XXXXXXX, UG_TOGG, XXXXXXX,  CH_LNG, XXXXXXX,          KC_MUTE, KC_PSCR, XXXXXXX,  KC_INS, XXXXXXX, _______,
      _______, XXXXXXX, XXXXXXX, CW_TOGG, XXXXXXX,  KC_F11,           KC_F12, XXXXXXX, KC_VOLU, KC_VOLD, XXXXXXX, TG(GAME),
                                 _______, _______, _______,          _______, _______, _______
   ),                        //`--------------------------'        `--------------------------'

  [NAV] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.        ,-----------------------------------------------------.
      _______, _______, _______, _______, _______, _______,          XXXXXXX, MS_BTN4,  B_PREV,  B_NEXT, MS_BTN5, _______,
      _______, _______, _______, _______, _______, _______,          XXXXXXX, KC_LEFT,   KC_UP, KC_DOWN, KC_RGHT, _______,
      _______, _______, _______, _______, _______, _______,          XXXXXXX, KC_HOME, KC_PGUP, KC_PGDN,  KC_END, _______,
                                 _______, _______, _______,          _______, _______, _______
   ),                        //`--------------------------'        `--------------------------'

  // plain keys only: no tap-holds, no combos
  [GAME] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.        ,-----------------------------------------------------.
      KC_2,    KC_1,    KC_Q,    KC_W,    KC_E,    KC_R,             KC_J,    KC_L,       KC_U,    KC_Y,    KC_Z, _______,
      KC_3,    KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,             KC_M,    KC_N,       KC_E,    KC_I,    KC_O, _______,
      KC_4,    KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,             KC_K,    KC_H,    KC_COMM,  KC_DOT, KC_RSFT, TG(GAME),
                                 KC_TAB,  KC_SPC,  _______,          KC_ENT,  KC_ESC,  KC_RALT
   ),                        //`--------------------------'        `--------------------------'
};


// CUSTOM LOGIC
bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    #ifdef CONSOLE_ENABLE
        const bool is_combo = record->event.type == COMBO_EVENT;
        uprintf("0x%04X,%u,%u,%u,%b,0x%02X,0x%02X,%u\n",
             keycode,
             is_combo ? 254 : record->event.key.row,
             is_combo ? 254 : record->event.key.col,
             get_highest_layer(layer_state),
             record->event.pressed,
             get_mods(),
             get_oneshot_mods(),
             record->tap.count
             );
    #endif

    // language change
    if (keycode == CH_LNG) {
        if (record->event.pressed) {
            register_code(KC_LALT);
            wait_ms(25);
            register_code(KC_LSFT);
        } else {
            unregister_code(KC_LSFT);
            wait_ms(25);
            unregister_code(KC_LALT);
        }
        return false;
    }

    return true;
}


// COMBOS
const uint16_t PROGMEM ch_lang_combo[] = {TMB_LM, TMB_RM, COMBO_END};
combo_t key_combos[] = {
    COMBO(ch_lang_combo, CH_LNG),
};


// PER KEY SETTINGS
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case TMB_LL:
        case TMB_LR:
        case TMB_RL:
        case TMB_RM:
        case TMB_RR:
        case SFT_SLSH:
        case SFT_Z:
            return true;
        default:
            return false;
    }
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case GUI_W:
        case GUI_Y:
            return TAPPING_TERM + 30;
        default:
            return TAPPING_TERM;
    }
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SFT_SLSH:
            return 0;
        default:
            return QUICK_TAP_TERM;
    }
}

// INIT
void keyboard_post_init_user(void) {
    // Set Num Lock on at startup
    register_code(KC_NUM);
    unregister_code(KC_NUM);
}
