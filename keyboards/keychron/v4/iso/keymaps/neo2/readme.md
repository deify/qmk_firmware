# NEO2 keymap for the Keychron V4 (ISO)

NEO2 as the default layout, German QWERTZ as the fallback, for macOS and Windows
(the host keyboard layout must be German). Usage is documented at the top of `keymap.c`.

## Base

| | |
|---|---|
| Upstream | [qmk/qmk_firmware](https://github.com/qmk/qmk_firmware), branch `master` |
| Snapshot in this fork | `base/qmk-master` |
| Changes vs. upstream | [compare](https://github.com/qmk/qmk_firmware/compare/master...deify:qmk_firmware:neo2_keychron_v4) |

Sibling branches with the same keymap: `neo2_keychron_k3_pro` (Keychron K3 Pro, Keychron QMK) and
`neo2_keychron_k6` (Keychron K6, SonixQMK).

## Build and flash

```sh
make keychron/v4/iso:neo2
# hold Esc while plugging in the cable (or Fn2 + Backspace) to enter the bootloader, then:
dfu-util -a 0 -d 0483:df11 -s 0x08000000:leave -D keychron_v4_iso_neo2.bin
```
