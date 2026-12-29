**English** | [简体中文](README.zh-CN.md)

# PaeoniaOS/plugin

[![CI](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml/badge.svg)](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml) [![Latest Release](https://img.shields.io/github/v/release/PaeoniaOS/plugin?include_prereleases&label=Release)](https://github.com/PaeoniaOS/plugin/releases) [![License: Multi-license](https://img.shields.io/badge/License-Multi--license-23644C)](LICENSE) [![Docs Portal](https://img.shields.io/badge/Docs-PaeoniaOS_Portal-D62846)](https://paeoniaos.com/tools/plugins)

Optional multi-license plugins for HarmonyOS and OpenHarmony ports. Part of [`PaeoniaOS/PaeoniaOS`](https://github.com/PaeoniaOS/PaeoniaOS) ([docs](https://paeoniaos.com/tools/plugins)).

> HarmonyOS & OpenHarmony porting project (not a standalone operating system). No firmware or prebuilt images hosted; see [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md).

## Plugins

| ID | Path | License | Targets | Notes |
| :--- | :--- | :--- | :--- | :--- |
| [`cb1-hdr`](plugins/cb1-hdr/README.md) | `plugins/cb1-hdr/` | `GPL-2.0-or-later` | `generic`, `xring-o1` | C11 dynamic HDR FEL reconstruction, RPU parser, and ESSL 3.10 GLSL plugin (`libreelec-CB1`). |
| [`registry/plugins.json`](registry/plugins.json) | `registry/` | `Apache-2.0` | All | Machine-readable plugin index. |

## Licensing Boundaries

Top-level files (`Makefile`, `scripts/`, `registry/plugins.json`) are `Apache-2.0`; each directory under `plugins/<id>/` builds independently under its own `LICENSE` and `plugin.json` (mere aggregation under `GPLv2 Section 2`).

Loading a `GPL-2.0-or-later` plugin via `dlopen` into an `Apache-2.0` host process puts the combined runtime under `GPL-3.0-or-later`. To keep the host process `Apache-2.0`, call the standalone CLI over IPC or omit the plugin.

To add a plugin: place `plugin.json`, `LICENSE`, `README.md`, `README.zh-CN.md`, `Makefile`, and `tests/` under `plugins/<plugin-id>/`, register it in `registry/plugins.json` (or point `external_repo` elsewhere), and verify `make hygiene && make all && make test`.

## Build & Test

```bash
make hygiene
make all
make test
make test-sanitizers
make -C plugins/cb1-hdr SINK=generic all test
```

## Related

- [`PaeoniaOS/PaeoniaOS`](https://github.com/PaeoniaOS/PaeoniaOS) umbrella repo and [plugin docs](https://paeoniaos.com/tools/plugins)
- [`PaeoniaOS/core`](https://github.com/PaeoniaOS/core), [`PaeoniaOS-Devices/xiaomi-xring-o1-bsp`](https://github.com/PaeoniaOS-Devices/xiaomi-xring-o1-bsp), [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md)

## License

- Per-plugin licenses apply; see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE).
- Source and config only (no proprietary binaries). Commits require `git commit -s` (DCO 1.1). Unofficial project; see [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md) and [`CONTRIBUTING.md`](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.md).
