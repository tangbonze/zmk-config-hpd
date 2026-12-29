# zmk-config-hpd

**English** · [简体中文](./README.zh-CN.md)

> **Current branch:** **`DYA`** — `cormoran/zmk` `main+dya` + Zephyr 4.1 + DYA Studio

Unified ZMK firmware repository for the **HPD** split keyboard, maintained across three branches: **`zmk-studio`** (default), **`DYA`**, and **`zmk-vial`**.

> **Common across all branches:** **BLE-preferred output** by default via [`tangbonze/zmk-ble-priority`](https://github.com/tangbonze/zmk-ble-priority) (automatic USB fallback whenever BLE is disconnected; `&out OUT_TOG` switches at runtime), plus **USB Raw HID (`0xFF69`)** via [`tangbonze/zmk-control-hid`](https://github.com/tangbonze/zmk-control-hid) for automatic detection, version checking, and one-click DFU in **[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)**.

## Firmware Branches & Comparison

| Branch | ZMK Base | Configurator | Connection | Key Features | Variants |
| --- | --- | --- | --- | --- | --- |
| [`zmk-studio (default)`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-studio) | Official ZMK `v0.3.0` | [ZMK Studio](https://zmk.studio/) | USB (unlocked by default) | Stable official ZMK release, visual keymap & layer editing, PMW3610 trackball, EC11 encoder, RGB underglow | Standard (Trackball + Encoder + RGB) |
| **`DYA`** (current) | `cormoran/zmk` `main+dya` + Zephyr 4.1 | [DYA Studio](https://studio.dya.cormoran.works/) | USB & Web Bluetooth | Runtime macros/combos/tap dance, runtime encoder, live trackball tuning, BLE profile manager, OS detection & auto default layer, chatter diagnostics, watchdog, battery history, ZMK KeyTester (WebHID) | Standard (Trackball + Encoder + RGB) |
| [`zmk-vial`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-vial) | Official ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) | [Vial](https://vial.rocks/) / Vial desktop | USB + BLE (Vial desktop) | QMK/Vial-compatible keymap, 16 macros, 8 tap dances, 8 combos, 8 key overrides, per-layer encoder, runtime trackball settings & keycodes, RGB lighting tab, matrix tester | Standard (Trackball + Encoder + RGB) |

## About HPD

**HPD** is a 61-key split ergonomic keyboard featuring a right-side **PMW3610 optical trackball**, a left-side **EC11 rotary encoder** (with push switch at `RC(5,0)`), and **WS2812 RGB underglow**.

| Item | Detail |
| --- | --- |
| Microcontroller | nice!nano v2 / Pro Micro footprint nRF52840 |
| Layout | 61 keys (6×12 matrix, including encoder push switch at `RC(5,0)`) |
| Split Role | **Right = Central** (USB/BLE/configurator + PMW3610), **Left = Peripheral** (EC11 encoder) |
| Pointing | Right-side **PMW3610** trackball (SPI1: SCK P0.29 / SDIO P0.31 / CS P0.22 / IRQ P0.20) |
| Encoder | Left-side **EC11** rotary encoder (P0.29 / P0.31) |
| Underglow | **WS2812** RGB underglow (SPI3 MOSI P0.11, 1 LED per half, on at startup at 30%) |
| Display | None |
| USB / BLE Name | Product: **`HPD by Keebnerd`** · Manufacturer: **`Keebnerd`** · BLE: **`HPD`** |

## Firmware Variants (`DYA`)

Download from **[GitHub Releases (`DYA-v1.1.0`)](https://github.com/tangbonze/zmk-config-hpd/releases/tag/DYA-v1.1.0)**, **[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)**, or **GitHub Actions → latest run → Artifacts → `zmk-firmware`**:

| Artifact | Half | Description |
| --- | --- | --- |
| `hpd_left.uf2` | Left (peripheral) | Key matrix, EC11 encoder, WS2812 underglow |
| `hpd_right.uf2` | Right (central) | USB/BLE host, PMW3610 trackball, configurator & Control HID |
| `settings_reset.uf2` | Either half | Clear saved pairing & runtime settings |

### Flashing Steps
1. Connect one half over USB and double-tap the Reset button to enter UF2 bootloader mode.
2. Drag the matching `.uf2` file onto the mounted USB drive (right = central, left = peripheral).
3. If the halves fail to pair after switching firmware branches, flash `settings_reset.uf2` on both halves first, then re-flash the normal firmware.

> ⚠️ Always flash each half's matching file (right = central, left = peripheral). Swapping central/peripheral firmware leaves the keyboard unresponsive.

## Using DYA Studio

1. Flash both halves (right = central, left = peripheral) and open <https://studio.dya.cormoran.works/> in Chrome/Edge (or Android Chrome / iOS Bluefy).
2. Connect to the **right half** (`HPD by Keebnerd`) via **USB (Web Serial)** or **Bluetooth (Web Bluetooth)**.
3. `CONFIG_ZMK_STUDIO_LOCKING=n` keeps Studio **unlocked by default**.

### DYA Extended Features
- **Keymap Editor** with live key highlighting
- **Runtime Macros, Combos & Tap Dance** edited in browser without reflashing
- **BLE Connection Management** (rename, switch, unpair profiles)
- **OS Detection & Automatic Default Layer**
- **Device Settings** (idle/sleep timeouts synced to peripheral half)
- **Diagnostics:** chatter detection, watchdog, battery history
- **Live Trackball Tuning:** CPI, axis scaling/rotation/inversion, inertia, scroll/snipe layers & speeds
- **Runtime Encoders:** remap CW/CCW actions per layer without rebuilding firmware
- **ZMK KeyTester (WebHID Physical Matrix):** connect the right half via USB and open
  <https://tangbonze.github.io/zmk-keyboard-tester/?config=https://github.com/tangbonze/zmk-config-hpd>

> ⚠️ `cormoran/zmk` (`main+dya`) is experimental; if stability matters most, use the default `zmk-studio` branch.

## Keymap Layout

Generated by [`keymap-drawer`](https://github.com/caksoylar/keymap-drawer) and automatically updated by `.github/workflows/keymap_drawer.yml`.
Full combined diagram: [`keymap-drawer/HPD.svg`](keymap-drawer/HPD.svg).

| Index | Layer | Contents |
| --- | --- | --- |
| 0 | `QWRT` | Base QWERTY; left encoder = volume |
| 1 | `NUM` | Numbers + left-hand arrow cluster; left encoder = scroll |
| 2 | `SYM` | Shifted symbols + Bluetooth profile controls (`BT_CLR`, `BT_SEL 0–2`) |
| 3 | `FUN` | `F1`–`F12`, RGB underglow controls, left/right `&bootloader` keys |
| 4 | `MOUSE` | Auto-mouse layer (700 ms timeout) + L/M/R click |
| 5 | `SCROLL` | Trackball scroll layer |
| 6 | `SNIPE` | Precision slow-pointer layer (½× scaling) |

**QWRT**

![QWRT](keymap-drawer/layers/QWRT.svg)

**NUM**

![NUM](keymap-drawer/layers/NUM.svg)

**SYM**

![SYM](keymap-drawer/layers/SYM.svg)

**FUN**

![FUN](keymap-drawer/layers/FUN.svg)

**MOUSE**

![MOUSE](keymap-drawer/layers/MOUSE.svg)

**SCROLL**

![SCROLL](keymap-drawer/layers/SCROLL.svg)

**SNIPE**

![SNIPE](keymap-drawer/layers/SNIPE.svg)

## Firmware Build

Prebuilt `.uf2` files are available under [GitHub Releases (`DYA-v1.1.0`)](https://github.com/tangbonze/zmk-config-hpd/releases/tag/DYA-v1.1.0), [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/), or **Actions → latest `DYA` run → Artifacts → `zmk-firmware`**.

To build locally with `cormoran/zmk` (`main+dya`) + Zephyr 4.1:
```bash
make init-standalone
make build-all
```

## Dependencies

- [cormoran/zmk](https://github.com/cormoran/zmk) (`main+dya` + Zephyr 4.1)
- DYA Studio modules: `zmk-driver-pmw3610-with-custom-studio-rpc`, `zmk-behavior-runtime-sensor-rotate`, `zmk-module-runtime-input-processor`, `zmk-module-ble-management`, `zmk-module-settings-rpc`, `zmk-feature-custom-settings`, `zmk-feature-os-detection`, `zmk-feature-default-layer`, `zmk-feature-runtime-macro`, `zmk-feature-runtime-combo`, `zmk-feature-runtime-tapdance`, `zmk-feature-device-info`, `zmk-feature-watchdog`, `zmk-module-battery-history`
- [tangbonze/zmk-matrix-tester](https://github.com/tangbonze/zmk-matrix-tester) (WebHID physical matrix)
- [tangbonze/zmk-control-hid](https://github.com/tangbonze/zmk-control-hid) (`0xFF69` USB Raw HID)
- [tangbonze/zmk-ble-priority](https://github.com/tangbonze/zmk-ble-priority) (BLE-preferred output)

## License

MIT
