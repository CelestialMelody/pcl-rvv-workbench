"""由根 Make 的板卡、报告和汇总入口管理数学实测与构建证据。"""
from functools import partial
from hashlib import sha256
import json
import math
from pathlib import Path
import sys

from methods import REFERENCE, BENCHMARKS, METHODS
import presentation

ROOT = Path(__file__).resolve().parents[6]
TOPIC = 'common/rvv-math/log'
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.summary import summarize
from util.lib.python.perf.workflow import BoardWorkflow, record_build, save, write


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(sizes) != len(set(sizes)) or any(not 1 <= n <= 2**22 for n in sizes):
        raise ValueError('BOARD_SIZES must list distinct element counts in 1..4194304')
    return sizes


def build_evidence(benchmark, args, run):
    program = f'bench_{benchmark}'
    units = ('bench_math', 'log')
    info = record_build(args, run, program, benchmark, units)
    evidence = run / 'build'
    for mode in ('compiler-auto-vec', 'rvv'):
        obj = args.build_dir / mode / 'obj'
        for unit in units:
            dependencies = (obj / f'{unit}.o.d').read_text()
            if unit == 'log':
                for name in ('log.hpp', 'log_coefficients.hpp'):
                    if str(ROOT / 'topic' / TOPIC / 'experiment' / name) not in dependencies:
                        raise ValueError(f'{mode}: missing experiment dependency {name}')
            write(evidence / f'{mode}-{unit}.d', dependencies)
    paths = ('experiment/log.cpp', 'experiment/log.hpp', 'experiment/log_coefficients.hpp',
             'perf/src/bench_math.cpp')
    sources = [f'topic/{TOPIC}/{path}' for path in paths] + ['util/lib/cpp/perf/timer.hpp']
    info['workbench_source_sha256'] = {
        path: sha256((ROOT / path).read_bytes()).hexdigest() for path in sources
    }
    return info


def method_order(rows):
    names = {row['method'] for row in rows}
    if names != set(METHODS):
        raise ValueError('unexpected sample methods')
    return METHODS


def reference_summary(rows, benchmark, methods):
    reference = REFERENCE
    candidates = tuple(method for method in methods[1:] if method != reference)
    return summarize((json.dumps(row) for row in rows if row['method'] != methods[0]),
                     benchmark=benchmark, baseline=reference, candidates=candidates)


def input_codes(sizes):
    """独立重建各档实际输入的位模式指纹。"""
    state, code = 0x261223, 14695981039346656037
    for i in range(max(sizes)):
        state = (state * 1664525 + 1013904223) & 0xffffffff
        word = 0x3f7f0000 + (state >> 15) if i % 2 else 0x800000 + state % 0x7f000000
        code = ((code ^ word) * 1099511628211) & 0xffffffffffffffff
        if i+1 in sizes:
            yield str(i+1), code


def check_outputs(benchmark, rows):
    if len({(row['iterations'], row['warmup']) for row in rows}) != 1:
        raise ValueError('expected one run with common iterations and warmup')
    inputs, outputs = {}, {}
    for row in rows:
        size, method = str(row['points']), row['method']
        inp, out, error = (row[k] for k in ('input_checksum', 'checksum', 'max_abs'))
        if any(type(code) is not int or not 0 <= code < 2**64 for code in (inp, out)):
            raise ValueError(f'invalid checksum at {size}/{method}')
        if type(error) not in (int, float) or not math.isfinite(error) or error < 0:
            raise ValueError(f'invalid absolute error at {size}/{method}')
        if error > (1.6e-5 if method == 'rvv-legacy' else 8e-6):
            raise ValueError('absolute error exceeds diagnostic budget')
        if inputs.setdefault(size, inp) != inp:
            raise ValueError(f'different input checksum at {size}/{method}')
        result = dict(checksum=out, max_abs=error)
        if outputs.setdefault(size, {}).setdefault(method, result) != result:
            raise ValueError(f'output changed across rounds at {size}/{method}')

    if inputs != dict(input_codes({int(n) for n in inputs})):
        raise ValueError('input differs from the binary32 generator')
    for size, results in outputs.items():
        if results['rvv-mask'] != results['rvv-horner']:
            raise ValueError(f'mask and Horner disagree at {size}')
    measures = {}
    for group in reference_summary(rows, benchmark, method_order(rows))['groups']:
        by_method = {}
        for method, median in group['median_speedup'].items():
            values = [round_['speedup'][method] for round_ in group['rounds']]
            by_method[method] = [median, min(values), max(values)]
        measures[str(group['points'])] = by_method
    return dict(output_checks=outputs, input_checksums=inputs, reference_ratios=measures)


def summarize_file(benchmark, source):
    lines = source.read_text().splitlines()
    rows = [json.loads(line) for line in lines if line.strip()]
    methods = method_order(rows)
    summary = summarize(lines, benchmark=benchmark, baseline=methods[0], candidates=methods[1:])
    summary['source_file'] = source.name
    checks = check_outputs(benchmark, rows)
    save(source.with_name('summary.json'), summary)
    save(source.with_name('rvv-reference-ratios.json'), checks['reference_ratios'])
    print(source.with_name('summary.json'))
    print(source.with_name('rvv-reference-ratios.json'))


def main():
    if len(sys.argv) < 3:
        raise SystemExit('expected BENCHMARK ACTION')
    benchmark = sys.argv.pop(1)
    topic = TOPIC
    if benchmark == 'logf':
        offline = ('report', 'report-detail', 'plot', 'print-run-dir', 'print-run-id', 'summarize')
        if sys.argv[1] not in offline or '--publish-report' in sys.argv:
            raise SystemExit('archived input is for offline review only')
        topic = 'common/rvv-math/logf'
    elif benchmark not in BENCHMARKS:
        raise SystemExit('expected log')
    if sys.argv[1:] and sys.argv[1] == 'summarize':
        if len(sys.argv) != 3:
            raise SystemExit('expected summarize SAMPLE_FILE')
        try:
            summarize_file(benchmark, Path(sys.argv[2]))
        except (OSError, ValueError, KeyError, TypeError) as error:
            raise SystemExit(str(error)) from error
        return 0
    workflow = BoardWorkflow(topic, benchmark, presentation.CONFIG, 'elements', parse_sizes,
                             partial(build_evidence, benchmark), partial(check_outputs, benchmark),
                             presentation, methods=METHODS, figure_root=ROOT / 'doc' / 'topic' / TOPIC / 'img', latest_board=f'latest-board-{benchmark}')
    return workflow.main()


if __name__ == '__main__':
    raise SystemExit(main())

# 文件说明见 doc/mirror/topic/common/rvv-math/log/perf/util/workflow.py.md。
