"""从根 Make 入口采集 DOTMOD 按轮配对，或读取同一批样本生成报告与图。

文件说明见 doc/mirror/topic/recognition/dotmod/perf/util/workflow.py.md。
"""

from functools import partial
from hashlib import sha256
from pathlib import Path
import sys

import presentation

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.workflow import (
    BoardWorkflow, METHODS, record_build, record_dependency, version_pointer,
)

TOPIC = 'recognition/dotmod'
BENCHMARK = 'dotmod_detect_templates'


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(set(sizes)) != len(sizes) or any(not 32 <= n <= 1024 or n % 4 for n in sizes):
        raise ValueError('BOARD_SIZES must list distinct widths in 32..1024 divisible by four')
    return sizes


def build_evidence(version, args, run):
    source = args.pcl / 'recognition'
    rvv_source = source if version == 'pcl' else args.build_dir / 'pcl-overlay/recognition'
    includes = () if version == 'pcl' else (rvv_source / 'include',)
    dotmod_sources = {
        mode: root / 'src/dotmod.cpp'
        for mode, root in zip(METHODS, (source, rvv_source), strict=True)
    }
    info = record_build(args, run, f'bench_{BENCHMARK}', 'dotmod',
                        ('dotmod', 'quantizable_modality', 'mask_map', f'bench_{BENCHMARK}'),
                        rvv_include_dirs=includes, source_paths={'dotmod': dotmod_sources})
    patched = ('src/dotmod.cpp', 'include/pcl/recognition/dotmod.h')
    paths = (*patched, 'src/quantizable_modality.cpp', 'src/mask_map.cpp',
             'include/pcl/recognition/quantized_map.h')
    info['topic_version'] = version
    info['pcl_source_sha256'] = {
        f'recognition/{path}': sha256(
            ((rvv_source if path in patched else source) / path).read_bytes()
        ).hexdigest()
        for path in paths
    }
    info['ordinary_dotmod_sha256'] = sha256(dotmod_sources[METHODS[0]].read_bytes()).hexdigest()
    for mode, root in zip(METHODS, (source, rvv_source), strict=True):
        record_dependency(args.build_dir, run, mode, 'dotmod', (root / patched[1],))
    benchmark_source = Path(__file__).resolve().parents[1] / 'src' / f'bench_{BENCHMARK}.cpp'
    info['benchmark_source_sha256'] = sha256(benchmark_source.read_bytes()).hexdigest()
    return info


def check_outputs(samples):
    expected = {}
    for row in samples:
        size = row['points']
        height, count, digest = (row['image_height'], row['detections'], row['checksum'])
        if (type(height) is not int or height != size * 3 // 4 or type(count) is not int or count <= 0
                or type(digest) is not int or not 0 <= digest < 2**64):
            raise ValueError(f'invalid detection check for width {size}, round {row["round"]}, {row["method"]}')
        result = dict(image_height=height, detections=count, checksum=digest)
        if expected.setdefault(str(size), result) != result:
            raise ValueError(f'detection count or checksum changed for width {size}')
    return dict(output_checks=expected)


if __name__ == '__main__':
    if len(sys.argv) < 3:
        raise SystemExit('expected TOPIC_VERSION and action from Make')
    version = sys.argv.pop(1)
    workflow = BoardWorkflow(TOPIC, BENCHMARK, presentation.CONFIG, 'image_width',
                             parse_sizes, partial(build_evidence, version), check_outputs, presentation,
                             latest_board=version_pointer('latest-board', version),
                             version=version)
    raise SystemExit(workflow.main())
