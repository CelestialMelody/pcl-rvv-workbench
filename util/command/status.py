#!/usr/bin/env python3
"""供 Bash 输出统一状态行；参数为状态、阶段、对象和可选细节。

运行：.venv/bin/python util/command/status.py ok build sample。
文件说明：doc/mirror/util/command/status.py.md。
"""

import argparse

from run import load_console


def main():
    parser = argparse.ArgumentParser(description='Print one terminal status.')
    parser.add_argument('status', choices=('ok', 'fail', 'warn', 'info', 'run', 'skip', 'pass'))
    parser.add_argument('phase')
    parser.add_argument('label')
    parser.add_argument('--detail')
    parser.add_argument('--path', help='display a path relative to the workbench')
    args = parser.parse_args()
    try:
        console = load_console()
        detail = console.path(args.path) if args.path else args.detail
        console.status(args.status, args.phase, args.label, detail)
    except (OSError, ValueError, TypeError) as error:
        parser.error(str(error))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
