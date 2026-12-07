// Copyright 2026 deify
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// MAC_BASE / WIN_BASE must match K6_MAC_BASE_LAYER / K6_WIN_BASE_LAYER (requested by the Mac/Win slider).
enum layers { MAC_BASE, MAC_FN, WIN_BASE, WIN_FN, FN2 };

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[MAC_BASE] = LAYOUT_iso(
    KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  UG_NEXT,
    KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_ENT,   KC_HOME,
    KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,            KC_PGUP,
    KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_PGDN,
    KC_LCTL,  KC_LALT,  KC_LGUI,                      KC_SPC,                                 KC_RGUI,  MO(MAC_FN),MO(FN2), KC_LEFT,  KC_DOWN,  KC_RGHT),
[MAC_FN] = LAYOUT_iso(
    KC_GRV,   KC_BRIU,  KC_BRID,  KC_MCTL,  KC_LPAD,  UG_VALD,  UG_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_DEL,   UG_TOGG,
    UG_NEXT,  BT_PRF1,  BT_PRF2,  BT_PRF3,  UG_HUEU,  UG_SATU,  UG_SPDU,  _______,  _______,  SGUI(KC_4),KC_INS,   KC_DEL,   KC_END,   _______,  KC_END,
    UG_PREV,  _______,  _______,  _______,  UG_HUED,  UG_SATD,  UG_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
    _______,  _______,  _______,  _______,  _______,  _______,  KC_BT_BAT,NK_TOGG,  _______,  _______,  _______,  _______,  _______,  UG_SPDU,  _______,
    _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  UG_VALD,  UG_SPDD,  UG_VALU),
[WIN_BASE] = LAYOUT_iso(
    KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  UG_NEXT,
    KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_ENT,   KC_HOME,
    KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,            KC_PGUP,
    KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_PGDN,
    KC_LCTL,  KC_LGUI,  KC_LALT,                      KC_SPC,                                 KC_RALT,  MO(WIN_FN),MO(FN2), KC_LEFT,  KC_DOWN,  KC_RGHT),
[WIN_FN] = LAYOUT_iso(
    KC_GRV,   KC_BRIU,  KC_BRID,  G(KC_TAB),G(KC_E),  UG_VALD,  UG_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_DEL,   UG_TOGG,
    UG_NEXT,  BT_PRF1,  BT_PRF2,  BT_PRF3,  UG_HUEU,  UG_SATU,  UG_SPDU,  _______,  _______,  KC_PSCR,  KC_INS,   KC_DEL,   KC_END,   _______,  KC_END,
    UG_PREV,  _______,  _______,  _______,  UG_HUED,  UG_SATD,  UG_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
    _______,  _______,  _______,  _______,  _______,  _______,  KC_BT_BAT,NK_TOGG,  _______,  _______,  _______,  _______,  _______,  UG_SPDU,  _______,
    _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  UG_VALD,  UG_SPDD,  UG_VALU),
[FN2] = LAYOUT_iso(
    KC_GRV,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   QK_BOOT,  UG_TOGG,
    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_END,
    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
    _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  _______,  _______,  _______),
};
// clang-format on
