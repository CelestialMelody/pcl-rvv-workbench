"""FPFH 主题的板卡与离线入口。由根目录的 make board-benchmark、report 和 plot 调用。

输入为采样条件或已有运行编号。按批次保存构建、原始样本、报告与图。
文件说明见 doc/mirror/topic/features/fpfh/perf/util/workflow.py.md。
"""

from functools import partial
from hashlib import sha256
from math import isfinite
from pathlib import Path
import sys

import presentation

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.workflow import (
    BoardWorkflow, METHODS, record_build, record_dependency, version_pointer,
)

TOLERANCE = 2e-4


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(set(sizes)) != len(sizes) or any(not 1 <= n <= 4096 for n in sizes):
        raise ValueError('BOARD_SIZES must list distinct neighbor counts in 1..4096')
    return sizes


def build_evidence(version, args, run):
    feature_headers = args.pcl / 'features/include'
    rvv_headers = feature_headers if version == 'pcl' else args.build_dir / 'pcl-overlay/features/include'
    includes = () if version == 'pcl' else (rvv_headers,)
    info = record_build(args, run, 'bench_weighted_spfh', 'weighting',
                        ('bench_weighted_spfh',), rvv_include_dirs=includes)
    info['topic_version'] = version
    for mode, source in zip(METHODS, (feature_headers, rvv_headers), strict=True):
        headers = (source / 'pcl/features/fpfh.h', source / 'pcl/features/impl/fpfh.hpp')
        record_dependency(args.build_dir, run, mode, 'bench_weighted_spfh', headers)
    info['ordinary_weighting_sha256'] = sha256(
        (feature_headers / 'pcl/features/impl/fpfh.hpp').read_bytes()).hexdigest()
    info['pcl_weighting_sha256'] = sha256(
        (rvv_headers / 'pcl/features/impl/fpfh.hpp').read_bytes()).hexdigest()
    return info


def check_outputs(samples):
    errors = dict.fromkeys(METHODS, 0.0)
    for row in samples:
        error = row['max_abs_error']
        if type(error) not in (int, float) or not isfinite(error) or not 0 <= error <= TOLERANCE:
            raise ValueError(f'invalid per-bin check result for {row["points"]} neighbors, '
                             f'round {row["round"]}, {row["method"]}')
        method = row['method']
        errors[method] = max(errors[method], error)
    return dict(max_abs_error=errors)


if __name__ == '__main__':
    if len(sys.argv) < 3:
        raise SystemExit('expected TOPIC_VERSION and action from Make')
    version = sys.argv.pop(1)
    workflow = BoardWorkflow('features/fpfh', 'weighted_spfh', presentation.CONFIG, 'neighbors',
                             parse_sizes, partial(build_evidence, version), check_outputs, presentation,
                             requires_libraries=True, latest_board=version_pointer('latest-board', version),
                             version=version)
    raise SystemExit(workflow.main())
