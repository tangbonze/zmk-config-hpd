# zmk-config-hpd

[English](./README.md) · **简体中文**

> **当前分支：** **`zmk-vial`** — 官方 ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial)

**HPD** 分体键盘的统一 ZMK 固件仓库，提供三个分支：**`zmk-studio`**（默认）、**`DYA`** 与 **`zmk-vial`**。

> **全分支通用特性：** 通过 [`tangbonze/zmk-ble-priority`](https://github.com/tangbonze/zmk-ble-priority) 默认启用 **蓝牙优先输出**（BLE 未连接时自动回退 USB，`&out OUT_TOG` 可运行时切换）；内置 [`tangbonze/zmk-control-hid`](https://github.com/tangbonze/zmk-control-hid)（**USB Raw HID `0xFF69`**），支持在 **[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)** 中自动识别机型/分支/版本与一键进 DFU。

## 固件分支与功能对比

| 分支 | ZMK 底座 | 改键工具 | 连接方式 | 核心特性 | 变体 |
| --- | --- | --- | --- | --- | --- |
| [`zmk-studio (默认)`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-studio) | 官方 ZMK `v0.3.0` | [ZMK Studio](https://zmk.studio/) | USB（默认解锁） | 官方稳定版，可视化改键与层级编辑，PMW3610 轨迹球、EC11 编码器、RGB 底灯 | 标准版（轨迹球 + 编码器 + RGB） |
| [`DYA`](https://github.com/tangbonze/zmk-config-hpd/tree/DYA) | `cormoran/zmk` `main+dya` + Zephyr 4.1 | [DYA Studio](https://studio.dya.cormoran.works/) | USB 与 Web Bluetooth | 运行时宏/组合键/Tap Dance、运行时编码器、轨迹球实时调参、BLE 配置档管理、OS 识别与自动默认层、抖键诊断、看门狗、电池历史、ZMK KeyTester 物理矩阵测试 | 标准版（轨迹球 + 编码器 + RGB） |
| **`zmk-vial`**（当前） | 官方 ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) | [Vial](https://vial.rocks/) / Vial 桌面端 | USB + BLE（Vial 桌面端） | QMK/Vial 兼容改键、16 宏、8 Tap Dance、8 组合键、8 Key Override、逐层编码器、轨迹球动态设置与键码、RGB 灯光页、矩阵测试 | 标准版（轨迹球 + 编码器 + RGB） |

## 关于 HPD

**HPD** 是一款 61 键分体人体工学键盘，配备右手 **PMW3610 光学轨迹球**、左手 **EC11 旋转编码器**（带按压开关 `RC(5,0)`）与 **WS2812 RGB 底灯**。

| 项目 | 说明 |
| --- | --- |
| 微控制器 | nice!nano v2 / Pro Micro 兼容 nRF52840 |
| 配列 | 61 键（6×12 矩阵，含编码器按下键 `RC(5,0)`） |
| 主从角色 | **右手 = 主机 (Central)**（USB/BLE/改键 + PMW3610），**左手 = 从机 (Peripheral)**（EC11 编码器） |
| 指针设备 | 右手 **PMW3610** 轨迹球（SPI1：SCK P0.29 / SDIO P0.31 / CS P0.22 / IRQ P0.20） |
| 编码器 | 左手 **EC11** 旋转编码器（P0.29 / P0.31） |
| 底灯 | **WS2812** RGB 底灯（SPI3 MOSI P0.11，每半 1 颗灯珠，开机默认开启 30% 亮度） |
| 显示 | 无 |
| USB / BLE 名称 | 产品名：**`HPD by Keebnerd`** · 厂商名：**`Keebnerd`** · 蓝牙短名：**`HPD`** |

## 固件变体（`zmk-vial`）

前往 **[GitHub Releases（`zmk-vial-v1.0.1`）](https://github.com/tangbonze/zmk-config-hpd/releases/tag/zmk-vial-v1.0.1)**、**[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)** 或 **GitHub Actions → 最新构建 → Artifacts → `zmk-firmware`** 下载：

| 产物文件 | 对应半边 | 说明 |
| --- | --- | --- |
| `hpd_left.uf2` | 左手（从机） | 按键矩阵、EC11 编码器、WS2812 底灯 |
| `hpd_right.uf2` | 右手（主机） | USB/BLE 主机、PMW3610 轨迹球、改键接口与 Control HID |
| `settings_reset.uf2` | 任意半边 | 清除已保存的配对与运行时设置 |

### 刷写步骤
1. 用 USB 连接单半主控，双击 Reset 按钮进入 UF2 刷写盘模式。
2. 将对应的 `.uf2` 文件拖入磁盘（右手 = 主机，左手 = 从机）。
3. 切换固件分支后若两半无法配对，请先在两半上刷写 `settings_reset.uf2`，再重新刷写正常固件。

> ⚠️ 请务必刷入对应半边的固件（右手 = 主机，左手 = 从机），主从刷反会导致键盘无响应。

## 使用 Vial（ZMK-Vial）

1. 按主从角色刷写两半固件（右手 = 主机，左手 = 从机）。
2. 通过 **USB** 连接 **右手**（`HPD by Keebnerd`）并打开 [Vial](https://vial.rocks/) 或 Vial 桌面端。无线改键可在支持 BLE 的 Vial 桌面端配对后点击 **Connect Bluetooth**（`CONFIG_FT_VIAL_BLE=y`）。
- **键盘名称：** `HPD by Keebnerd`（BLE：`HPD`，USB 厂商：`Keebnerd`；定义文件：`config/ft_vial/hpd/ft_vial_keyboard.h`）
- **解锁组合键：** Vial 提示解锁时，按住左手左上角两个按键（默认 `ESC` 与 `1`）

### Vial 特性
- 实时键位与层级编辑（通过 ZMK 运行时键位存储持久化）
- **16 组宏**（1024 B）、**8 组 Tap Dance**、**8 组组合键**、**8 组 Key Override**
- 在 Vial **Encoders** 标签页按层配置左手 **EC11 编码器**
- **轨迹球动态设置**（`ft_vial`）：自动鼠标（第 4 层，700 ms）、滚轮（第 5 层）、狙击（第 6 层）、CPI/轴向与专用键码
- 内置 **RGB 底灯**（`qmk_rgblight`）灯光控制页
- 内置 **矩阵测试（Matrix tester）**、蓝牙键码（位于 **User** 分类）及部分 QMK 设置

## 键位布局

由 [`keymap-drawer`](https://github.com/caksoylar/keymap-drawer) 生成并通过 `.github/workflows/keymap_drawer.yml` 自动更新。
完整总览图：[`keymap-drawer/HPD.svg`](keymap-drawer/HPD.svg)。

| 索引 | 层名 | 内容 |
| --- | --- | --- |
| 0 | `QWRT` | 默认 QWERTY；左手编码器 = 音量 |
| 1 | `NUM` | 数字 + 左手方向键；左手编码器 = 滚轮 |
| 2 | `SYM` | 符号 + 蓝牙配置档控制（`BT_CLR`、`BT_SEL 0–2`） |
| 3 | `FUN` | `F1`–`F12`、RGB 底灯控制、左右半边 `&bootloader` 按键 |
| 4 | `MOUSE` | 自动鼠标层（700 ms 超时）+ 左/中/右键 |
| 5 | `SCROLL` | 轨迹球滚轮层 |
| 6 | `SNIPE` | 精准狙击降速层（½× 缩放） |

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

## 固件构建

预编译 `.uf2` 可在 [GitHub Releases（`zmk-vial-v1.0.1`）](https://github.com/tangbonze/zmk-config-hpd/releases/tag/zmk-vial-v1.0.1)、[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/) 或 **Actions → 最新 `zmk-vial` 构建 → Artifacts → `zmk-firmware`** 下载。

使用 ZMK `main` + `tangbonze/zmk-vial` 本地构建：
```bash
west init -l config
west update
west zephyr-export
# 构建目标见 build.yaml（board: nice_nano//zmk）
```

## 依赖模块

- [zmkfirmware/zmk](https://github.com/zmkfirmware/zmk)（`main`）
- [tangbonze/zmk-vial](https://github.com/tangbonze/zmk-vial)
- [tangbonze/zmk-pmw3610-driver](https://github.com/tangbonze/zmk-pmw3610-driver)
- [tangbonze/zmk-control-hid](https://github.com/tangbonze/zmk-control-hid)（`0xFF69` USB Raw HID）
- [tangbonze/zmk-ble-priority](https://github.com/tangbonze/zmk-ble-priority)（默认蓝牙优先）

## 许可证

MIT
