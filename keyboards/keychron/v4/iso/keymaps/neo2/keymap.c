/* Keychron V4 ISO - NEO2 (default) + QWERTZ (fallback)
 *
 * Host OS keyboard layout must be "German" (Windows: Deutsch, macOS: Deutsch).
 * The firmware translates NEO2 layers 1-4 into German-QWERTZ key presses.
 *
 *   Mac/Win slider  : selects OS key mapping. The host OS is auto-detected over USB instead;
 *                     moving the slider overrides the detection until the cable is replugged.
 *   Fn + Space      : first press shows the active layout, further presses toggle NEO2 <-> QWERTZ
 *                     (stored in EEPROM)
 *   Esc             : cyan = NEO2, orange = QWERTZ
 *   Layout shown    : only the N E O / Q W E R T Z keycaps glow (cyan / orange) while Fn is held,
 *                     fading 1.5 s after release (also with the backlight switched off)
 *   Backlight off   : Esc (and the Mod4 lock numpad) stay lit like the Caps Lock LED
 *   Fn + Esc        : ^ (the V4 has no separate ^ key)
 *   Fn1 + 1..=      : F1..F12 (the V4 has no F-key row)
 *   Fn1             : stock V4 functions otherwise (Tab/Caps + Q..T/A..F: backlight effects;
 *                     P/Ue/+ and Oe/Ae: Ins/PgUp/Home, PgDn/End; K and M , . : arrows; - : Del; N: NKRO)
 *   Fn2 + 1..=      : the stock Fn1 number row (brightness, Mission Control/Task View,
 *                     Launchpad/Explorer, backlight, media, volume), Fn2 + Backspace: bootloader
 *   Caps / #        : Mod3 (NEO layer 3, symbols)
 *   < / right Alt   : Mod4 (NEO layer 4, navigation + numpad); both together lock it
 *   Both Shifts     : Caps Lock (NEO mode)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

#include QMK_KEYBOARD_H
#include "os_detection.h"
#include "usb_device_state.h"

// clang-format off
// MAC_QWERTZ=0 / WIN_QWERTZ=1 match what the board's Mac/Win slider handler requests (v4.c);
// default_layer_state_set_user turns them into the NEO or QWERTZ variant.
enum layers {
    MAC_QWERTZ,
    WIN_QWERTZ,
    MAC_NEO,
    WIN_NEO,
    NEO_L4,
    NEO_L3, // above NEO_L4 so Mod3 still works while Mod4 is held/locked
    MAC_FN,
    WIN_FN,
    MAC_FN2,
    WIN_FN2,
};

enum custom_keycodes {
    NEO_TOG = QK_USER,
    N_MOD4,

    // NEO layer-1 keys whose Shift (layer 2) output differs from German QWERTZ
    N_FIRST,
    N_CIRC = N_FIRST,
    N_1, N_2, N_3, N_4, N_5, N_6, N_7, N_8, N_9, N_0,
    N_MINS, N_GRV, N_SS, N_ACUT, N_COMM, N_DOT,
    N_LAST = N_DOT,

    // Characters whose key sequence differs between macOS and Windows
    NX_FIRST,
    NX_CIRC = NX_FIRST, NX_GRV, NX_TILD, NX_LBRC, NX_RBRC, NX_LCBR, NX_RCBR, NX_BSLS, NX_PIPE, NX_AT,
    NX_ELLP, NX_SUP1, NX_SUP2, NX_SUP3, NX_RSAQ, NX_LSAQ, NX_CENT, NX_YEN, NX_SLQU, NX_LSQU, NX_RSQU,
    NX_FORD, NX_MORD, NX_MDDT, NX_PND, NX_CURR, NX_IEXL, NX_IQUE, NX_UNDO,
    NX_LAST = NX_UNDO,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[MAC_QWERTZ] = LAYOUT_60_iso(
     KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,
     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,
     KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,  KC_ENT,
     KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,
     KC_LCTL,  KC_LALT,  KC_LGUI,                      KC_SPC,                                 KC_RGUI, MO(MAC_FN),MO(MAC_FN2), KC_RCTL),

[WIN_QWERTZ] = LAYOUT_60_iso(
     KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,
     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,
     KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,  KC_ENT,
     KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,
     KC_LCTL,  KC_LGUI,  KC_LALT,                      KC_SPC,                                 KC_RALT, MO(WIN_FN),MO(WIN_FN2), KC_RCTL),

/* NEO2 layer 1 expressed as German-QWERTZ keycodes (e.g. NEO "z" = KC_Y, "ü" = KC_LBRC) */
[MAC_NEO] = LAYOUT_60_iso(
     KC_ESC,   N_1,      N_2,      N_3,      N_4,      N_5,      N_6,      N_7,      N_8,      N_9,      N_0,      N_MINS,   N_GRV,    KC_BSPC,
     KC_TAB,   KC_X,     KC_V,     KC_L,     KC_C,     KC_W,     KC_K,     KC_H,     KC_G,     KC_F,     KC_Q,     N_SS,     N_ACUT,
     MO(NEO_L3),KC_U,    KC_I,     KC_A,     KC_E,     KC_O,     KC_S,     KC_N,     KC_R,     KC_T,     KC_D,     KC_Z,     MO(NEO_L3),KC_ENT,
     KC_LSFT,  N_MOD4,   KC_LBRC,  KC_SCLN,  KC_QUOT,  KC_P,     KC_Y,     KC_B,     KC_M,     N_COMM,   N_DOT,    KC_J,               KC_RSFT,
     KC_LCTL,  KC_LALT,  KC_LGUI,                      KC_SPC,                                 N_MOD4,  MO(MAC_FN),MO(MAC_FN2), KC_RCTL),

[WIN_NEO] = LAYOUT_60_iso(
     KC_ESC,   N_1,      N_2,      N_3,      N_4,      N_5,      N_6,      N_7,      N_8,      N_9,      N_0,      N_MINS,   N_GRV,    KC_BSPC,
     KC_TAB,   KC_X,     KC_V,     KC_L,     KC_C,     KC_W,     KC_K,     KC_H,     KC_G,     KC_F,     KC_Q,     N_SS,     N_ACUT,
     MO(NEO_L3),KC_U,    KC_I,     KC_A,     KC_E,     KC_O,     KC_S,     KC_N,     KC_R,     KC_T,     KC_D,     KC_Z,     MO(NEO_L3),KC_ENT,
     KC_LSFT,  N_MOD4,   KC_LBRC,  KC_SCLN,  KC_QUOT,  KC_P,     KC_Y,     KC_B,     KC_M,     N_COMM,   N_DOT,    KC_J,               KC_RSFT,
     KC_LCTL,  KC_LGUI,  KC_LALT,                      KC_SPC,                                 N_MOD4,  MO(WIN_FN),MO(WIN_FN2), KC_RCTL),

/* NEO2 layer 4 (Mod4): navigation left, number block right, Space = 0 */
[NEO_L4] = LAYOUT_60_iso(
     _______,  NX_FORD,  NX_MORD,  KC_NO,    KC_NO,    NX_MDDT,  NX_PND,   NX_CURR,  KC_TAB,   S(KC_7),  S(KC_RBRC),KC_SLSH, KC_NO,    _______,
     _______,  KC_PGUP,  KC_BSPC,  KC_UP,    KC_DEL,   KC_PGDN,  NX_IEXL,  KC_7,     KC_8,     KC_9,     KC_RBRC,  KC_SLSH,  KC_NO,
     _______,  KC_HOME,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_END,   NX_IQUE,  KC_4,     KC_5,     KC_6,     KC_COMM,  KC_DOT,   _______,  _______,
     _______,  _______,  KC_ESC,   KC_TAB,   KC_INS,   KC_ENT,   NX_UNDO,  S(KC_DOT),KC_1,     KC_2,     KC_3,     S(KC_COMM),         _______,
     _______,  _______,  _______,                      KC_0,                                   _______,  _______,  _______,  _______),

/* NEO2 layer 3 (Mod3): ¹²³›‹¢¥‚‘’  …_[]^!<>=&  \/{}*?()-:@  #$|~`+%"';  (KC_NO = not typeable via German layout) */
[NEO_L3] = LAYOUT_60_iso(
     _______,  NX_SUP1,  NX_SUP2,  NX_SUP3,  NX_RSAQ,  NX_LSAQ,  NX_CENT,  NX_YEN,   NX_SLQU,  NX_LSQU,  NX_RSQU,  KC_SLSH,  KC_NO,    _______,
     _______,  NX_ELLP,  S(KC_SLSH),NX_LBRC, NX_RBRC,  NX_CIRC,  S(KC_1),  KC_NUBS,  S(KC_NUBS),S(KC_0), S(KC_6),  KC_NO,    KC_NO,
     _______,  NX_BSLS,  S(KC_7),  NX_LCBR,  NX_RCBR,  S(KC_RBRC),S(KC_MINS),S(KC_8),S(KC_9),  KC_SLSH,  S(KC_DOT),NX_AT,    _______,  _______,
     _______,  _______,  KC_BSLS,  S(KC_4),  NX_PIPE,  NX_TILD,  NX_GRV,   KC_RBRC,  S(KC_5),  S(KC_2),  S(KC_BSLS),S(KC_COMM),         _______,
     _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  _______),

/* Stock V4 Fn layers, but Fn1 + number row = F1..F12 and the stock Fn1 number row moved to Fn2;
 * Fn+Esc = ^ and Fn+Space = layout toggle */
[MAC_FN] = LAYOUT_60_iso(
     N_CIRC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   RM_NEXT,
     RM_TOGG,  RM_NEXT,  RM_VALU,  RM_HUEU,  RM_SATU,  RM_SPDU,  _______,  _______,  _______,  _______,  KC_INS,   KC_PGUP,  KC_HOME,
     _______,  RM_PREV,  RM_VALD,  RM_HUED,  RM_SATD,  RM_SPDD,  _______,  _______,  KC_UP,    _______,  KC_PGDN,  KC_END,   _______,  _______,
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  NK_TOGG,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_DEL,             _______,
     _______,  _______,  _______,                      NEO_TOG,                                _______,  _______,  _______,  _______),

[WIN_FN] = LAYOUT_60_iso(
     N_CIRC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   RM_NEXT,
     RM_TOGG,  RM_NEXT,  RM_VALU,  RM_HUEU,  RM_SATU,  RM_SPDU,  _______,  _______,  KC_APP,   KC_SCRL,  KC_INS,   KC_PGUP,  KC_HOME,
     _______,  RM_PREV,  RM_VALD,  RM_HUED,  RM_SATD,  RM_SPDD,  _______,  _______,  KC_UP,    KC_PSCR,  KC_PGDN,  KC_END,   _______,  _______,
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  NK_TOGG,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_DEL,             _______,
     _______,  _______,  _______,                      NEO_TOG,                                _______,  _______,  _______,  _______),

[MAC_FN2] = LAYOUT_60_iso(
     N_CIRC,   KC_BRID,  KC_BRIU,  KC_MCTL,  KC_LPAD,  RM_VALD,  RM_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  QK_BOOT,
     RM_TOGG,  RM_NEXT,  RM_VALU,  RM_HUEU,  RM_SATU,  RM_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
     _______,  RM_PREV,  RM_VALD,  RM_HUED,  RM_SATD,  RM_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     _______,  _______,  _______,                      NEO_TOG,                                _______,  _______,  _______,  _______),

[WIN_FN2] = LAYOUT_60_iso(
     N_CIRC,   KC_BRID,  KC_BRIU,  G(KC_TAB),G(KC_E),  RM_VALD,  RM_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  QK_BOOT,
     RM_TOGG,  RM_NEXT,  RM_VALU,  RM_HUEU,  RM_SATU,  RM_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
     _______,  RM_PREV,  RM_VALD,  RM_HUED,  RM_SATD,  RM_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     _______,  _______,  _______,                      NEO_TOG,                                _______,  _______,  _______,  _______),
};
// clang-format on

/* ---------- Output encoding ----------
 * Plain QMK keycodes (incl. modifier chords like A(KC_Q)) occupy < 0x2000.
 * DEADSP(kc): tap a dead key followed by Space to get the literal character.
 * ALTC(n)   : Windows Alt+Numpad code 0<n> (Windows-1252), works without extra software.
 */
#define DEADSP_FLAG 0x4000
#define ALTC_FLAG 0x8000
#define DEADSP(kc) (DEADSP_FLAG | (kc))
#define ALTC(n) (ALTC_FLAG | (n))

typedef struct {
    uint16_t mac;
    uint16_t win;
} os_out_t;

// clang-format off
// Layer 2 outputs for N_* keys (macOS German / Windows German)
static const os_out_t shift_out[] = {
    [N_CIRC - N_FIRST] = {KC_NO,              KC_NO},              // ˇ (dead caron) n/a
    [N_1    - N_FIRST] = {S(KC_GRV),          S(KC_GRV)},          // °
    [N_2    - N_FIRST] = {S(KC_3),            S(KC_3)},            // §
    [N_3    - N_FIRST] = {KC_NO,              KC_NO},              // ℓ n/a
    [N_4    - N_FIRST] = {S(A(KC_Q)),         ALTC(187)},          // »
    [N_5    - N_FIRST] = {A(KC_Q),            ALTC(171)},          // «
    [N_6    - N_FIRST] = {S(KC_4),            S(KC_4)},            // $
    [N_7    - N_FIRST] = {A(KC_E),            RALT(KC_E)},         // €
    [N_8    - N_FIRST] = {A(KC_GRV),          ALTC(132)},          // „
    [N_9    - N_FIRST] = {A(KC_2),            ALTC(147)},          // “
    [N_0    - N_FIRST] = {S(A(KC_2)),         ALTC(148)},          // ”
    [N_MINS - N_FIRST] = {S(A(KC_SLSH)),      ALTC(151)},          // —
    [N_GRV  - N_FIRST] = {KC_NO,              KC_NO},              // ¸ (dead cedilla) n/a
    [N_SS   - N_FIRST] = {KC_NO,              RALT(S(KC_MINS))},   // ẞ
    [N_ACUT - N_FIRST] = {A(KC_N),            KC_NO},              // ~ (dead tilde)
    [N_COMM - N_FIRST] = {A(KC_SLSH),         ALTC(150)},          // –
    [N_DOT  - N_FIRST] = {A(KC_LBRC),         ALTC(149)},          // •
};

// Layer 1 (unshifted) keycodes for N_* keys
static const uint16_t base_out[] = {
    [N_CIRC - N_FIRST] = KC_GRV,     // ^ (dead)
    [N_1    - N_FIRST] = KC_1,
    [N_2    - N_FIRST] = KC_2,
    [N_3    - N_FIRST] = KC_3,
    [N_4    - N_FIRST] = KC_4,
    [N_5    - N_FIRST] = KC_5,
    [N_6    - N_FIRST] = KC_6,
    [N_7    - N_FIRST] = KC_7,
    [N_8    - N_FIRST] = KC_8,
    [N_9    - N_FIRST] = KC_9,
    [N_0    - N_FIRST] = KC_0,
    [N_MINS - N_FIRST] = KC_SLSH,    // -
    [N_GRV  - N_FIRST] = S(KC_EQL),  // ` (dead)
    [N_SS   - N_FIRST] = KC_MINS,    // ß
    [N_ACUT - N_FIRST] = KC_EQL,     // ´ (dead)
    [N_COMM - N_FIRST] = KC_COMM,
    [N_DOT  - N_FIRST] = KC_DOT,
};

static const os_out_t special_out[] = {
    [NX_CIRC - NX_FIRST] = {DEADSP(KC_GRV),     DEADSP(KC_GRV)},     // ^
    [NX_GRV  - NX_FIRST] = {DEADSP(S(KC_EQL)),  DEADSP(S(KC_EQL))},  // `
    [NX_TILD - NX_FIRST] = {DEADSP(A(KC_N)),    RALT(KC_RBRC)},      // ~
    [NX_LBRC - NX_FIRST] = {A(KC_5),            RALT(KC_8)},         // [
    [NX_RBRC - NX_FIRST] = {A(KC_6),            RALT(KC_9)},         // ]
    [NX_LCBR - NX_FIRST] = {A(KC_8),            RALT(KC_7)},         // {
    [NX_RCBR - NX_FIRST] = {A(KC_9),            RALT(KC_0)},         // }
    [NX_BSLS - NX_FIRST] = {S(A(KC_7)),         RALT(KC_MINS)},      // backslash
    [NX_PIPE - NX_FIRST] = {A(KC_7),            RALT(KC_NUBS)},      // |
    [NX_AT   - NX_FIRST] = {A(KC_L),            RALT(KC_Q)},         // @
    [NX_ELLP - NX_FIRST] = {A(KC_DOT),          ALTC(133)},          // …
    [NX_SUP1 - NX_FIRST] = {KC_NO,              ALTC(185)},          // ¹
    [NX_SUP2 - NX_FIRST] = {KC_NO,              RALT(KC_2)},         // ²
    [NX_SUP3 - NX_FIRST] = {KC_NO,              RALT(KC_3)},         // ³
    [NX_RSAQ - NX_FIRST] = {S(A(KC_N)),         ALTC(155)},          // ›
    [NX_LSAQ - NX_FIRST] = {S(A(KC_B)),         ALTC(139)},          // ‹
    [NX_CENT - NX_FIRST] = {A(KC_4),            ALTC(162)},          // ¢
    [NX_YEN  - NX_FIRST] = {A(KC_Z),            ALTC(165)},          // ¥
    [NX_SLQU - NX_FIRST] = {A(KC_S),            ALTC(130)},          // ‚
    [NX_LSQU - NX_FIRST] = {A(KC_BSLS),         ALTC(145)},          // ‘
    [NX_RSQU - NX_FIRST] = {S(A(KC_BSLS)),      ALTC(146)},          // ’
    [NX_FORD - NX_FIRST] = {A(KC_H),            ALTC(170)},          // ª
    [NX_MORD - NX_FIRST] = {A(KC_J),            ALTC(186)},          // º
    [NX_MDDT - NX_FIRST] = {S(A(KC_9)),         ALTC(183)},          // ·
    [NX_PND  - NX_FIRST] = {S(A(KC_4)),         ALTC(163)},          // £
    [NX_CURR - NX_FIRST] = {KC_NO,              ALTC(164)},          // ¤
    [NX_IEXL - NX_FIRST] = {A(KC_1),            ALTC(161)},          // ¡
    [NX_IQUE - NX_FIRST] = {A(KC_MINS),         ALTC(191)},          // ¿
    [NX_UNDO - NX_FIRST] = {G(KC_Y),            C(KC_Y)},            // Undo (German "z" is KC_Y)
};
// clang-format on

_Static_assert(sizeof(shift_out) / sizeof(shift_out[0]) == N_LAST - N_FIRST + 1, "shift_out size");
_Static_assert(sizeof(base_out) / sizeof(base_out[0]) == N_LAST - N_FIRST + 1, "base_out size");
_Static_assert(sizeof(special_out) / sizeof(special_out[0]) == NX_LAST - NX_FIRST + 1, "special_out size");

/* ---------- State ---------- */
typedef union {
    uint32_t raw;
    struct {
        bool qwertz : 1; // 0 (fresh EEPROM) = NEO2 default
    };
} user_config_t;

static user_config_t user_config;
static bool          user_config_loaded = false;
static bool          is_mac             = true;
static uint8_t       mod4_held          = 0; // bit 0 = left Mod4 (<), bit 1 = right Mod4
static uint32_t      save_timer         = 0;
static bool          save_active        = false;
static bool          mod4_locked        = false;
static uint32_t      flash_timer        = 0;
static bool          flash_active       = false;
static bool          rgb_forced         = false; // backlight is off, LEDs on in RAM only for our indicators

#define FLASH_MS 1500

// USB host OS auto-detection; the slider overrides it until the USB session ends.
static bool          os_auto     = false;
static bool          auto_mac    = false;
static bool          os_override = false;
static volatile bool new_session = false;

static inline bool layout_shown(void) {
    return flash_active && timer_elapsed32(flash_timer) < FLASH_MS;
}
static uint16_t held_n[N_LAST - N_FIRST + 1];
static uint16_t held_x[NX_LAST - NX_FIRST + 1];

static void load_user_config(void) {
    if (!user_config_loaded) {
        user_config.raw    = eeconfig_read_user();
        user_config_loaded = true;
    }
}

static inline bool neo_active(void) {
    load_user_config();
    return !user_config.qwertz;
}

static void reset_neo_modifiers(void) {
    mod4_held   = 0;
    mod4_locked = false;
    layer_off(NEO_L3);
    layer_off(NEO_L4);
}

static uint8_t target_base_layer(void) {
    if (neo_active()) return is_mac ? MAC_NEO : WIN_NEO;
    return is_mac ? MAC_QWERTZ : WIN_QWERTZ;
}

void eeconfig_init_user(void) {
    user_config.raw    = 0;
    user_config_loaded = true;
    save_active        = false;
    eeconfig_update_user(user_config.raw);
}

// Every default-layer change (the board's Mac/Win slider handler, our toggle) passes through here:
// derive the OS from the requested layer, then substitute the NEO or QWERTZ variant.
layer_state_t default_layer_state_set_user(layer_state_t state) {
    if (state & ((1UL << MAC_QWERTZ) | (1UL << MAC_NEO))) {
        is_mac = true;
    } else if (state & ((1UL << WIN_QWERTZ) | (1UL << WIN_NEO))) {
        is_mac = false;
    }
    if (os_auto) is_mac = auto_mac;
    reset_neo_modifiers();
    return (layer_state_t)1 << target_base_layer();
}

/* ---------- Output helpers ---------- */
static uint16_t keypad_digit(uint8_t d) {
    return d == 0 ? KC_KP_0 : KC_KP_1 + (d - 1);
}

static void send_altcode(uint8_t code) {
    const bool numlock = host_keyboard_led_state().num_lock;
    if (!numlock) tap_code(KC_NUM_LOCK);
    register_code(KC_LALT);
    tap_code(KC_KP_0);
    tap_code(keypad_digit(code / 100));
    tap_code(keypad_digit((code / 10) % 10));
    tap_code(keypad_digit(code % 10));
    unregister_code(KC_LALT);
    if (!numlock) tap_code(KC_NUM_LOCK);
}

// Emit an encoded output with the user's modifiers temporarily released.
static void tap_output(uint16_t out) {
    if (out == KC_NO) return;

    const uint8_t mods = get_mods();
    clear_mods();
    clear_weak_mods();
    clear_oneshot_mods();
    send_keyboard_report();

    if (out & ALTC_FLAG) {
        send_altcode(out & 0xFF);
    } else if (out & DEADSP_FLAG) {
        tap_code16(out & ~DEADSP_FLAG);
        tap_code(KC_SPC);
    } else {
        tap_code16(out);
    }

    set_mods(mods);
    send_keyboard_report();
}

static inline bool is_plain(uint16_t out) {
    return out != KC_NO && !(out & (ALTC_FLAG | DEADSP_FLAG));
}

/* ---------- Key processing ---------- */
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    const bool pressed = record->event.pressed;

    // A backlight key while the backlight is only forced on for our indicators: hand it to the user.
    // Act on the same edge QMK does: UG_* on press, RM_* on release (unless RGB_TRIGGER_ON_KEYDOWN),
    // otherwise QMK's own toggle on the other edge would switch it straight back off.
#ifdef RGB_TRIGGER_ON_KEYDOWN
    const bool rm_edge = pressed;
#else
    const bool rm_edge = !pressed;
#endif
    const bool rgb_edge = IS_UNDERGLOW_KEYCODE(keycode) ? pressed : (IS_RGB_MATRIX_KEYCODE(keycode) && rm_edge);
    if (rgb_edge && rgb_forced) {
        rgb_forced = false;
        if (keycode == UG_TOGG || keycode == RM_TOGG) {
            rgb_matrix_enable(); // user wanted it on; it only looked on because of the indicators
            return false;
        }
    }

    if (keycode >= N_FIRST && keycode <= N_LAST) {
        const uint8_t i = keycode - N_FIRST;
        if (pressed) {
            const uint8_t mods = get_mods() | get_oneshot_mods();
            // NEO layer 2 only in NEO mode; in QWERTZ mode (Fn+Esc = ^) Shift goes to the host (°).
            if (neo_active() && (mods & MOD_MASK_SHIFT) && !(mods & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI))) {
                tap_output(is_mac ? shift_out[i].mac : shift_out[i].win);
            } else {
                held_n[i] = base_out[i];
                register_code16(held_n[i]);
            }
        } else if (held_n[i]) {
            unregister_code16(held_n[i]);
            held_n[i] = KC_NO;
        }
        return false;
    }

    if (keycode >= NX_FIRST && keycode <= NX_LAST) {
        const uint8_t i = keycode - NX_FIRST;
        if (pressed) {
            const uint16_t out = is_mac ? special_out[i].mac : special_out[i].win;
            if (is_plain(out)) {
                // Keep it held so the key auto-repeats like a normal key.
                held_x[i] = out;
                register_code16(out);
            } else {
                tap_output(out);
            }
        } else if (held_x[i]) {
            unregister_code16(held_x[i]);
            held_x[i] = KC_NO;
        }
        return false;
    }

    switch (keycode) {
        case NEO_TOG:
            if (pressed) {
                // First press only shows the current layout; presses while it is shown switch it.
                if (layout_shown()) {
                    load_user_config();
                    user_config.qwertz = !user_config.qwertz;
                    default_layer_set(default_layer_state);
                    // Persist later so a (possibly slow) flash write never delays the switch.
                    save_timer  = timer_read32();
                    save_active = true;
                }
                flash_timer  = timer_read32();
                flash_active = true;
            }
            return false;

        case N_MOD4:
            if (pressed) {
                // Lock only when both physical Mod4 keys are down at the same time.
                mod4_held |= record->event.key.col < 7 ? 1 : 2;
                if (mod4_held == 3) mod4_locked = !mod4_locked;
                layer_on(NEO_L4);
            } else {
                mod4_held &= ~(record->event.key.col < 7 ? 1 : 2);
                if (!mod4_held && !mod4_locked) layer_off(NEO_L4);
            }
            return false;

        case KC_LSFT:
        case KC_RSFT:
            // NEO convention: both Shift keys together toggle Caps Lock.
            if (pressed && neo_active()) {
                const uint8_t other = keycode == KC_LSFT ? MOD_BIT(KC_RSFT) : MOD_BIT(KC_LSFT);
                if (get_mods() & other) tap_code(KC_CAPS);
            }
            return true;
    }
    return true;
}

/* ---------- Host OS: auto-detection over USB, slider overrides until the next USB session ---------- */
static void apply_detected_os(os_variant_t os) {
    if (os == OS_UNSURE || os_override) return;
    os_auto  = true;
    auto_mac = (os == OS_MACOS || os == OS_IOS);
    default_layer_set(default_layer_state);
}

bool process_detected_host_os_user(os_variant_t os) {
    apply_detected_os(os);
    return true;
}

// A USB bus reset after the device was configured/suspended means a new USB session (replug, other PC):
// restart the detection from scratch. Resets during one enumeration happen before configuration.
void notify_usb_device_state_change_user(struct usb_device_state usb_device_state) {
    static usb_configure_state_t last = USB_DEVICE_STATE_NO_INIT;
    const usb_configure_state_t  now  = usb_device_state.configure_state;
    if (now == USB_DEVICE_STATE_INIT && (last == USB_DEVICE_STATE_CONFIGURED || last == USB_DEVICE_STATE_SUSPEND)) {
        erase_wlength_data();
        new_session = true;
    }
    last = now;
}

// The V4's Mac/Win slider is read through the key matrix; its first reading arrives a few scans
// after boot. Active = Windows (v4.c would request WIN_BASE = layer 1).
static bool slider_known = false;
static bool slider_is_mac;

bool dip_switch_update_user(uint8_t index, bool active) {
    if (index == 0) {
        slider_is_mac = !active;
        slider_known  = true;
    }
    return false; // applied by os_detection_housekeeping, which also honours the USB detection
}

static void apply_slider(void) {
    os_auto = false;
    default_layer_set((layer_state_t)1 << (slider_is_mac ? MAC_QWERTZ : WIN_QWERTZ));
}

static void os_detection_housekeeping(void) {
    static bool initialized = false, last_slider;

    if (!slider_known) return;
    if (new_session) {
        new_session = false;
        os_override = false;
        if (os_auto) apply_slider();
    }
    if (!initialized) {
        initialized = true;
        last_slider = slider_is_mac;
        if (!os_auto) apply_slider();
        return;
    }
    if (slider_is_mac != last_slider) {
        last_slider = slider_is_mac;
        os_override = true;
        apply_slider();
    }
}

static void layout_display_housekeeping(void) {
    if (!flash_active) return;
    // Keep the layout shown while Fn is held; fade out FLASH_MS after release.
    if (layer_state & (((layer_state_t)1 << MAC_FN) | ((layer_state_t)1 << WIN_FN) | ((layer_state_t)1 << MAC_FN2) | ((layer_state_t)1 << WIN_FN2))) flash_timer = timer_read32();
    if (!layout_shown()) flash_active = false;
}

// With the backlight off, keep the LED driver running (in RAM only) for our indicators, like the
// Caps Lock LED.
static void backlight_off_housekeeping(void) {
    if (!rgb_matrix_is_enabled()) {
        // Persist the pending "off" now; QMK's deferred flush would otherwise save our RAM-only "on".
        eeconfig_force_flush_rgb_matrix();
        rgb_matrix_enable_noeeprom();
        rgb_forced = true;
    }
}

void housekeeping_task_user(void) {
    os_detection_housekeeping();
    layout_display_housekeeping();
    backlight_off_housekeeping();
    if (save_active && timer_elapsed32(save_timer) > 1000) {
        save_active = false;
        if (eeconfig_read_user() != user_config.raw) eeconfig_update_user(user_config.raw);
    }
}

/* ---------- LED indicator ---------- */
#define IND_LED_ESC 0

static const uint8_t numpad_leds[] = {21, 22, 23, 34, 35, 36, 49, 50, 51, 57}; // 7-9, 4-6, 1-3, 0 on NEO layer 4
static const uint8_t qwertz_leds[] = {15, 16, 17, 18, 19, 20};                 // printed Q W E R T Z
static const uint8_t neo_leds[]    = {48, 17, 23};                             // printed N E O

static rgb_t indicator_rgb(uint8_t hue, uint8_t sat) {
    hsv_t hsv = {hue, sat, rgb_matrix_get_val()};
    return hsv_to_rgb(hsv);
}

// Runs before the board's Caps Lock indicator (v4.c), which draws on top.
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    const bool  neo = neo_active();
    const rgb_t c   = neo ? indicator_rgb(132, 255) : indicator_rgb(21, 255); // cyan : orange

    if (layout_shown()) {
        for (uint8_t i = led_min; i < led_max; i++) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
        hsv_t          hsv  = {neo ? 132 : 21, 255, rgb_matrix_get_val() ? rgb_matrix_get_val() : RGB_MATRIX_MAXIMUM_BRIGHTNESS};
        const rgb_t    g    = hsv_to_rgb(hsv);
        const uint8_t *leds = neo ? neo_leds : qwertz_leds;
        const uint8_t  n    = neo ? sizeof(neo_leds) : sizeof(qwertz_leds);
        for (uint8_t i = 0; i < n; i++) {
            RGB_MATRIX_INDICATOR_SET_COLOR(leds[i], g.r, g.g, g.b);
        }
        return true;
    }
    if (rgb_forced) { // backlight off: only Esc (+ Mod4 lock) stay lit
        for (uint8_t i = led_min; i < led_max; i++) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    RGB_MATRIX_INDICATOR_SET_COLOR(IND_LED_ESC, c.r, c.g, c.b);

    if (neo && mod4_locked) {
        const rgb_t g = indicator_rgb(85, 255);
        for (uint8_t i = 0; i < sizeof(numpad_leds); i++) {
            RGB_MATRIX_INDICATOR_SET_COLOR(numpad_leds[i], g.r, g.g, g.b);
        }
    }
    return true;
}
