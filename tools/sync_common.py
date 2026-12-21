#!/usr/bin/env python3
"""Copy the vendored win32-common sources into every application repo."""
from __future__ import annotations

import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
APPS = ["salaat-journal", "quran-offline", "isnad-offline", "salaat-guide"]


def main() -> int:
    src = ROOT / "src"
    for app in APPS:
        dst = ROOT.parent / app / "third_party" / "win32-common" / "src"
        dst.mkdir(parents=True, exist_ok=True)
        for old in dst.iterdir():
            if old.is_file():
                old.unlink()
        for file in sorted(src.iterdir()):
            if file.is_file():
                shutil.copyfile(file, dst / file.name)
        miniz_src = src / "third_party" / "miniz"
        miniz_dst = dst / "third_party" / "miniz"
        if miniz_src.is_dir():
            if miniz_dst.exists():
                shutil.rmtree(miniz_dst)
            shutil.copytree(miniz_src, miniz_dst)
        print(f"synced {app}/third_party/win32-common/src")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
