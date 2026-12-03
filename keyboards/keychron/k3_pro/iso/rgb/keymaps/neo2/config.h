#pragma once

// Fn layers moved (see enum layers in keymap.c); keep Keychron's factory reset (Fn+J+Z) working.
#undef FN_KEY1
#undef FN_KEY2
#define FN_KEY1 MO(6)
#define FN_KEY2 MO(7)

// Small gap between synthesized taps; makes Alt-codes and dead-key sequences reliable over Bluetooth.
#define TAP_CODE_DELAY 5
