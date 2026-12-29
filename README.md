# zmk-config-hpd

**English** · [简体中文](./README.zh-CN.md)

> **Current branch:** **`zmk-vial`** — Official ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) + Trackball + BLE-preferred + KeebNERD Hub Control HID

Unified ZMK firmware repository for the **HPD** split ergonomic keyboard with right-side **PMW3610 trackball**, left-side **EC11 rotary encoder**, and **WS2812 RGB underglow**, maintained across three branches: **`zmk-studio`** (default), **`DYA`**, and **`zmk-vial`**.

## Firmware Branches & Comparison

| Branch | ZMK Base | Configurator | Connection | Key Features |
| --- | --- | --- | --- | --- |
| [`zmk-studio (default)`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-studio) | Official ZMK `v0.3.0` | [ZMK Studio](https://zmk.studio/) | USB (unlocked by default) | Stable official ZMK release, visual keymap & layer editing, PMW3610 trackball (Auto-Mouse / Scroll / Snipe), EC11 encoder, RGB underglow |
| [`DYA`](https://github.com/tangbonze/zmk-config-hpd/tree/DYA) | `cormoran/zmk` `main+dya` + Zephyr 4.1 | [DYA Studio](https://studio.dya.cormoran.works/) | USB & Web Bluetooth | Runtime macros/combos, per-layer encoder remapping, live trackball tuning, BLE profile manager, OS detection & auto default layer, battery history, watchdog, ZMK KeyTester (WebHID) |
| **`zmk-vial`** (current) | Official ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) | [Vial](https://vial.rocks/) / Vial desktop | USB + BLE (Vial desktop) | QMK/Vial-compatible keymap, 16 macros, 8 tap dances, 8 combos, 8 key overrides, per-layer encoder remapping, runtime trackball settings & keycodes, RGB lighting tab, matrix tester |

> **All branches default to BLE-preferred output** via [`tangbonze/zmk-ble-priority`](https://github.com/tangbonze/zmk-ble-priority). USB remains available automatically whenever BLE is not connected, and `&out OUT_TOG` switches output priority at runtime. All branches also embed **USB Raw HID (`0xFF69`)** via [`tangbonze/zmk-control-hid`](https://github.com/tangbonze/zmk-control-hid) for automatic detection and one-click DFU in [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/).

## About HPD

| Item | Detail |
| --- | --- |
| Microcontroller | nice!nano v2 / Pro Micro footprint nRF52840 (`nice_nano//zmk`) |
| Layout | 61 keys (6 rows × 12 cols matrix, including bottom extra/encoder push key at `RC(5,0)`) |
| Split Role | **Right = Central** (USB/BLE/configurator + PMW3610 trackball), **Left = Peripheral** (EC11 encoder) |
| Pointing | Right-side **PMW3610** optical trackball (SPI1, SCK P0.29 / SDIO P0.31 / CS P0.22 / IRQ P0.20) |
| Encoder | Left-side **EC11** rotary encoder (P0.29 / P0.31) |
| Underglow | **WS2812** RGB underglow (SPI3 MOSI P0.11, 1 LED per half, enabled on startup at 30% brightness) |
| USB / BLE Name | Product: **`HPD by Keebnerd`** · Manufacturer: **`Keebnerd`** · BLE Short Name: **`HPD`** |
| Display | None |

## Firmware Artifacts (`zmk-vial`)

Download from **GitHub Releases (`zmk-vial-v1.0.0`)**, [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/), or **GitHub Actions → latest run → Artifacts → `zmk-firmware`**:

| Artifact | Half | Role |
| --- | --- | --- |
| `hpd_left.uf2` | Left | Peripheral (key matrix, EC11 encoder, WS2812 underglow) |
| `hpd_right.uf2` | Right | Central (USB/BLE host, PMW3610 trackball, Vial USB + BLE, Control HID) |
| `settings_reset.uf2` | Either | Clears NVS / BLE bonds / runtime settings when troubleshooting pairing |

## Flashing

1. Double-tap the **RESET** button on the target half to enter the `NICENANO` UF2 bootloader.
2. Flash `hpd_right.uf2` to the **right (central)** half and `hpd_left.uf2` to the **left (peripheral)** half.
3. Unplug/power-cycle both halves so they pair over BLE.
4. Open [Vial](https://vial.rocks/) (USB) or Vial desktop (USB / BLE), or manage firmware from [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/).

If switching from a different firmware branch (e.g., `zmk-studio` or `DYA`), flash `settings_reset.uf2` to both halves first.

## Keymap

Generated automatically by [`keymap-drawer`](https://github.com/caksoylar/keymap-drawer) via [`.github/workflows/keymap_drawer.yml`](./.github/workflows/keymap_drawer.yml).

### Combined Overview

![HPD Keymap](./keymap-drawer/HPD.svg)

### Per-Layer Diagrams

| Layer | Name | Notes |
| --- | --- | --- |
| 0 | `QWRT` | Base QWERTY layer; encoder = volume |
| 1 | `NUM` | Numbers + left-hand arrow cluster; encoder = scroll |
| 2 | `SYM` | Symbols + BLE profile controls (`BT_CLR`, `BT_SEL 0–2`) |
| 3 | `FUN` | F1–F12 + RGB underglow controls |
| 4 | `MOUSE` | Auto-mouse layer (700 ms timeout) + L/M/R click |
| 5 | `SCROLL` | Trackball scroll layer (XY-to-scroll with axis snap) |
| 6 | `SNIPE` | Precision slow-pointer layer (½× scaling) |

![QWRT](./keymap-drawer/layers/QWRT.svg)
![NUM](./keymap-drawer/layers/NUM.svg)
![SYM](./keymap-drawer/layers/SYM.svg)
![FUN](./keymap-drawer/layers/FUN.svg)
![MOUSE](./keymap-drawer/layers/MOUSE.svg)
![SCROLL](./keymap-drawer/layers/SCROLL.svg)
![SNIPE](./keymap-drawer/layers/SNIPE.svg)

## Key Features (`zmk-vial`)

- **Vial over USB & BLE**: edit keymaps, 16 macros, 8 tap dances, 8 combos, 8 key overrides, and per-layer encoder bindings (`left_encoder`) live via [vial.rocks](https://vial.rocks/) or Vial desktop.
- **Runtime Trackball Tuning**: `ft_vial` trackball input processor (`CONFIG_FT_VIAL_TRACKBALL=y`) exposes Auto-Mouse (`layer 4`, 700 ms), Scroll (`layer 5`), Snipe (`layer 6`), CPI scale, axis invert/swap options, and trackball custom keycodes directly inside Vial.
- **RGB Underglow Control**: `qmk_rgblight` lighting tab enabled in Vial definition.
- **KeebNERD Hub Integration**: USB Raw HID control interface (`0xFF69`, `HID_2`, while Vial uses `HID_1`) for model/branch/version detection and one-click DFU.
