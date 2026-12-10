#!/usr/bin/env python3
"""在隔离目录准备供主题编译的 PCL 文件。

由 mk/pcl-overlay.mk 传入源树、原文件、基线补丁和候选补丁。
核对基线并应用候选，成功后输出到构建副本。
文件说明见 doc/mirror/util/mk/prepare_pcl_overlay.py.md。
"""

import argparse
from pathlib import Path
import shutil
import subprocess
import tempfile


def patch(directory, tool, filename, *, reverse=False, check=False):
    command = [
        tool, "--batch", "--forward", "--fuzz=0", "--no-backup-if-mismatch",
        "--reject-file=-", "-p1", "-d", str(directory), "-i", str(filename.resolve()),
    ]
    if reverse:
        command.append("--reverse")
    if check:
        command.append("--dry-run")
    return subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)


def apply_patch(directory, tool, filename, *, reverse=False):
    result = patch(directory, tool, filename, reverse=reverse)
    print(result.stdout, end="")
    if result.returncode:
        raise ValueError(f"Cannot apply {filename.name}")


def prepare(args):
    source = args.source.resolve()
    output = args.output.resolve()
    if source == output or source in output.parents or output in source.parents:
        raise ValueError("The overlay and PCL source must be separate directories")
    if any(name.is_absolute() or ".." in name.parts for name in (*args.copy, *args.file)):
        raise ValueError("Overlay files must use paths relative to the PCL source root")

    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as work:
        staging = Path(work)
        for name in args.copy:
            target = staging / name
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source / name, target)

        for base in args.base:
            forward = patch(staging, args.tool, base, check=True)
            if forward.returncode == 0:
                print(f"{base.name}: source already matches the base")
                continue
            reverse = patch(staging, args.tool, base, reverse=True, check=True)
            if reverse.returncode:
                print(forward.stdout, end="")
                print(reverse.stdout, end="")
                raise ValueError(f"{base.name}: source matches neither side of the patch")
            print(f"{base.name}: remove the existing change in the build copy")
            apply_patch(staging, args.tool, base, reverse=True)

        for candidate in args.patch:
            print(f"{candidate.name}: apply the workbench candidate")
            apply_patch(staging, args.tool, candidate)

        for name in args.file:
            if not (staging / name).is_file():
                raise ValueError(f"Missing generated file: {name}")
        for name in args.file:
            target = output / name
            target.parent.mkdir(parents=True, exist_ok=True)
            (staging / name).replace(target)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--tool", required=True)
    for name in ("copy", "file", "base", "patch"):
        parser.add_argument("--" + name, action="append", type=Path, default=[])
    try:
        prepare(parser.parse_args())
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
