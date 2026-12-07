# NEO2 keymap for the Keychron K6 (ISO, RGB, SN32F248BF)

NEO2 as the default layout, German QWERTZ as the fallback, for macOS and Windows
(the host keyboard layout must be German). Usage is documented at the top of `keymap.c`.

## Base

| | |
|---|---|
| Upstream | [SonixQMK/qmk_firmware](https://github.com/SonixQMK/qmk_firmware), branch `sn32_develop` |
| Snapshot in this fork | `base/sonix-sn32_develop` |
| Changes vs. upstream | [compare](https://github.com/SonixQMK/qmk_firmware/compare/sn32_develop...deify:qmk_firmware:neo2_keychron_k6) |

On top of upstream this branch adds:

- the `iton_bt` fixes from [SonixQMK/qmk_firmware#485](https://github.com/SonixQMK/qmk_firmware/pull/485)
- a fix for the `sn32f2xx` LED driver (COL2ROW hardware PWM dropped a channel when the next row was dark)
- the K6 RGB ISO board with Bluetooth (`keyboards/keychron/k6/rgb/v2`)

Sibling branches with the same keymap: `neo2_keychron_k3_pro` (Keychron K3 Pro, Keychron QMK) and
`neo2_keychron_v4` (Keychron V4, official QMK).

## Build and flash

```sh
make keychron/k6/rgb/v2/iso:neo2
# Fn2 + Backspace enters the bootloader, then:
sonixflasher -v 0c45/7040 -f keychron_k6_rgb_v2_iso_neo2.bin
```
