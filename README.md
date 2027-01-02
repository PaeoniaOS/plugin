**English** | [简体中文](README.zh-CN.md)

<div align="center">

<img src="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/paeonia-icon.svg" width="68" alt="PaeoniaOS" />

# PaeoniaOS/plugin

Optional plugins for HarmonyOS and OpenHarmony ports, isolated per directory under their own licenses.

[![CI](https://img.shields.io/github/actions/workflow/status/PaeoniaOS/plugin/ci.yml?branch=main&style=flat-square&label=CI)](https://github.com/PaeoniaOS/plugin/actions/workflows/ci.yml) [![Release](https://img.shields.io/github/v/release/PaeoniaOS/plugin?include_prereleases&style=flat-square&label=Release&color=23644C)](https://github.com/PaeoniaOS/plugin/releases) [![License: Multi-license](https://img.shields.io/badge/License-Multi--license-23644C?style=flat-square)](LICENSE) [![Docs](https://img.shields.io/badge/Docs-PaeoniaOS-D62846?style=flat-square)](https://paeoniaos.com/tools/plugins)

[Flagship Hub](https://github.com/PaeoniaOS/PaeoniaOS) | [Docs](https://paeoniaos.com/tools/plugins) | [Device Matrix](https://github.com/PaeoniaOS/devices) | [Contributing](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.md)

</div>

> [!NOTE]
> PaeoniaOS is not a standalone operating system; it provides open-source porting code for HarmonyOS and OpenHarmony with zero hosted firmware ([`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md)).

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/diagrams/ecosystem-map-dark.svg" />
    <source media="(prefers-color-scheme: light)" srcset="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/diagrams/ecosystem-map-light.svg" />
    <img src="https://raw.githubusercontent.com/PaeoniaOS/.github/main/brand/diagrams/ecosystem-map-light.svg" width="860" alt="PaeoniaOS repository and plugin ecosystem map" />
  </picture>
</p>

## Plugins

| Plugin | License | Role |
| :--- | :--- | :--- |
| [`cb1-hdr`][cb1-readme] | `GPL-2.0-or-later` | Dynamic HDR dual-layer, RPU parser, and ESSL 3.10 plugin (`libreelec-CB1`). |
| [`registry/plugins.json`][reg-json] | `Apache-2.0` | Machine-readable index of every plugin directory and target SoC. |

[cb1-readme]: plugins/cb1-hdr/README.md
[reg-json]: registry/plugins.json

## Licensing Boundaries

Top-level build files (`Makefile`, `scripts/`, and `registry/plugins.json`) stay under `Apache-2.0`. Each directory under `plugins/<id>/` is isolated on its own and never statically linked into the core layer, so it builds under its own `LICENSE` and `plugin.json`.

If a host process loads a `GPL-2.0-or-later` plugin via `dlopen`, the combined process must follow `GPL-3.0-or-later` terms. To keep an `Apache-2.0` host process independent, call the standalone CLI over IPC or leave the plugin disabled.

<details>
<summary>Adding a new plugin</summary>

1. Create `plugins/<plugin-id>/` with `plugin.json`, `LICENSE`, `README.md`, `README.zh-CN.md`, `Makefile`, and `tests/`.
2. Register the plugin in `registry/plugins.json` (large plugins can reference an `external_repo` instead).
3. Run `make hygiene && make all && make test` before opening a pull request.

</details>

## Quick Start

Requires `clang` (preferred default when available on `PATH`, auto-selected over GNU Make's built-in `CC=cc`; `gcc` is also supported).

CI scope: runs hygiene plus host clang builds and sanitizer tests (ASan/UBSan/LSan, TSan) for `generic` and `xring-o1` sinks; target display composition, hardware HDR output, or downstream ARM64 cross-builds are verified outside CI.

```bash
make hygiene
make all
make test
make test-sanitizers
make -C plugins/cb1-hdr SINK=generic all test
```

## References & Credits

- [`CroqueMr/libreelec-CB1`](https://github.com/CroqueMr/libreelec-CB1) and [`CroqueMr/CB1`](https://github.com/CroqueMr/CB1) (`GPL-2.0-or-later`) — upstream dynamic HDR core algorithms.
- [LLVM / Clang](https://llvm.org/) (`Apache-2.0 WITH LLVM-exception`) — recommended C11 compiler and sanitizer toolchain.
- [Khronos Vulkan](https://www.vulkan.org/) — display and HDR interoperability ecosystem context.
- [Linux Kernel](https://www.kernel.org/) (`GPL-2.0-only`) and [SPDX License List](https://spdx.org/licenses/).

## Related

- [`PaeoniaOS/PaeoniaOS`](https://github.com/PaeoniaOS/PaeoniaOS) and [plugin docs](https://paeoniaos.com/tools/plugins)
- [`PaeoniaOS/core`](https://github.com/PaeoniaOS/core), [`PaeoniaOS-Devices/xiaomi-xring-o1-bsp`](https://github.com/PaeoniaOS-Devices/xiaomi-xring-o1-bsp), [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md)

## License

- Per-plugin licenses apply; see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE).
- Contributing & security: top-level harness/registry contributions are `Apache-2.0`, per-plugin directories follow their own `LICENSE` (`GPL-2.0-or-later` for `plugins/cb1-hdr/`), every commit requires DCO 1.1 (`git commit -s`), and memory-safety or parser vulnerabilities should be reported privately via GitHub Private Security Advisories with sanitizer (`ASan`/`UBSan`/`TSan`) output.
Legal, contributing & security: [`LEGAL.md`](https://github.com/PaeoniaOS/.github/blob/main/LEGAL.md) | [`CONTRIBUTING.md`](https://github.com/PaeoniaOS/.github/blob/main/CONTRIBUTING.md) | [`SECURITY.md`](https://github.com/PaeoniaOS/.github/blob/main/SECURITY.md).
