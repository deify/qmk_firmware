// Copyright 2026 deify
// SPDX-License-Identifier: GPL-2.0-or-later
// QMK "custom" Bluetooth driver backed by the ITON module (drivers/bluetooth/iton_bt.c).

#include "bluetooth.h"
#include "iton_bt.h"

void bluetooth_init(void) {
    iton_bt_init();
}

bool bluetooth_is_connected(void) {
    return iton_bt_is_connected;
}

uint8_t bluetooth_keyboard_leds(void) {
    return iton_bt_led_state;
}

void bluetooth_send_keyboard(report_keyboard_t *report) {
    iton_bt_send_keyboard(report);
}

void bluetooth_send_consumer(uint16_t usage) {
    iton_bt_send_consumer(usage);
}

void bluetooth_send_system(uint16_t usage) {
    iton_bt_send_system(usage);
}
