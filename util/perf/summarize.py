#!/usr/bin/env python3
"""在主机上将一次采集的原始 JSONL 样本汇总成同目录的 summary.json。

主题通过 make perf-summary 传入样本路径、测量任务及比较方法。
文件说明：doc/mirror/util/perf/summarize.py.md
"""

import argparse
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.summary import summarize


def main():
    parser = argparse.ArgumentParser(description='Summarize paired benchmark samples on the host.')
    parser.add_argument('sample_file', type=Path)
    parser.add_argument('--benchmark', required=True)
    parser.add_argument('--baseline', required=True)
    parser.add_argument('--candidate', action='append', required=True)
    args = parser.parse_args()
    source = args.sample_file
    try:
        output = source.with_name('summary.json')
        if output.exists() and output.samefile(source):
            raise ValueError('sample input and summary output must be different files')
        with source.open(encoding='utf-8') as stream:
            summary = summarize(stream, benchmark=args.benchmark, baseline=args.baseline,
                                candidates=args.candidate)
        summary['source_file'] = source.name
        # 在同一文件系统完成替换，输入或写入失败时保留上一份完整汇总。
        with TemporaryDirectory(dir=output.parent) as scratch:
            pending = Path(scratch) / output.name
            pending.write_text(json.dumps(summary, indent=2, allow_nan=False) + '\n', encoding='utf-8')
            pending.replace(output)
    except (OSError, ValueError) as error:
        parser.exit(2, f'{source}: {error}\n')
    print(output.relative_to(ROOT) if output.is_relative_to(ROOT) else output)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
