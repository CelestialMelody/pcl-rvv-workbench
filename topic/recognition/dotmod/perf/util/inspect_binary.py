"""核对两种 DOTMOD 程序中的本地生产符号、分流和 RVV 计分指令。

输入为最终 ELF 和交叉 nm/objdump。由根目录的 make verify 或 make perf-asm 调用。
"""

import argparse
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.disassembly import disassemble, symbol_names


def select(names, function, *, required=True):
    key = f'{len(function)}{function}E'
    matches = [name for name in names if name.startswith('_ZNK3pcl6DOTMOD') and key in name
               and '.' not in name]
    if len(matches) == 1 and required is not False:
        return matches[0]
    if not matches and required is not True:
        return None
    condition = {True: 'one', False: 'no', None: 'at most one'}[required]
    raise ValueError(f'expected {condition} local {function} symbol, found {len(matches)}')


def split_functions(text):
    headers = list(re.finditer(r'^([0-9a-f]+) <([^>]+)>:$', text, re.MULTILINE))
    ends = [match.start() for match in headers[1:]] + [len(text)]
    return {match[2]: text[match.start():end] for match, end in zip(headers, ends)}


def branches_to(text, symbol):
    return re.search(rf'\b(?:j|jal|jalr|c\.j|b\w+)\s+[^\n]*<{re.escape(symbol)}>', text)


def inspect(args):
    names = set(symbol_names(args.nm, args.binary, '--defined-only'))
    entry = select(names, 'detectTemplates')
    standard = select(names, 'detectTemplatesStandard', required=True if args.mode == 'rvv' else None)
    rvv = select(names, 'detectTemplatesRVV', required=args.mode == 'rvv')
    dynamic = set(symbol_names(args.nm, args.binary, '-D'))
    if dynamic.intersection({entry, standard, rvv}):
        raise ValueError('DOTMOD detection symbols must bind to the local production object')
    print(f'{args.mode}: local detectTemplates; explicit RVV {"present" if rvv else "absent"}')
    if not args.objdump:
        return

    asm = split_functions(disassemble(args.objdump, args.binary))
    chosen = rvv or standard
    entry_asm = asm[entry]
    if chosen and (not branches_to(entry_asm, chosen) or (rvv and branches_to(entry_asm, standard))):
        raise ValueError('the public entry does not exclusively branch to the requested implementation')
    callers = [name for name, body in asm.items() if branches_to(body, entry)]
    if not callers:
        raise ValueError('no linked call to the public detectTemplates entry')
    for caller in callers:
        for line in asm[caller].splitlines():
            if branches_to(line, entry):
                print(f'caller {caller}: {line.strip()}')

    hot = asm[chosen] if chosen else ''
    helpers = [name for name in asm if 'dotmodScoreWindowDirectRVV' in name]
    if rvv:
        for helper in helpers:
            if branches_to(hot, helper):
                hot += '\n' + asm[helper]
        for opcode in (r'vle8\.v', r'vand\.vv', r'vmsne\.v[ix]', r'vcpop\.m'):
            if not re.search(rf'\b{opcode}\s', hot):
                raise ValueError(f'RVV scoring is missing instruction pattern {opcode}')
        before = hot.split('vcpop.m', 1)[0]
        config = re.findall(r'vseti?vli\s+[^\n]+', before)
        if not config or f'e8,{args.group},' not in config[-1]:
            raise ValueError(f'expected e8,{args.group} before vcpop.m')
    elif helpers:
        raise ValueError('explicit scoring helper is present in the compiler-auto-vec binary')
    print(entry_asm)
    if hot:
        print(hot)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--nm', required=True)
    parser.add_argument('--objdump')
    parser.add_argument('--group', default='m8')
    parser.add_argument('--mode', choices=('compiler-auto-vec', 'rvv'), required=True)
    parser.add_argument('binary')
    try:
        inspect(parser.parse_args())
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f'{error}\n')


if __name__ == '__main__':
    main()
