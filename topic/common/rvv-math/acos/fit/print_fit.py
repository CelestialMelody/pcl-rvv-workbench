#!/usr/bin/env python3
"""将一次拟合的 JSON 排成系数表。由根 Make 的 fit 目标调用。
文件说明见 doc/mirror/topic/common/rvv-math/acos/fit/print_fit.py.md。
"""
import argparse
import json
from pathlib import Path
import sys

from vecorge_console import Report, Table

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.command.run import load_console


def coefficient_table(fit):
    headers = ('Coefficient', 'Float64', 'Float32 bits')
    columns = [
        fit['coefficient_names'],
        [f'{value:.17g}' for value in fit['float64']],
        [f'0x{bits}' for bits in fit['float32_bits']],
    ]
    if legacy := fit.get('source_decimal_format'):
        headers += ('Legacy literal', 'Legacy bits')
        columns.extend((legacy['literals'], [f'0x{bits}' for bits in legacy['float32_bits']]))
    return Table(fit['method'], headers, list(zip(*columns, strict=True)),
                 right=tuple(range(1, len(headers))))


def main():
    parser = argparse.ArgumentParser(description='Show the coefficients in a completed acos fit.')
    parser.add_argument('result', type=Path)
    args = parser.parse_args()
    try:
        console = load_console()
    except (OSError, ValueError, TypeError) as error:
        parser.error(str(error))
    try:
        data = json.loads(args.result.read_text(encoding='utf-8'))
        fits = data if isinstance(data, list) else [data]
        tables = [coefficient_table(item) for item in fits]
    except (OSError, ValueError, TypeError, KeyError, AttributeError) as error:
        console.status('fail', 'fit', 'coefficient report', str(error))
        return 2
    context = [('Recipes', len(tables)), ('Result JSON', console.path(args.result))]
    console.report(Report('Fitted acos coefficients', context, tables))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
