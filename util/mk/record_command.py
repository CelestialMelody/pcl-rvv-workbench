#!/usr/bin/env python3
"""将实际编译 argv 保存为 Make 的配置依赖，内容相同时保留原时间戳。

输入：输出文件和 -- 后的完整编译命令；输出：工作目录与命令的纯文本文件。
使用：由 mk/topic.mk 在真实构建前调用，目录按需建立。
文件说明：doc/mirror/util/mk/record_command.py.md。
"""

import argparse
import os
from pathlib import Path
import shlex


def main():
    parser = argparse.ArgumentParser(description='Record changed compile arguments.')
    parser.add_argument('--output', required=True)
    parser.add_argument('--check', action='store_true', help='compare only; return 0 for a matching command')
    parser.add_argument('command', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    command = args.command[1:] if args.command[:1] == ['--'] else args.command
    if not command:
        parser.error('command is required')
    output = Path(args.output)
    text = 'cd ' + shlex.quote(str(Path.cwd())) + ' && ' + shlex.join(command) + '\n'
    try:
        unchanged = output.is_file() and output.read_text() == text
    except (OSError, UnicodeError):
        unchanged = False
    if args.check:
        return 0 if unchanged else 1
    if unchanged:
        return 0
    output.parent.mkdir(parents=True, exist_ok=True)
    temporary = output.with_name(output.name + f'.{os.getpid()}.tmp')
    try:
        temporary.write_text(text)
        temporary.replace(output)
    finally:
        temporary.unlink(missing_ok=True)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
