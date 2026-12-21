[English](README.md) | **简体中文**

# PaeoniaOS/plugin

[![CI 状态](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml/badge.svg)](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml) [![最新版本](https://img.shields.io/github/v/release/PaeoniaOS/plugin?include_prereleases&label=%E7%89%88%E6%9C%AC)](https://github.com/PaeoniaOS/plugin/releases) [![开源许可证：Multi-license](https://img.shields.io/badge/%E8%AE%B8%E5%8F%AF%E8%AF%81-Multi--license-23644C)](LICENSE) [![官方文档站](https://img.shields.io/badge/%E6%96%87%E6%A1%A3-PaeoniaOS_%E4%B8%AD%E6%96%87%E9%97%A8%E6%88%B7-D62846)](https://paeoniaos.github.io/docs/zh/tools/plugins)

**面向 HarmonyOS 与 OpenHarmony 移植的可选多协议插件集合（PaeoniaOS）**

> **官方文档专题**：[可选插件生态与边界文档：PaeoniaOS 文档站](https://paeoniaos.github.io/docs/zh/tools/plugins)  
> **项目定位与合规说明**：**把鸿蒙带到更多设备。** PaeoniaOS **并非独立操作系统**，而是将 HarmonyOS 与 OpenHarmony 移植到非原生硬件的开源项目（提供硬件适配层、内核校验、图形恢复与测试工具）。当前处于早期迭代阶段，公开仓库不托管闭源固件或商业预编译镜像；完整合规与非官方关联说明见 [`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md)。

---

## 1. 插件目录与结构总览

| 插件 ID / 入口 | 路径 | 开源协议 | 支持后端 / 平台 | 功能简介 |
| :--- | :--- | :--- | :--- | :--- |
| [`cb1-hdr`](plugins/cb1-hdr/README.zh-CN.md) | `plugins/cb1-hdr/` | `GPL-2.0-or-later` | `generic`（全平台通用）、`xring-o1` | 基于 `libreelec-CB1` 的 C11 动态 HDR 双层整数重建、零依赖 RPU 解析与 ESSL 3.10 着色器生成插件。 |
| [`registry/plugins.json`](registry/plugins.json) | `registry/` | `Apache-2.0` | 全平台通用 | 机器可读插件元数据注册表。 |

---

## 2. 许可证与运行态边界

- **仓库级单纯聚合（`GPLv2 Section 2`）**：顶层脚手架、`Makefile`、`scripts/` 与 `registry/plugins.json` 采用 `Apache-2.0`；`plugins/<id>/` 下的每个插件均独立编译，源码形态遵循各插件目录自身的 `LICENSE` 与 `plugin.json`，不改变 `PaeoniaOS/core` 与设备 BSP 源码仓的 `Apache-2.0` 授权。
- **运行态组合边界**：若在运行期将 `GPL-2.0-or-later` 插件（如 `cb1-hdr`）动态加载（`dlopen`）进 `Apache-2.0` 宿主进程，组合后的运行态产物须遵循 `GPL-3.0-or-later`（借助 `GPL-2.0-or-later` 的向上升级条款兼容 `Apache-2.0`）；如需保持宿主进程纯 `Apache-2.0`，请改用独立 CLI 进程外通信或不安装该可选插件。

### 如何贡献新插件

1. 在 `plugins/<plugin-id>/` 下创建独立目录，包含 `plugin.json`、`LICENSE`、`README.md`、`README.zh-CN.md`、`Makefile` 与宿主机可运行的 `tests/`；
2. 在 [`registry/plugins.json`](registry/plugins.json) 登记元数据（较大插件可通过 `external_repo` 字段指向独立仓库）；
3. 提交前确认 `make hygiene && make all && make test` 全绿，并使用 `git commit -s` 附带 DCO 1.1 签名。

---

## 3. 快速上手（构建与 Sanitizer 验证）

```bash
make all
make test
make test-sanitizers
```

按跨芯片通用模式单独构建插件：

```bash
make -C plugins/cb1-hdr SINK=generic all test
```

---

## 4. 相关仓库

- **官方文档站点**：[可选插件生态专题](https://paeoniaos.github.io/docs/zh/tools/plugins)
- **宿主运行态与芯片适配**：[`PaeoniaOS/core`](https://github.com/PaeoniaOS/core) 与 [`PaeoniaOS-Devices/xiaomi-xring-o1-bsp`](https://github.com/PaeoniaOS-Devices/xiaomi-xring-o1-bsp)
- **合规准则文档**：[`PaeoniaOS/.github/LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md)

---

## 5. 开源许可证与合规

- 完整多协议说明与上游归属见 [`LICENSE`](LICENSE) 与 [`NOTICE`](NOTICE)。
- **开源合规与贡献**：仅接收纯文本源码与配置（不含任何闭源固件或编译二进制），提交须附带 DCO 1.1 签名（`git commit -s`），详见 [`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md) 与 [`CONTRIBUTING.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.zh-CN.md)。
- **项目定位与非官方声明**：PaeoniaOS 并非独立操作系统，而是将 HarmonyOS 与 OpenHarmony 移植到非原生硬件的独立开源项目，与各芯片及终端厂商无隶属或背书关系，文中品牌名称仅用于硬件兼容说明。
