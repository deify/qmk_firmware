# Keychron K6 RGB ISO (SN32F248BF, Bluetooth)

A 65% hot-swappable wireless/wired keyboard. This port supports the RGB ISO variant with the
SN32F248BF microcontroller, including the ITON Bluetooth module (experimental).

* Keyboard Maintainer: [deify](https://github.com/deify)
* Hardware Supported: Keychron K6 RGB ISO (SN32F248BF)
* Hardware Availability: [Keychron](https://www.keychron.com/products/keychron-k6-wireless-mechanical-keyboard)

Make example for this keyboard (after setting up your build environment):

    make keychron/k6/rgb/v2/iso:default

Flashing example for this keyboard ([use SonixFlasherC](https://github.com/SonixQMK/SonixFlasherC)):

    make keychron/k6/rgb/v2/iso:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the key at (0,0) in the matrix (Esc) and plug in the keyboard
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available (Fn2 + Backspace in the default keymap)
* **Physical reset**: Short the BOOT pads on the PCB while plugging in the keyboard

## Bluetooth

* Cable/Bluetooth slider selects the connection, Mac/Win slider selects the base layer
* Fn1 + 1/2/3: Bluetooth profile, hold for 3 s to pair (the key flashes blue)
* Fn1 + B: battery level on the number row
