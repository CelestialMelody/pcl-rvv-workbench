#!/usr/bin/env python3
"""检查 Make 声明的路径与工具，输出配置诊断。

输入：具名目录、文件、工具和输出位置；输出：一条成功或首个失败。
使用：由 mk/topic.mk 的 check-config/check-qemu 调用，不创建文件。
文件说明：doc/mirror/util/mk/check_inputs.py.md。
"""

import argparse
from pathlib import Path
import re
import shutil
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from util.command.run import load_console


def main():
    parser = argparse.ArgumentParser(description='Check declared build inputs.')
    parser.add_argument('--label', required=True)
    for name in ('make-path', 'directory', 'file', 'tool', 'output', 'name'):
        parser.add_argument('--' + name, nargs=2, action='append', default=[])
    args = parser.parse_args()
    try:
        console = load_console()
    except (OSError, ValueError, TypeError) as error:
        parser.error(str(error))
    try:
        for label, value in args.name:
            if re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]*', value) is None:
                raise ValueError(f'{label}: use a simple identifier')
        for kind in ('make_path', 'directory', 'file', 'tool', 'output'):
            for label, value in getattr(args, kind):
                if not value:
                    raise ValueError(f'{label}: set a non-empty path/name')
                if re.search(r'[\s#%:$\\]', value):
                    raise ValueError(f'{label}: use a path/name without whitespace or Make special characters')
                path = Path(value)
                if kind == 'directory' and not path.is_dir():
                    raise ValueError(f'{label}: directory not found: {value}')
                if kind == 'file' and not path.is_file():
                    raise ValueError(f'{label}: file not found: {value}')
                if kind == 'tool' and shutil.which(value) is None:
                    raise ValueError(f'{label}: executable not found: {value}')
        # 输出与只读输入分离，包含关系也会改变源码/安装树的内容。
        for output_label, output in args.output:
            destination = Path(output).resolve()
            for _, source in args.directory:
                origin = Path(source).resolve()
                if destination == origin or destination in origin.parents or origin in destination.parents:
                    raise ValueError(f'{output_label}: output overlaps input directory: {source}')
    except (OSError, ValueError, TypeError) as error:
        console.status('FAIL', 'config', args.label, str(error) + '; see config/local.mk')
        return 2
    console.status('OK', 'config', args.label)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
