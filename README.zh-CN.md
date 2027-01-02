[English](README.md) | **简体中文**

<div align="center">

<img src="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/paeonia-icon.svg" width="68" alt="PaeoniaOS" />

# PaeoniaOS/plugin

面向 HarmonyOS 与 OpenHarmony 移植的可选扩展插件集，按插件目录独立隔离与授权。

[![CI 状态](https://img.shields.io/github/actions/workflow/status/PaeoniaOS/plugin/ci.yml?branch=main&style=flat-square&label=CI)](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml) [![最新版本](https://img.shields.io/github/v/release/PaeoniaOS/plugin?include_prereleases&style=flat-square&label=%E7%89%88%E6%9C%AC&color=23644C)](https://github.com/PaeoniaOS/plugin/releases) [![许可证：Multi-license](https://img.shields.io/badge/%E8%AE%B8%E5%8F%AF%E8%AF%81-Multi--license-23644C?style=flat-square)](LICENSE) [![官网文档](https://img.shields.io/badge/%E6%96%87%E6%A1%A3-PaeoniaOS-D62846?style=flat-square)](https://paeoniaos.com/zh/tools/plugins)

[总仓入口](https://github.com/PaeoniaOS/PaeoniaOS) | [官网文档](https://paeoniaos.com/zh/tools/plugins) | [机型矩阵](https://github.com/PaeoniaOS/devices) | [参与贡献](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.zh-CN.md)

</div>

> [!NOTE]
> PaeoniaOS 并非独立操作系统，仅为 HarmonyOS 与 OpenHarmony 非原生硬件移植提供开源适配代码，不托管固件（[`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md)）。

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/diagrams/ecosystem-map-zh-dark.svg" />
    <source media="(prefers-color-scheme: light)" srcset="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/diagrams/ecosystem-map-zh-light.svg" />
    <img src="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/diagrams/ecosystem-map-zh-light.svg" width="860" alt="PaeoniaOS 仓库与插件生态结构图" />
  </picture>
</p>

## 插件列表

| 插件 | 许可证 | 职责 |
| :--- | :--- | :--- |
| [`cb1-hdr`][cb1-readme] | `GPL-2.0-or-later` | 基于 `libreelec-CB1` 的动态 HDR 双层重建、RPU 解析与 ESSL 3.10 插件。 |
| [`registry/plugins.json`][reg-json] | `Apache-2.0` | 记录插件路径、协议与支持芯片平台（SoC）的机器可读索引。 |

[cb1-readme]: plugins/cb1-hdr/README.zh-CN.md
[reg-json]: registry/plugins.json

## 许可证边界

顶层 `Makefile`、`scripts/` 与 `registry/plugins.json` 使用 `Apache-2.0`；`plugins/<id>/` 下各插件按插件目录独立隔离（不与核心层静态链接），各自依据目录内的 `LICENSE` 与 `plugin.json` 单独构建。

如果将 `GPL-2.0-or-later` 插件通过 `dlopen` 载入 `Apache-2.0` 宿主进程，运行中的组合进程须按 `GPL-3.0-or-later` 履行义务。若希望宿主进程维持 `Apache-2.0`，请改用独立 CLI 进行进程外 IPC，或直接不启用该插件。

<details>
<summary>如何新增插件</summary>

1. 在 `plugins/<plugin-id>/` 下准备 `plugin.json`、`LICENSE`、`README.md`、`README.zh-CN.md`、`Makefile` 与 `tests/`。
2. 在 `registry/plugins.json` 中登记插件条目（体积较大的插件可通过 `external_repo` 指向独立仓库）。
3. 提交前跑通 `make hygiene && make all && make test`。

</details>

## 快速验证

前置依赖：推荐使用 `clang`（当 `PATH` 存在 `clang` 且未显式覆盖 `CC` 时 `Makefile` 自动选用，避免被 GNU Make 内置 `CC=cc` 覆盖；亦兼容 `gcc`）。

CI 范围：自动校验仓库卫生以及 `generic` 与 `xring-o1` 后端的宿主机 clang 编译与三模测试（ASan/UBSan/LSan、TSan）；目标显示合成、硬件 HDR 输出与下游 ARM64 交叉编译在 CI 外完成。

```bash
make hygiene
make all
make test
make test-sanitizers
make -C plugins/cb1-hdr SINK=generic all test
```

## 参考资料与致谢

- [`CroqueMr/libreelec-CB1`](https://github.com/CroqueMr/libreelec-CB1) 与 [`CroqueMr/CB1`](https://github.com/CroqueMr/CB1)（`GPL-2.0-or-later`）：上游动态 HDR 核心算法来源。
- [LLVM / Clang](https://llvm.org/)（`Apache-2.0 WITH LLVM-exception`）：推荐 C11 编译器与 Sanitizer 工具链。
- [Khronos Vulkan](https://www.vulkan.org/)：显示与 HDR 互操作规范生态参考。
- [Linux Kernel](https://www.kernel.org/)（`GPL-2.0-only`）与 [SPDX License List](https://spdx.org/licenses/)。

## 相关仓库

- 总仓 [`PaeoniaOS/PaeoniaOS`](https://github.com/PaeoniaOS/PaeoniaOS) 与[插件文档](https://paeoniaos.com/zh/tools/plugins)
- [`PaeoniaOS/core`](https://github.com/PaeoniaOS/core)、[`PaeoniaOS-Devices/xiaomi-xring-o1-bsp`](https://github.com/PaeoniaOS-Devices/xiaomi-xring-o1-bsp)、[`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md)

## 许可

- 具体协议以各插件目录为准，见 [`LICENSE`](LICENSE) 与 [`NOTICE`](NOTICE)。
- 贡献与安全约定：顶层框架与注册表采用 `Apache-2.0`，各插件目录遵循其自身 `LICENSE`（如 `plugins/cb1-hdr/` 为 `GPL-2.0-or-later`），每次提交须带 DCO 1.1 签名（`git commit -s`）；内存安全或码流解析漏洞请通过 GitHub Private Security Advisories 附 Sanitizer（`ASan`/`UBSan`/`TSan`）日志私密上报。
合规、贡献与安全：[`LEGAL.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.zh-CN.md) | [`CONTRIBUTING.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.zh-CN.md) | [`SECURITY.zh-CN.md`](https://github.com/PaeoniaOS/.github/blob/main/SECURITY.zh-CN.md)。
