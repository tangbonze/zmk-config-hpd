# zmk-config-hpd

[English](./README.md) · **简体中文**

> **当前分支：** **`zmk-vial`** — 官方 ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) + 轨迹球 + 蓝牙优先 + KeebNERD Hub Control HID

**HPD** 分体人体工学键盘统一 ZMK 固件仓库（右手 **PMW3610 轨迹球**、左手 **EC11 旋转编码器**、**WS2812 RGB 底灯**），共维护三个分支：**`zmk-studio`**（默认）、**`DYA`** 和 **`zmk-vial`**。

## 固件分支与对比

| 分支 | ZMK 底座 | 改键工具 | 连接方式 | 核心特性 |
| --- | --- | --- | --- | --- |
| [`zmk-studio (默认)`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-studio) | 官方 ZMK `v0.3.0` | [ZMK Studio](https://zmk.studio/) | USB（默认免解锁） | 官方稳定版 ZMK，可视化键位与层编辑，PMW3610 轨迹球（自动鼠标/滚轮/狙击模式），EC11 编码器，RGB 底灯 |
| [`DYA`](https://github.com/tangbonze/zmk-config-hpd/tree/DYA) | `cormoran/zmk` `main+dya` + Zephyr 4.1 | [DYA Studio](https://studio.dya.cormoran.works/) | USB & Web Bluetooth | 运行时宏/组合键、逐层编码器改键、轨迹球实时调校、BLE 配置档管理、OS 识别与自动默认层、电池历史、看门狗、ZMK KeyTester（WebHID） |
| **`zmk-vial`**（当前） | 官方 ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) | [Vial](https://vial.rocks/) / Vial 桌面端 | USB + BLE（Vial 桌面端） | 兼容 QMK/Vial 键位、16 组宏、8 组 Tap Dance、8 组组合键、8 组键位覆盖、逐层编码器改键、轨迹球动态设置与专用键码、RGB 灯光页、矩阵测试 |

> **所有分支默认蓝牙优先（BLE preferred）**（通过 [`tangbonze/zmk-ble-priority`](https://github.com/tangbonze/zmk-ble-priority)）：BLE 未连接时自动回退 USB，`&out OUT_TOG` 仍可运行时切换。所有分支同时内置 **USB Raw HID (`0xFF69`)**（[`tangbonze/zmk-control-hid`](https://github.com/tangbonze/zmk-control-hid)），支持 [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/) 自动识别机型/分支/版本与一键进 DFU。

## 硬件规格

| 项目 | 说明 |
| --- | --- |
| 主控 | nice!nano v2 / Pro Micro 封装 nRF52840（`nice_nano//zmk`） |
| 配列 | 61 键（6 行 × 12 列矩阵，含编码器按下 / 额外键 `RC(5,0)`） |
| 主副手分工 | **右手 = 主机（Central）**（USB/BLE/改键 + PMW3610 轨迹球），**左手 = 副手（Peripheral）**（EC11 编码器） |
| 指针设备 | 右手 **PMW3610** 光学轨迹球（SPI1：SCK P0.29 / SDIO P0.31 / CS P0.22 / IRQ P0.20） |
| 编码器 | 左手 **EC11** 旋转编码器（P0.29 / P0.31） |
| 底灯 | **WS2812** RGB 底灯（SPI3 MOSI P0.11，每半 1 颗灯珠，开机默认开启 30% 亮度） |
| USB / BLE 名称 | 产品名：**`HPD by Keebnerd`** · 厂商名：**`Keebnerd`** · 蓝牙短名：**`HPD`** |
| 屏幕 | 无 |

## 固件产物（`zmk-vial`）

可从 **GitHub Releases（`zmk-vial-v1.0.0`）**、[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/) 或 **GitHub Actions → 最新运行 → Artifacts → `zmk-firmware`** 下载：

| 文件 | 半边 | 作用 |
| --- | --- | --- |
| `hpd_left.uf2` | 左手 | 副手（按键矩阵、EC11 编码器、WS2812 底灯） |
| `hpd_right.uf2` | 右手 | 主机（USB/BLE 连接、PMW3610 轨迹球、Vial USB + BLE、Control HID） |
| `settings_reset.uf2` | 任意 | 清除 NVS / 蓝牙绑定 / 运行时设置（切换分支或配对异常时使用） |

## 刷写步骤

1. 双击目标半边的 **RESET** 按键进入 `NICENANO` UF2 bootloader 模式。
2. 将 `hpd_right.uf2` 刷入 **右手（主机）**，`hpd_left.uf2` 刷入 **左手（副手）**。
3. 断电重启或重新插拔，等待左右半自动 BLE 配对。
4. 通过 USB 打开 [Vial](https://vial.rocks/) 或用 Vial 桌面端（USB / BLE）改键，也可在 [KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/) 管理固件。

> 从其他分支（如 `zmk-studio` 或 `DYA`）切换时，建议先给左右手各刷一次 `settings_reset.uf2`。

## 键位图

由 [`.github/workflows/keymap_drawer.yml`](./.github/workflows/keymap_drawer.yml) 调用 [`keymap-drawer`](https://github.com/caksoylar/keymap-drawer) 自动生成。

### 总览图

![HPD Keymap](./keymap-drawer/HPD.svg)

### 分层图

| 层 | 名称 | 说明 |
| --- | --- | --- |
| 0 | `QWRT` | 默认 QWERTY 层；编码器控制音量 |
| 1 | `NUM` | 数字 + 左手方向键；编码器控制滚轮 |
| 2 | `SYM` | 符号 + 蓝牙配置档管理（`BT_CLR`、`BT_SEL 0–2`） |
| 3 | `FUN` | F1–F12 + RGB 底灯控制 |
| 4 | `MOUSE` | 自动鼠标层（700 ms 超时）+ 左/中/右键 |
| 5 | `SCROLL` | 轨迹球滚轮层（XY 转滚轮 + 轴向吸附） |
| 6 | `SNIPE` | 精准狙击层（½× 降速） |

![QWRT](./keymap-drawer/layers/QWRT.svg)
![NUM](./keymap-drawer/layers/NUM.svg)
![SYM](./keymap-drawer/layers/SYM.svg)
![FUN](./keymap-drawer/layers/FUN.svg)
![MOUSE](./keymap-drawer/layers/MOUSE.svg)
![SCROLL](./keymap-drawer/layers/SCROLL.svg)
![SNIPE](./keymap-drawer/layers/SNIPE.svg)

## 本分支特性（`zmk-vial`）

- **Vial USB & BLE**：通过 [vial.rocks](https://vial.rocks/) 或 Vial 桌面端实时编辑键位、16 组宏、8 组 Tap Dance、8 组组合键、8 组键位覆盖与逐层编码器（`left_encoder`）。
- **轨迹球动态设置**：通过 `ft_vial` 轨迹球输入处理器（`CONFIG_FT_VIAL_TRACKBALL=y`）在 Vial 内直接配置自动鼠标（第 4 层，700 ms）、滚轮（第 5 层）、狙击（第 6 层）、CPI 比例、轴向翻转/交换与专用键码。
- **RGB 底灯控制**：Vial 界面内置 `qmk_rgblight` 灯光控制页。
- **KeebNERD Hub 接入**：内置 USB Raw HID 控制接口（`0xFF69`、`HID_2`，Vial 使用 `HID_1`），支持自动识别机型/分支/版本与一键进 DFU。
