// Copyright 2026 deify
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// DIP index 0 = cable/Bluetooth slider (active = cable), index 1 = Mac/Win slider (active = Mac)
#define DIP_SWITCH_PINS { D5, D4 }

// Per row: R, B, G channel pins (same wiring as the SonixQMK sn32_master K6 port)
#define SN32F2XX_RGB_MATRIX_ROW_PINS { C6, C5, C4, C9, C8, C7, C12, C11, C10, B13, C14, C13, B14, B15, D3 }

#define ITON_BT_ENABLE_LED_STATE

// Keyboard-level keycode: show the battery level on the number row (Bluetooth only)
#define KC_BT_BAT QK_KB_0
