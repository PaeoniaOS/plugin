# AGENTS.md (PaeoniaOS/plugin)

## 1. Identity & Real Status
- **Repository**: `PaeoniaOS/plugin` - Directory-isolated optional plugin catalog (`cb1-hdr` dynamic HDR processor).
- **Real Status**: `Host-Tested-Only` (CI and clean-container host checks only; downstream hardware bring-up is out-of-band).
- **Scope**: Tooling and source components for porting; **not** a standalone operating system, with **zero** vendor closed-source images, firmware, or proprietary binaries committed.

## 2. Directory Ownership & Key Symbols
- `Makefile`: root delegator selecting `clang` over Make default `CC=cc` when available.
- `registry/plugins.json`: plugin metadata and sink index.
- `plugins/cb1-hdr/`: `Makefile`, `src/`, `compat/`, `third_party/libreelec-cb1/`, `tests/`.
- `.paeonia-hygiene.json` (`profile: plugin`, delegated to `PaeoniaOS/.github/scripts/hygiene_gate.py`), `LICENSES/`, `NOTICE`.

## 3. Clean-Container Verified Commands & CI Boundary
```bash
make hygiene
make CC=clang all
make CC=clang test
make CC=clang test-sanitizers
```
- **CI Verifies**: hygiene plus host clang builds and sanitizer tests (ASan/UBSan/LSan, TSan) for generic and xring-o1 sinks.
- **CI Does NOT Verify**: target display composition, hardware HDR output, or downstream ARM64 cross-builds.

## 4. Hard Invariants
- **DCO 1.1**: Every commit requires `Signed-off-by: Name <email>` (`git commit -s`); preserve single-branch `main`.
- **License Boundary**: Top-level `Makefile`/`scripts/`/`registry/` are `Apache-2.0`; `plugins/cb1-hdr/` is `GPL-2.0-or-later` (`LGPL-2.1-or-later`/`MIT` components). Never mix `GPL-2.0-only` code into `Apache-2.0`/`MIT` directories or vice versa.
- **Zero Blobs & Zero Private URLs**: No vendor firmware/binaries/closed-source images, no workstation paths, and no uncreated/private repository 404 URLs.
- **No Middot Punctuation**: Keep docs, comments, and templates free of middot characters (`U+00B7` and `U+30FB`).
- **Cross-Repo Doc Sync**: On push/PR changes affecting layout, CLI, or status, sync this `README.md`/`README.zh-CN.md`, `PaeoniaOS/docs`, `PaeoniaOS/PaeoniaOS` (`manifests/devices.toml`), `PaeoniaOS/devices`, and org profile READMEs.

## 5. Anti-Hallucination & Known Limits
- Dynamic loading (`dlopen`) of `GPL-2.0-or-later` plugins into an `Apache-2.0` host triggers `GPL-3.0-or-later` terms for the combined process; isolate via IPC CLI if needed.
- Host CI builds `generic` and `xring-o1` sinks only; target display compositor HDR integration is verified downstream.
- Do not invent unexported scripts, unverified commands, or synthetic device test results; cite exact paths and exit codes.

## 6. PR Discipline
- Keep PRs in **Draft** until local self-checks, DCO sign-off, and cross-repo doc updates are complete.
- Do not insert bare `@username` or `@org/team` mentions in PR text, templates, or code comments.
- Preserve Scheme 1 single-user `.github/CODEOWNERS` routing (no `@.../team-*` entries).
