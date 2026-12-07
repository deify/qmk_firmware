# NEO2 keymap for the Keychron K3 Pro (ISO, RGB)

NEO2 as the default layout, German QWERTZ as the fallback, for macOS and Windows
(the host keyboard layout must be German). Usage is documented at the top of `keymap.c`.

## Base

| | |
|---|---|
| Upstream | [Keychron/qmk_firmware](https://github.com/Keychron/qmk_firmware), branch `wls_2025q1` (Bluetooth support) |
| Snapshot in this fork | `base/keychron-wls_2025q1` |
| Changes vs. upstream | [compare](https://github.com/Keychron/qmk_firmware/compare/wls_2025q1...deify:qmk_firmware:neo2_keychron_k3_pro) |

Sibling branches with the same keymap: `neo2_keychron_k6` (Keychron K6, SonixQMK) and
`neo2_keychron_v4` (Keychron V4, official QMK).

## Build and flash

```sh
make keychron/k3_pro/iso/rgb:neo2
# hold Esc while plugging in the cable to enter the bootloader, then:
dfu-util -a 0 -d 0483:df11 -s 0x08000000:leave -D keychron_k3_pro_iso_rgb_neo2.bin
```
