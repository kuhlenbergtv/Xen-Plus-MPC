#!/usr/bin/env python3
"""Refresh an MPC plugin zip for Xen Plus with the current user-facing docs.

Copies INSTALL.txt, README.md (repo root), MANUAL.md, FX_GUIDE.md,
LIBRARY.md, SAMPLE-LOADING.md, and Content/user/samples/README.txt into
an existing plugin folder or release zip. Does not rebuild binaries,
skins, or the wave bank.

Usage:
  python3 tools/pack_mpc_release.py \\
      --from-zip /path/to/xen-plus-1.2.11-mpc.zip \\
      --out /path/to/xen-plus-1.2.11-mpc.docsprev.zip

  python3 tools/pack_mpc_release.py \\
      --from-dir "/path/to/AC3 Technologies - VST - Xen Plus" \\
      --out /path/to/out.zip
"""
from __future__ import annotations

import argparse
import shutil
import sys
import zipfile
from pathlib import Path

ENGINE = Path(__file__).resolve().parent.parent
REPO = ENGINE.parent
PLUGIN_DIR_NAME = "AC3 Technologies - VST - Xen Plus"
DOCS = [
    (ENGINE / "INSTALL.txt", "INSTALL.txt"),
    (REPO / "README.md", "README.md"),
    (ENGINE / "MANUAL.md", "MANUAL.md"),
    (ENGINE / "FX_GUIDE.md", "FX_GUIDE.md"),
    (ENGINE / "LIBRARY.md", "LIBRARY.md"),
    (ENGINE / "SAMPLE-LOADING.md", "SAMPLE-LOADING.md"),
]
SAMPLES_README = ENGINE / "Content/user/samples/README.txt"


def copy_docs(plugin: Path) -> None:
    plugin.mkdir(parents=True, exist_ok=True)
    for src, name in DOCS:
        if not src.is_file():
            raise SystemExit(f"missing doc: {src}")
        shutil.copy2(src, plugin / name)
    samples = plugin / "Content" / "user" / "samples"
    samples.mkdir(parents=True, exist_ok=True)
    if not SAMPLES_README.is_file():
        raise SystemExit(f"missing {SAMPLES_README}")
    shutil.copy2(SAMPLES_README, samples / "README.txt")


def extract_zip(src: Path, dest: Path) -> Path:
    with zipfile.ZipFile(src) as z:
        z.extractall(dest)
    plugin = dest / PLUGIN_DIR_NAME
    if not plugin.is_dir():
        raise SystemExit(f"{src} does not contain {PLUGIN_DIR_NAME}/")
    return plugin


def write_zip(root: Path, out: Path) -> None:
    """Zip so every member is under PLUGIN_DIR_NAME/."""
    out.parent.mkdir(parents=True, exist_ok=True)
    # Stable timestamps so rebuilds are easier to diff.
    stamp = (2026, 12, 5, 0, 0, 0)
    with zipfile.ZipFile(out, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for path in sorted(root.rglob("*")):
            if path.is_dir():
                continue
            rel = path.relative_to(root)
            arc = f"{PLUGIN_DIR_NAME}/{rel.as_posix()}"
            info = zipfile.ZipInfo(arc, date_time=stamp)
            info.compress_type = zipfile.ZIP_DEFLATED
            # Keep bank.bin stored if it doesn't compress well? Deflate is fine.
            data = path.read_bytes()
            z.writestr(info, data)


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    src = ap.add_mutually_exclusive_group(required=True)
    src.add_argument("--from-zip", type=Path, help="existing plugin release zip")
    src.add_argument("--from-dir", type=Path, help="existing unpacked plugin folder")
    ap.add_argument("--out", type=Path, required=True, help="destination zip")
    ap.add_argument("--stage", type=Path, help="optional staging directory to leave behind")
    args = ap.parse_args(argv)

    import tempfile

    tmp = None
    if args.from_zip:
        tmp = Path(tempfile.mkdtemp(prefix="xen-plus-pack-"))
        plugin = extract_zip(args.from_zip, tmp)
        cleanup_root = tmp
    else:
        src_dir = args.from_dir.resolve()
        if src_dir.name != PLUGIN_DIR_NAME:
            raise SystemExit(f"--from-dir must be the '{PLUGIN_DIR_NAME}' folder")
        tmp = Path(tempfile.mkdtemp(prefix="xen-plus-pack-"))
        plugin = tmp / PLUGIN_DIR_NAME
        shutil.copytree(src_dir, plugin, symlinks=False)
        cleanup_root = tmp

    try:
        if args.stage:
            if args.stage.exists():
                raise SystemExit(f"--stage already exists: {args.stage}")
            staged = args.stage
            shutil.copytree(plugin, staged)
            copy_docs(staged)
            write_zip(staged, args.out)
        else:
            copy_docs(plugin)
            write_zip(plugin, args.out)
    finally:
        if cleanup_root is not None and cleanup_root.exists() and args.stage is None:
            shutil.rmtree(cleanup_root, ignore_errors=True)
        elif cleanup_root is not None and cleanup_root.exists() and args.stage is not None:
            shutil.rmtree(cleanup_root, ignore_errors=True)

    print(f"wrote {args.out} ({args.out.stat().st_size} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
