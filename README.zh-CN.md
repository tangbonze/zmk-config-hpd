# zmk-config-hpd

[English](./README.md) · **简体中文**

> **当前分支：** **`DYA`** — `cormoran/zmk` `main+dya` + Zephyr 4.1 + DYA Studio

**HPD** 分体键盘的统一 ZMK 固件仓库，提供三个分支：**`zmk-studio`**（默认）、**`DYA`** 与 **`zmk-vial`**。

> **全分支通用特性：** 通过 [`tangbonze/zmk-ble-priority`](https://github.com/tangbonze/zmk-ble-priority) 默认启用 **蓝牙优先输出**（BLE 未连接时自动回退 USB，`&out OUT_TOG` 可运行时切换）；内置 [`tangbonze/zmk-control-hid`](https://github.com/tangbonze/zmk-control-hid)（**USB Raw HID `0xFF69`**），支持在 **[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)** 中自动识别机型/分支/版本与一键进 DFU。

## 固件分支与功能对比

| 分支 | ZMK 底座 | 改键工具 | 连接方式 | 核心特性 | 变体 |
| --- | --- | --- | --- | --- | --- |
| [`zmk-studio (默认)`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-studio) | 官方 ZMK `v0.3.0` | [ZMK Studio](https://zmk.studio/) | USB（默认解锁） | 官方稳定版，可视化改键与层级编辑，PMW3610 轨迹球、EC11 编码器、RGB 底灯 | 标准版（轨迹球 + 编码器 + RGB） |
| **`DYA`**（当前） | `cormoran/zmk` `main+dya` + Zephyr 4.1 | [DYA Studio](https://studio.dya.cormoran.works/) | USB 与 Web Bluetooth | 运行时宏/组合键/Tap Dance、运行时编码器、轨迹球实时调参、BLE 配置档管理、OS 识别与自动默认层、抖键诊断、看门狗、电池历史、ZMK KeyTester 物理矩阵测试 | 标准版（轨迹球 + 编码器 + RGB） |
| [`zmk-vial`](https://github.com/tangbonze/zmk-config-hpd/tree/zmk-vial) | 官方 ZMK `main` + [`tangbonze/zmk-vial`](https://github.com/tangbonze/zmk-vial) | [Vial](https://vial.rocks/) / Vial 桌面端 | USB + BLE（Vial 桌面端） | QMK/Vial 兼容改键、16 宏、8 Tap Dance、8 组合键、8 Key Override、逐层编码器、轨迹球动态设置与键码、RGB 灯光页、矩阵测试 | 标准版（轨迹球 + 编码器 + RGB） |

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

## 固件变体（`DYA`）

前往 **[GitHub Releases（`DYA-v1.1.0`）](https://github.com/tangbonze/zmk-config-hpd/releases/tag/DYA-v1.1.0)**、**[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/)** 或 **GitHub Actions → 最新构建 → Artifacts → `zmk-firmware`** 下载：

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

## 使用 DYA Studio

1. 按主从角色刷写两半固件（右手 = 主机，左手 = 从机），在 Chrome/Edge（或 Android Chrome / iOS Bluefy）打开 <https://studio.dya.cormoran.works/>。
2. 通过 **USB（Web Serial）** 或 **蓝牙（Web Bluetooth）** 连接 **右手**（`HPD by Keebnerd`）。
3. `CONFIG_ZMK_STUDIO_LOCKING=n` 保持 **默认免解锁**。

### DYA 扩展功能
- **键位编辑器**（带实时按键高亮）
- **运行时宏、组合键与 Tap Dance**（浏览器内修改，无需重编译）
- **BLE 连接管理**（重命名、切换、解除配对）
- **OS 识别与自动默认层**
- **设备设置**（待机/休眠时间同步到从机）
- **诊断工具：** 抖键检测、看门狗、电池历史曲线
- **轨迹球实时调参：** CPI、轴向缩放/旋转/翻转、惯性、滚轮/狙击层与速度
- **运行时编码器：** 无需重新编译即可按层修改顺/逆时针动作
- **ZMK KeyTester（WebHID 物理矩阵测试）：** 用 USB 连接右手后打开
  <https://tangbonze.github.io/zmk-keyboard-tester/?config=https://github.com/tangbonze/zmk-config-hpd>

> ⚠️ `cormoran/zmk`（`main+dya`）属于实验性分支；追求极致稳定建议使用默认的 `zmk-studio` 分支。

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

预编译 `.uf2` 可在 [GitHub Releases（`DYA-v1.1.0`）](https://github.com/tangbonze/zmk-config-hpd/releases/tag/DYA-v1.1.0)、[KeebNERD Hub](https://tangbonze.github.io/keebnerd-hub/) 或 **Actions → 最新 `DYA` 构建 → Artifacts → `zmk-firmware`** 下载。

使用 `cormoran/zmk`（`main+dya`）+ Zephyr 4.1 本地构建：
```bash
make init-standalone
make build-all
```

## 依赖模块

- [cormoran/zmk](https://github.com/cormoran/zmk)（`main+dya` + Zephyr 4.1）
- DYA Studio 模块：`zmk-driver-pmw3610-with-custom-studio-rpc`、`zmk-behavior-runtime-sensor-rotate`、`zmk-module-runtime-input-processor`、`zmk-module-ble-management`、`zmk-module-settings-rpc`、`zmk-feature-custom-settings`、`zmk-feature-os-detection`、`zmk-feature-default-layer`、`zmk-feature-runtime-macro`、`zmk-feature-runtime-combo`、`zmk-feature-runtime-tapdance`、`zmk-feature-device-info`、`zmk-feature-watchdog`、`zmk-module-battery-history`
- [tangbonze/zmk-matrix-tester](https://github.com/tangbonze/zmk-matrix-tester)（WebHID 物理矩阵测试）
- [tangbonze/zmk-control-hid](https://github.com/tangbonze/zmk-control-hid)（`0xFF69` USB Raw HID）
- [tangbonze/zmk-ble-priority](https://github.com/tangbonze/zmk-ble-priority)（默认蓝牙优先）

## 许可证

MIT
