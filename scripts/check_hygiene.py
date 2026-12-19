#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Public CI hygiene and multi-license boundary gate for PaeoniaOS/plugin."""
from __future__ import annotations

import json
import os
import pathlib
import posixpath
import re
import subprocess
import sys

sys.dont_write_bytecode = True

ROOT = pathlib.Path(__file__).resolve().parents[1]

BINARY_EXTS = {
    ".so", ".o", ".a", ".ko", ".img", ".erofs", ".bin", ".fw", ".ta", ".dtb", ".dtbo", ".aml",
    ".hap", ".apk", ".zip", ".tar", ".gz", ".xz", ".zst", ".key", ".pem", ".der", ".p12",
    ".ttf", ".otf", ".sdf", ".mp4", ".mov",
}
IMAGE_EXTS = {".png", ".jpg", ".jpeg", ".webp", ".gif", ".ico"}
BAT_EXTS = {".bat", ".cmd"}
ALLOWED_IMAGE_PREFIXES = ("docs/", "brand/", "assets/")

FORBIDDEN_TEXT_PATTERNS = [
    ("host_home", re.compile(r"(?<![A-Za-z0-9_./-])/home/(?!(?:runner|ubuntu|user|debian|paeonia|paeoniaos|uniohos|builder|dev|yourname)(?![A-Za-z0-9._-])|<)[A-Za-z0-9._-]+/")),
    ("macos_users", re.compile(r"(?<![A-Za-z0-9_./-])/Users/(?!(?:runner|user|yourname|currentUser)(?![A-Za-z0-9._-])|<)[A-Za-z0-9._-]+/")),
    ("priv_key", re.compile(r"-----BEGIN (?:RSA |EC |DSA |OPENSSH |PGP )?PRIVATE KEY-----")),
    ("stale_so_name", re.compile(r"libdijun_cb1_(?:dyn_hdr|dovi)\.so")),
]
RX_BAT_CHCP_65001 = re.compile(r'(?:^|[\s&|(@\\])"?chcp(?:\.com)?"?\s+65001\b', re.I | re.M)
RX_BAT_SET_P = re.compile(r"(?:^|[\s&|(@])set\s*/p\b", re.I)
RX_BAT_CARET = re.compile(r"\^[()&|<>%]")


def _audit_bat(rel: str, raw: bytes) -> list[str]:
    errs: list[str] = []
    if raw.startswith(b"\xef\xbb\xbf"):
        errs.append(f"bat_utf8_bom:{rel}")
    if any(b > 0x7F for b in raw):
        errs.append(f"bat_non_ascii:{rel}")
    idx = 0
    n = len(raw)
    while idx < n:
        ch = raw[idx]
        if ch == 0x0D:
            if idx + 1 < n and raw[idx + 1] == 0x0A:
                idx += 2
                continue
            errs.append(f"bat_non_crlf:{rel}")
            break
        if ch == 0x0A:
            errs.append(f"bat_non_crlf:{rel}")
            break
        idx += 1
    txt = raw.decode("ascii", errors="ignore")
    if RX_BAT_CHCP_65001.search(txt):
        errs.append(f"bat_chcp_65001:{rel}")
    for ln in txt.splitlines():
        if RX_BAT_SET_P.search(ln):
            for q in re.findall(r'"([^"]*)"', ln):
                if RX_BAT_CARET.search(q):
                    errs.append(f"bat_set_p_caret:{rel}")
                    break
            else:
                continue
            break
    return errs


def main() -> int:
    errors: list[str] = []
    checked = 0

    reg_path = ROOT / "registry/plugins.json"
    if not reg_path.is_file():
        print("[FAIL] missing registry/plugins.json", file=sys.stderr)
        return 1

    reg = json.loads(reg_path.read_text(encoding="utf-8"))
    for entry in reg.get("plugins", []):
        if entry.get("external_repo"):
            continue
        pdir = ROOT / entry["path"]
        pjson = pdir / "plugin.json"
        plic = pdir / "LICENSE"
        if not pjson.is_file() or not plic.is_file():
            errors.append(f"plugin {entry['id']} missing plugin.json or LICENSE")
            continue
        meta = json.loads(pjson.read_text(encoding="utf-8"))
        if meta.get("license") != entry.get("license"):
            errors.append(f"plugin {entry['id']} license mismatch between registry and plugin.json")
        soname = meta.get("soname")
        if soname and soname not in entry.get("outputs", []):
            errors.append(f"plugin {entry['id']} soname {soname} missing from registry outputs")
        for sname, scfg in meta.get("sinks", {}).items():
            tip = scfg.get("target_install_path", "")
            if soname and tip and not tip.endswith("/" + soname):
                errors.append(f"plugin {entry['id']} sink {sname} target_install_path mismatch")

    raw_list = subprocess.check_output(["git", "-C", str(ROOT), "ls-files", "-z"])
    files = [x.decode("utf-8") for x in raw_list.split(b"\x00") if x]
    file_set = set(files)
    dir_set = {"."}
    for rel_s in files:
        parts = rel_s.split("/")
        for i in range(1, len(parts)):
            dir_set.add("/".join(parts[:i]))

    for rel_s in files:
        p = ROOT / rel_s
        if p.is_symlink():
            tgt = os.readlink(p)
            norm = posixpath.normpath(posixpath.join(posixpath.dirname(rel_s), tgt))
            if tgt.startswith(("/", "~")) or norm == ".." or norm.startswith("../") or (norm not in file_set and norm not in dir_set):
                errors.append(f"invalid symlink: {rel_s} -> {tgt}")
            continue
        if not p.is_file():
            continue
        checked += 1
        ext = p.suffix.lower()
        if ext in BINARY_EXTS:
            errors.append(f"forbidden binary artifact: {rel_s}")
            continue
        if ext in IMAGE_EXTS:
            if not rel_s.startswith(ALLOWED_IMAGE_PREFIXES):
                errors.append(f"image outside docs/brand/assets: {rel_s}")
            continue
        raw = p.read_bytes()
        if b"\x00" in raw:
            errors.append(f"NUL byte (binary file): {rel_s}")
            continue
        if ext in BAT_EXTS:
            errors.extend(_audit_bat(rel_s, raw))
        try:
            text = raw.decode("utf-8")
        except UnicodeDecodeError:
            errors.append(f"non-UTF-8 file: {rel_s}")
            continue
        for label, pat in FORBIDDEN_TEXT_PATTERNS:
            if label == "stale_so_name" and rel_s == "scripts/check_hygiene.py":
                continue
            if pat.search(text):
                errors.append(f"forbidden {label} pattern in {rel_s}")
        if p.suffix in {".c", ".h"}:
            head = "\n".join(text.splitlines()[:8])
            if "SPDX-License-Identifier:" not in head:
                errors.append(f"missing SPDX header in {rel_s}")
            if "plugins/cb1-hdr/" in rel_s and "GPL-3.0" in head:
                errors.append(f"GPL-3.0 header disallowed in cb1-hdr plugin: {rel_s}")

    for rf in (
        "LICENSE", "NOTICE", "README.md", "README.zh-CN.md", "Makefile",
        "LICENSES/Apache-2.0.txt", "LICENSES/GPL-2.0-or-later.txt", "LICENSES/LGPL-2.1-or-later.txt",
    ):
        if not (ROOT / rf).is_file():
            errors.append(f"missing required top-level file: {rf}")

    base_ref = os.environ.get("GITHUB_BASE_REF", "").strip()
    rev_range = f"origin/{base_ref}..HEAD" if base_ref else "HEAD~20..HEAD"
    try:
        revs = subprocess.check_output(
            ["git", "-C", str(ROOT), "rev-list", "--no-merges", rev_range],
            stderr=subprocess.DEVNULL, text=True,
        ).splitlines()
    except subprocess.CalledProcessError:
        revs = subprocess.check_output(["git", "-C", str(ROOT), "rev-list", "--no-merges", "--all"], text=True).splitlines()
    for rev in revs:
        if not rev.strip():
            continue
        body = subprocess.check_output(["git", "-C", str(ROOT), "show", "-s", "--format=%B", rev], text=True)
        if not re.search(r"^Signed-off-by:[ \t]+.+[ \t]+<[^<>\s@]+@[^<>\s@.]+(?:\.[^<>\s@.]+)+>[ \t\r]*$", body, re.M):
            errors.append(f"missing DCO Signed-off-by in commit {rev[:12]}")

    if errors:
        for e in errors:
            print(f"[FAIL] {e}", file=sys.stderr)
        return 1
    print(f"[PASS] PaeoniaOS/plugin hygiene & multi-license gate passed ({checked} files, 0 binaries, 0 leaks)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
