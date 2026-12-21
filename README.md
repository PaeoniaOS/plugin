**English** | [简体中文](README.zh-CN.md)

# PaeoniaOS/plugin

[![CI](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml/badge.svg)](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml) [![Latest Release](https://img.shields.io/github/v/release/PaeoniaOS/plugin?include_prereleases&label=Release)](https://github.com/PaeoniaOS/plugin/releases) [![License: Multi-license](https://img.shields.io/badge/License-Multi--license-23644C)](LICENSE) [![Docs Portal](https://img.shields.io/badge/Docs-PaeoniaOS_Portal-D62846)](https://paeoniaos.github.io/docs/tools/plugins)

**Optional Multi-License Plugin Collection for HarmonyOS & OpenHarmony Porting (PaeoniaOS)**

> **Official Documentation**: [Plugin Ecosystem Guide — PaeoniaOS Docs Portal](https://paeoniaos.github.io/docs/tools/plugins)  
> **Project Scope & Compliance**: **Bringing HarmonyOS to more devices.** PaeoniaOS is **not a standalone operating system**; it is an open-source project porting HarmonyOS & OpenHarmony to non-native hardware (BSP, verification, recovery, and tooling). Currently under active development with zero proprietary firmware or prebuilt commercial images hosted; see [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md).

---

## 1. Plugin Catalog & Repository Layout

| Plugin ID / Path | Directory | SPDX License | Supported Sinks / Targets | Summary |
| :--- | :--- | :--- | :--- | :--- |
| [`cb1-hdr`](plugins/cb1-hdr/README.md) | `plugins/cb1-hdr/` | `GPL-2.0-or-later` | `generic` (all SoCs), `xring-o1` | C11 dynamic HDR FEL reconstruction, native RPU parser, and ESSL 3.10 GLSL plugin built on `libreelec-CB1`. |
| [`registry/plugins.json`](registry/plugins.json) | `registry/` | `Apache-2.0` | All platforms | Machine-readable plugin metadata catalog. |

---

## 2. Licensing & Runtime Boundary

- **Repository-Level Mere Aggregation (`GPLv2 Section 2`)**: Top-level scaffolding, `Makefile`, `scripts/`, and `registry/plugins.json` are `Apache-2.0`. Each plugin under `plugins/<id>/` is built independently under its own `LICENSE` and `plugin.json` without changing the `Apache-2.0` license of `PaeoniaOS/core` or device BSP repositories in source form.
- **Runtime Combination**: If a `GPL-2.0-or-later` plugin (such as `cb1-hdr`) is dynamically loaded (`dlopen`) into an `Apache-2.0` host process, the combined runtime work must satisfy `GPL-3.0-or-later` (compatible with `Apache-2.0` via the "or later" clause). To keep a host process strictly `Apache-2.0`, run the plugin's standalone CLI over out-of-process IPC or omit the optional plugin.

### Contributing a New Plugin

1. Create `plugins/<plugin-id>/` with its own `plugin.json`, `LICENSE`, `README.md`, `README.zh-CN.md`, `Makefile`, and host-runnable `tests/`.
2. Register the plugin entry in [`registry/plugins.json`](registry/plugins.json) (external repositories are supported via `external_repo`).
3. Ensure `make hygiene && make all && make test` passes with DCO 1.1 `Signed-off-by` commits.

---

## 3. Quick Start (Build & Sanitizer Tests)

```bash
make all
make test
make test-sanitizers
```

Build a single plugin in platform-agnostic generic mode:

```bash
make -C plugins/cb1-hdr SINK=generic all test
```

---

## 4. Related Repositories

- **Official Documentation Portal**: [Plugins Architecture & Guide](https://paeoniaos.github.io/docs/tools/plugins)
- **Host Core & Silicon Consumer**: [`PaeoniaOS/core`](https://github.com/PaeoniaOS/core) and [`PaeoniaOS-Devices/xiaomi-xring-o1-bsp`](https://github.com/PaeoniaOS-Devices/xiaomi-xring-o1-bsp)
- **Compliance Guidelines**: [`PaeoniaOS/.github/LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md)

---

## 5. License & Compliance

- See [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE) for repository-wide multi-license details and upstream attributions.
- **Compliance & Contributing**: Source and configuration only (zero proprietary binaries); commits require DCO 1.1 sign-off (`git commit -s`). See [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md) and [`CONTRIBUTING.md`](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.md).
- **Non-Affiliation**: PaeoniaOS is not a standalone operating system; it is an independent open-source project porting HarmonyOS & OpenHarmony to non-native hardware, not affiliated with any silicon or device vendor; brand names are used solely for hardware compatibility identification.
