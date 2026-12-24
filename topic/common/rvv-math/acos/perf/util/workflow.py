"""由根 Make 的板卡、报告和汇总入口管理数学实测与构建证据。"""
from functools import partial
from hashlib import sha256
import json
import math
from pathlib import Path
import sys

from methods import ARCHIVED_METHODS, BENCHMARKS, METHODS, reference_method
import presentation

ROOT = Path(__file__).resolve().parents[6]
TOPIC = 'common/rvv-math/acos'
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
    units = ('bench_math', 'acos')
    info = record_build(args, run, program, benchmark, units)
    evidence = run / 'build'
    for mode in ('compiler-auto-vec', 'rvv'):
        obj = args.build_dir / mode / 'obj'
        for unit in units:
            write(evidence / f'{mode}-{unit}.d', (obj / f'{unit}.o.d').read_text())
    paths = ('experiment/acos.cpp', 'experiment/acos.hpp', 'experiment/acos_coefficients.hpp',
             'perf/src/bench_math.cpp')
    sources = [f'topic/{TOPIC}/{path}' for path in paths] + ['util/lib/cpp/perf/timer.hpp']
    info['workbench_source_sha256'] = {
        path: sha256((ROOT / path).read_bytes()).hexdigest() for path in sources
    }
    return info


def method_order(rows):
    names = {row['method'] for row in rows}
    for order in (METHODS, ARCHIVED_METHODS):
        if names == set(order):
            return order
    raise ValueError('sample methods differ from the current or archived method list')


def reference_summary(rows, benchmark, methods):
    reference = reference_method(methods)
    candidates = tuple(method for method in methods[1:] if method != reference)
    return summarize((json.dumps(row) for row in rows if row['method'] != methods[0]),
                     benchmark=benchmark, baseline=reference, candidates=candidates)


def check_outputs(benchmark, rows):
    if len({(row['iterations'], row['warmup']) for row in rows}) != 1:
        raise ValueError('expected one run with common iterations and warmup')
    layouts = {row.get('layout') for row in rows}
    if len(layouts) != 1:
        raise ValueError('mixed benchmark layouts')
    layout = layouts.pop()
    if layout is not None and (benchmark != 'acute' or layout not in ('staggered', 'independent')):
        raise ValueError('unexpected benchmark layout')
    inputs, outputs = {}, {}
    for row in rows:
        size, method = str(row['points']), row['method']
        if layout is not None:
            stride, offset = row.get('stride_floats'), row.get('output_offset')
            if type(stride) is not int or type(offset) is not int or not 0 <= offset < 4096:
                raise ValueError('invalid layout fields')
            if layout == 'staggered':
                if offset or not 0 <= stride - row['points'] < 1024 or stride % 1024 != 224:
                    raise ValueError('invalid staggered column layout')
            elif stride != 0:
                raise ValueError('independent columns cannot have a fixed stride')
        inp, out, error = (row[k] for k in ('input_checksum', 'checksum', 'max_abs_rad'))
        if any(type(code) is not int or not 0 <= code < 2**64 for code in (inp, out)):
            raise ValueError(f'invalid checksum at {size}/{method}')
        if type(error) not in (int, float) or not math.isfinite(error) or error < 0:
            raise ValueError(f'invalid angular error at {size}/{method}')
        if inputs.setdefault(size, inp) != inp:
            raise ValueError(f'different input checksum at {size}/{method}')
        result = dict(checksum=out, max_abs_rad=error)
        if outputs.setdefault(size, {}).setdefault(method, result) != result:
            raise ValueError(f'output changed across rounds at {size}/{method}')

    measures = {}
    for group in reference_summary(rows, benchmark, method_order(rows))['groups']:
        by_method = {}
        for method, median in group['median_speedup'].items():
            values = [round_['speedup'][method] for round_ in group['rounds']]
            by_method[method] = [median, min(values), max(values)]
        measures[str(group['points'])] = by_method
    checks = dict(output_checks=outputs, input_checksums=inputs, reference_ratios=measures)
    if layout is not None:
        checks['acute_layout'] = layout
    return checks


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
    if benchmark not in BENCHMARKS:
        raise SystemExit('expected acos or acute')
    if sys.argv[1:] and sys.argv[1] == 'summarize':
        if len(sys.argv) != 3:
            raise SystemExit('expected summarize SAMPLE_FILE')
        try:
            summarize_file(benchmark, Path(sys.argv[2]))
        except (OSError, ValueError, KeyError, TypeError) as error:
            raise SystemExit(str(error)) from error
        return 0
    workflow = BoardWorkflow(TOPIC, benchmark, presentation.CONFIG, 'elements', parse_sizes,
                             partial(build_evidence, benchmark), partial(check_outputs, benchmark),
                             presentation, methods=METHODS, latest_board=f'latest-board-{benchmark}',
                             archived_methods=ARCHIVED_METHODS)
    return workflow.main()


if __name__ == '__main__':
    raise SystemExit(main())

# 文件说明见 doc/mirror/topic/common/rvv-math/acos/perf/util/workflow.py.md。
