// Copyright 2026 deify
// Bluetooth handling based on the Keychron K4 V2 integration (SonixQMK PR #486)
// and the K3 V2 idle-sleep handling (SonixQMK PR #501).
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Keychron K6 (SN32F248BF + ITON Bluetooth module) board code:
//   - cable/BT slider (DIP 0) selects the host; the module is only talked to after bluetooth_init()
//   - Mac/Win slider (DIP 1) requests default layer K6_MAC_BASE_LAYER / K6_WIN_BASE_LAYER
//   - BT_PRF1..3: tap = switch profile, hold 3 s = pairing (profile key flashes blue)
//   - KC_BT_BAT: battery gauge on the number row
//   - Bluetooth idle: LEDs off after 10 min (connected) / 40 s (not connected), any key wakes

#include "quantum.h"
#include "iton_bt.h"
#include "connection.h"

#ifndef K6_MAC_BASE_LAYER
#    define K6_MAC_BASE_LAYER 0
#endif
#ifndef K6_WIN_BASE_LAYER
#    define K6_WIN_BASE_LAYER 2
#endif
#ifndef LED_PIN_ON_STATE
#    define LED_PIN_ON_STATE 1
#endif
#ifndef K6_IDLE_CONNECTED_MS
#    define K6_IDLE_CONNECTED_MS (10UL * 60UL * 1000UL)
#endif
#ifndef K6_IDLE_DISCONNECTED_MS
#    define K6_IDLE_DISCONNECTED_MS (40UL * 1000UL)
#endif

#define BT_BOOT_DELAY_MS         1000
#define BT_PROFILE_RESET_HOLD_MS 3000
#define BT_PAIRING_REPEAT_MS     100
#define BT_LED_CONNECTED_MS      2500
#define BT_BATT_QUERY_MS         60000
#define BT_BATT_SHOW_MS          5000
#define BT_BATT_FILL_STEP_MS     120

static const pin_t dip_pins[] = DIP_SWITCH_PINS;

// dip_switch_init() runs before bluetooth_init(): don't talk to the module before keyboard_post_init_kb().
static bool              bt_ready        = false;
static bool              bt_mode         = false;
static bool              bt_mode_sent    = false;
static uint16_t          bt_mode_timer   = 0;
static uint8_t           bt_profile      = 0;
static uint16_t          bt_held_keycode = 0;
static uint16_t          bt_held_timer   = 0;
static uint16_t          bt_pair_timer   = 0;
static volatile uint8_t  bt_led_state    = 0; // 0 idle, 1 pairing flash, 2 connected hold
static volatile uint16_t bt_led_timer    = 0;
static volatile uint8_t  bt_batt_level   = 0;
static volatile bool     bt_batt_due     = false;
static uint16_t          bt_batt_timer   = 0;
static bool              bt_batt_show    = false;
static uint16_t          bt_batt_show_timer = 0;
static bool              sleeping        = false;

static inline uint8_t number_row_led(uint8_t n) {
    return g_led_config.matrix_co[0][1 + n];
}

// Bluetooth profile keys Q/W/E
static inline uint8_t profile_led(uint8_t n) {
    return g_led_config.matrix_co[1][1 + n];
}

static void send_mode_to_module(void) {
    if (bt_mode) {
        iton_bt_switch_profile(bt_profile);
        iton_bt_enable_sleep();
        bt_batt_due = true;
    } else {
        iton_bt_mode_usb();
    }
}

static void apply_conn_mode(bool cable_active) {
    bt_mode = !cable_active;
    connection_set_host_noeeprom(bt_mode ? CONNECTION_HOST_BLUETOOTH : CONNECTION_HOST_USB);
    if (bt_mode_sent) send_mode_to_module();
}

bool dip_switch_update_kb(uint8_t index, bool active) {
    if (!dip_switch_update_user(index, active)) {
        return false;
    }
    if (index == 0 && bt_ready) {
        apply_conn_mode(active);
    } else if (index == 1) {
        default_layer_set((layer_state_t)1 << (active ? K6_MAC_BASE_LAYER : K6_WIN_BASE_LAYER));
    }
    return true;
}

void keyboard_post_init_kb(void) {
    bt_ready = true;
    // Select the host now, but defer the first module command like the stock firmware does.
    apply_conn_mode(!gpio_read_pin(dip_pins[0]));
    bt_mode_timer = timer_read();
    keyboard_post_init_user();
}

/* ---------- Idle sleep (Bluetooth) ---------- */
static void sleep_enter(void) {
    sleeping = true;
    rgb_matrix_set_suspend_state(true);
    gpio_write_pin(LED_CAPS_LOCK_PIN, !LED_PIN_ON_STATE);
}

static void sleep_exit(void) {
    sleeping = false;
    rgb_matrix_set_suspend_state(false);
    led_update_kb(host_keyboard_led_state());
}

bool led_update_kb(led_t led_state) {
    if (sleeping) {
        gpio_write_pin(LED_CAPS_LOCK_PIN, !LED_PIN_ON_STATE);
        return false;
    }
    bool res = led_update_user(led_state);
    if (res) led_update_ports(led_state);
    return res;
}

static void sleep_task(void) {
    if (sleeping) {
        if (!bt_mode || last_input_activity_elapsed() < 50) sleep_exit();
        return;
    }
    if (!bt_mode || bt_held_keycode || bt_led_state == 1) return;
    uint32_t limit = iton_bt_is_connected ? K6_IDLE_CONNECTED_MS : K6_IDLE_DISCONNECTED_MS;
    if (last_input_activity_elapsed() > limit) sleep_enter();
}

/* ---------- Keys ---------- */
bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_user(keycode, record)) {
        return false;
    }
    switch (keycode) {
        case KC_BT_BAT:
            if (record->event.pressed && bt_mode) {
                bt_batt_show       = true;
                bt_batt_show_timer = timer_read();
                iton_bt_query_battery_level();
            }
            return false;
        case BT_PRF1:
        case BT_PRF2:
        case BT_PRF3:
            if (!bt_mode) return false;
            if (record->event.pressed) {
                bt_profile      = keycode - BT_PRF1;
                bt_held_keycode = keycode;
                bt_held_timer   = timer_read();
                bt_pair_timer   = 0;
                iton_bt_switch_profile(bt_profile);
            } else if (keycode == bt_held_keycode) {
                bt_held_keycode = 0;
            }
            return false;
    }
    return true;
}

void housekeeping_task_kb(void) {
    if (!bt_mode_sent && timer_elapsed(bt_mode_timer) >= BT_BOOT_DELAY_MS) {
        bt_mode_sent = true;
        send_mode_to_module();
    }
    // Profile key held: keep asking the module to pair (as stock does).
    if (bt_mode && bt_held_keycode && timer_elapsed(bt_held_timer) >= BT_PROFILE_RESET_HOLD_MS && timer_elapsed(bt_pair_timer) >= BT_PAIRING_REPEAT_MS) {
        bt_pair_timer = timer_read();
        bt_led_state  = 1;
        bt_led_timer  = timer_read();
        iton_bt_enter_pairing();
    }
    // Battery: shortly after every (re)connect and periodically while connected.
    if (bt_mode_sent && bt_mode && (bt_batt_due || (iton_bt_is_connected && timer_elapsed(bt_batt_timer) >= BT_BATT_QUERY_MS))) {
        bt_batt_due   = false;
        bt_batt_timer = timer_read();
        iton_bt_query_battery_level();
    }
    sleep_task();
}

/* ---------- Module notifications (ISR context: only set flags) ---------- */
void iton_bt_entered_pairing(void) {
    bt_led_state = 1;
    bt_led_timer = timer_read();
}

void iton_bt_connection_successful(void) {
    bt_led_state = 2;
    bt_led_timer = timer_read();
    bt_batt_due  = true;
}

void iton_bt_disconnected(void) {
    bt_led_state = 0;
}

void iton_bt_battery_level(uint8_t level) {
    bt_batt_level = level;
}

void iton_bt_battery_voltage_low(void) {
    bt_batt_level = batt_below_30;
}

void iton_bt_battery_low_power_shutdown(void) {
    bt_batt_level = batt_below_30;
}

void iton_bt_battery_exit_low_battery_mode(void) {
    bt_batt_due = true;
}

/* ---------- LEDs: drawn after the keymap's indicators so pairing/battery stay visible ---------- */
bool rgb_matrix_indicators_advanced_kb(uint8_t led_min, uint8_t led_max) {
    if (!rgb_matrix_indicators_advanced_user(led_min, led_max)) {
        return false;
    }
    if (!bt_mode) {
        return true;
    }
    if (bt_led_state) {
        if (bt_led_state == 2 && timer_elapsed(bt_led_timer) >= BT_LED_CONNECTED_MS) {
            bt_led_state = 0;
            return true;
        }
        for (uint8_t i = led_min; i < led_max; i++) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
        if (bt_led_state == 2 || (timer_elapsed(bt_led_timer) % 500) < 250) {
            RGB_MATRIX_INDICATOR_SET_COLOR(profile_led(bt_profile), 0, 0, 255);
        }
        return true;
    }
    if (bt_batt_show) {
        uint16_t elapsed = timer_elapsed(bt_batt_show_timer);
        if (elapsed < BT_BATT_SHOW_MS) {
            uint8_t leds = 10, r = 0, g = 0, b = 0;
            switch (bt_batt_level) {
                case batt_below_30:      leds = 3; r = 180; break;
                case batt_between_30_70: leds = 7; r = 180; g = 72; break;
                case batt_above_70:      g = 180; break;
                default:                 b = 80; break; // not reported yet
            }
            uint8_t lit = elapsed / BT_BATT_FILL_STEP_MS + 1;
            for (uint8_t i = led_min; i < led_max; i++) {
                rgb_matrix_set_color(i, 1, 1, 1);
            }
            for (uint8_t i = 0; i < 10; i++) {
                bool on = i < leds && i < lit;
                RGB_MATRIX_INDICATOR_SET_COLOR(number_row_led(i), on ? r : 0, on ? g : 0, on ? b : 0);
            }
            return true;
        }
        bt_batt_show = false;
    }
    // Low battery: the profile key blinks red for 0.6 s every 4 s.
    if (bt_batt_level == batt_below_30 && (timer_read() % 4000) < 600) {
        RGB_MATRIX_INDICATOR_SET_COLOR(profile_led(bt_profile), 255, 0, 0);
    }
    return true;
}
