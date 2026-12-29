# zmk-config-hpd

**English** · [简体中文](./README.zh-CN.md)

> **Current branch:** **`zmk-vial`** — Official ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial)

Unified ZMK firmware repository for the **HPD** split keyboard, maintained across three branches: **`zmk-studio`** (default), **`DYA`**, and **`zmk-vial`**.

> **Common across all branches:** **BLE-preferred output** by default via [`tangbonze/zmk-ble-priority`](https://github.com/tangbonze/zmk-ble-priority) (automatic USB fallback whenever BLE is disconnected; `&out OUT_TOG` switches at runtime), plus **USB Raw HID (`0xFF69`)** via [`tangbonze/zmk-control-hid`](https://github.com/tangbonze/zmk-control-hid) for automatic detection, version checking, and one-click DFU in **[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)**.

## Firmware Branches & Comparison

| Branch | ZMK Base | Configurator | Connection | Key Features | Variants |
| --- | --- | --- | --- | --- | --- |
| [`zmk-studio (default)`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-studio) | Official ZMK `v0.3.0` | [ZMK Studio](https://zmk.studio/) | USB (unlocked by default) | Stable official ZMK release, visual keymap & layer editing, PMW3610 trackball, EC11 encoder, RGB underglow | Standard (Trackball + Encoder + RGB) |
| [`DYA`](https://github.com/tangbonze/zmk-config-hpd/tree/DYA) | `cormoran/zmk` `main+dya` + Zephyr 4.1 | [DYA Studio](https://studio.dya.cormoran.works/) | USB & Web Bluetooth | Runtime macros/combos/tap dance, runtime encoder, live trackball tuning, BLE profile manager, OS detection & auto default layer, chatter diagnostics, watchdog, battery history, ZMK KeyTester (WebHID) | Standard (Trackball + Encoder + RGB) |
| **`zmk-vial`** (current) | Official ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) | [Vial](https://vial.rocks/) / Vial desktop | USB + BLE (Vial desktop) | QMK/Vial-compatible keymap, 16 macros, 8 tap dances, 8 combos, 8 key overrides, per-layer encoder, runtime trackball settings & keycodes, RGB lighting tab, matrix tester | Standard (Trackball + Encoder + RGB) |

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

## Firmware Variants (`zmk-vial`)

Download from **[GitHub Releases (`zmk-vial-v1.0.1`)](https://github.com/tangbonze/zmk-config-hpd/releases/tag/zmk-vial-v1.0.1)**, **[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)**, or **GitHub Actions → latest run → Artifacts → `zmk-firmware`**:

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

## Using Vial (ZMK-Vial)

1. Flash both halves (right = central, left = peripheral).
2. Connect the **right half** (`HPD by Keebnerd`) over **USB** and open [Vial](https://vial.rocks/) or the Vial desktop app. For wireless editing, pair over Bluetooth and click **Connect Bluetooth** in a BLE-capable Vial desktop build (`CONFIG_FT_VIAL_BLE=y`).
- **Keyboard name:** `HPD by Keebnerd` (BLE: `HPD`, USB manufacturer: `Keebnerd`; definition: `config/ft_vial/hpd/ft_vial_keyboard.h`)
- **Unlock combo:** Hold the two top-left keys on the left half (default `ESC` and `1`) when Vial asks to unlock

### Vial Features
- Real-time keymap & layer editing (persisted on-keyboard via ZMK runtime keymap settings)
- **16 Macros** (1024 B), **8 Tap Dances**, **8 Combos**, **8 Key Overrides**
- Per-layer **EC11 encoder** remapping in Vial's **Encoders** tab
- **Trackball tuning** (`ft_vial`): Auto-Mouse (`layer 4`, 700 ms), Scroll (`layer 5`), Snipe (`layer 6`), CPI/axis options & custom trackball keycodes
- **RGB Underglow** (`qmk_rgblight`) lighting tab
- Built-in **Matrix tester**, Bluetooth keys (under **User**), and partial QMK settings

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

Prebuilt `.uf2` files are available under [GitHub Releases (`zmk-vial-v1.0.1`)](https://github.com/tangbonze/zmk-config-hpd/releases/tag/zmk-vial-v1.0.1), [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/), or **Actions → latest `zmk-vial` run → Artifacts → `zmk-firmware`**.

To build locally with ZMK `main` + `tangbonze/zmk-vial`:
```bash
west init -l config
west update
west zephyr-export
# Build entries match build.yaml (board: nice_nano//zmk)
```

## Dependencies

- [zmkfirmware/zmk](https://github.com/zmkfirmware/zmk) (`main`)
- [tangbonze/zmk-vial](https://github.com/tangbonze/zmk-vial)
- [tangbonze/zmk-pmw3610-driver](https://github.com/tangbonze/zmk-pmw3610-driver)
- [tangbonze/zmk-control-hid](https://github.com/tangbonze/zmk-control-hid) (`0xFF69` USB Raw HID)
- [tangbonze/zmk-ble-priority](https://github.com/tangbonze/zmk-ble-priority) (BLE-preferred output)

## License

MIT
