"""从最终 ELF 读取符号、导出反汇编并核对指定热函数。

库函数接收交叉 nm 或 objdump 路径和 ELF。点字段的 make perf-asm 经命令行
传入 objdump、ELF 和符号，将反汇编写入标准输出。
文件说明见 doc/mirror/util/lib/python/perf/disassembly.py.md。
"""

import argparse
import subprocess


def symbol_names(nm, binary, *options):
    output = subprocess.check_output([nm, *options, '-P', binary], text=True)
    return [line.split()[0] for line in output.splitlines() if line.strip()]


def disassemble(objdump, binary, symbol=None):
    command = [objdump, '-d']
    if symbol is not None:
        command.append(f'--disassemble={symbol}')
    return subprocess.check_output([*command, binary], text=True)


def has_function(assembly, symbol):
    # objdump 对缺失符号也可能返回零。
    return f'<{symbol}>:' in assembly


def disassemble_function(objdump, binary, symbol):
    assembly = disassemble(objdump, binary, symbol)
    if not has_function(assembly, symbol):
        raise ValueError(f'no disassembly for {symbol}')
    return assembly


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('objdump')
    parser.add_argument('binary')
    parser.add_argument('symbol')
    args = parser.parse_args()
    try:
        assembly = disassemble(args.objdump, args.binary, args.symbol)
    except OSError as error:
        parser.exit(127, f'{error}\n')
    except subprocess.CalledProcessError as error:
        print(error.output, end='')
        return error.returncode if error.returncode >= 0 else 128 - error.returncode
    print(assembly, end='', flush=True)
    if not has_function(assembly, args.symbol):
        parser.exit(1, f'{args.symbol}: function missing from disassembly\n')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
