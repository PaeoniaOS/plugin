[English](README.md) | **简体中文**

# PaeoniaOS/plugin

[![CI 状态](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml/badge.svg)](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml) [![最新版本](https://img.shields.io/github/v/release/PaeoniaOS/plugin?include_prereleases&label=%E7%89%88%E6%9C%AC)](https://github.com/PaeoniaOS/plugin/releases) [![开源许可证：Multi-license](https://img.shields.io/badge/%E8%AE%B8%E5%8F%AF%E8%AF%81-Multi--license-23644C)](LICENSE) [![官方文档站](https://img.shields.io/badge/%E6%96%87%E6%A1%A3-PaeoniaOS_%E4%B8%AD%E6%96%87%E9%97%A8%E6%88%B7-D62846)](https://paeoniaos.com/zh/tools/plugins)

面向 HarmonyOS 与 OpenHarmony 移植的可选多协议插件仓库。所属总仓 [`PaeoniaOS/PaeoniaOS`](https://github.com/PaeoniaOS/PaeoniaOS)（[文档](https://paeoniaos.com/zh/tools/plugins)）。

> HarmonyOS 与 OpenHarmony 移植项目（并非独立操作系统）。不托管固件或预编译镜像，详见 [`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md)。

## 插件列表

| ID | 路径 | 协议 | 目标平台 | 说明 |
| :--- | :--- | :--- | :--- | :--- |
| [`cb1-hdr`](plugins/cb1-hdr/README.zh-CN.md) | `plugins/cb1-hdr/` | `GPL-2.0-or-later` | `generic`、`xring-o1` | 基于 `libreelec-CB1` 的 C11 动态 HDR 双层整数重建、RPU 解析与 ESSL 3.10 着色器插件。 |
| [`registry/plugins.json`](registry/plugins.json) | `registry/` | `Apache-2.0` | 通用 | 机器可读插件索引。 |

## 许可证边界

顶层 `Makefile`、`scripts/` 与 `registry/plugins.json` 为 `Apache-2.0`；`plugins/<id>/` 下各插件按各自 `LICENSE` 与 `plugin.json` 独立构建（`GPLv2 Section 2` 单纯聚合）。

将 `GPL-2.0-or-later` 插件通过 `dlopen` 载入 `Apache-2.0` 宿主进程时，运行态组合须按 `GPL-3.0-or-later` 履行。需保持宿主进程 `Apache-2.0` 时，改走独立 CLI 进程外 IPC 或不装该插件。

新增插件：在 `plugins/<plugin-id>/` 放置 `plugin.json`、`LICENSE`、`README.md`、`README.zh-CN.md`、`Makefile` 与 `tests/`，在 `registry/plugins.json` 登记（大插件可填 `external_repo`），并跑通 `make hygiene && make all && make test`。

## 构建与测试

```bash
make hygiene
make all
make test
make test-sanitizers
make -C plugins/cb1-hdr SINK=generic all test
```

## 相关仓库

- 总仓 [`PaeoniaOS/PaeoniaOS`](https://github.com/PaeoniaOS/PaeoniaOS) 与[插件文档](https://paeoniaos.com/zh/tools/plugins)
- [`PaeoniaOS/core`](https://github.com/PaeoniaOS/core)、[`PaeoniaOS-Devices/xiaomi-xring-o1-bsp`](https://github.com/PaeoniaOS-Devices/xiaomi-xring-o1-bsp)、[`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md)

## 许可

- 具体协议按各插件目录生效，见 [`LICENSE`](LICENSE) 与 [`NOTICE`](NOTICE)。
- 仅收源码与配置，不含闭源二进制；提交附 `git commit -s`（DCO 1.1）。非官方项目，详见 [`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md) 与 [`CONTRIBUTING.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.zh-CN.md)。
