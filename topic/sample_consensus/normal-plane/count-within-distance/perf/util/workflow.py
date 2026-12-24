"""由 board-benchmark 和离线 Make 目标保存样本、验证计数并生成报告。

说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/util/workflow.py.md。
"""

from functools import partial
from hashlib import sha256
import sys

import presentation

from util.lib.python.perf.workflow import BoardWorkflow, ROOT, record_build, record_dependency

DATASETS = presentation.BENCHMARKS


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(set(sizes)) != len(sizes) or any(not 1 <= n <= 2**20 for n in sizes):
        raise ValueError("BOARD_SIZES must list distinct index counts in 1..1048576")
    return sizes


def build_evidence(topic, benchmark, version, args, run):
    unit = "bench_precomputed_angle" if benchmark.startswith("count-precomputed-angle") else "bench_normal_plane"
    topic_dir = ROOT / "topic" / topic
    impl_path = "sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp"
    math_path = "common/include/pcl/common/impl/rvv_math.hpp"
    overlay = args.build_dir / "pcl-overlay"
    has_patch = version != "pcl"
    patches = sorted((topic_dir / "patch" / version).glob("*.patch")) if has_patch else []
    has_math_patch = any(patch.name == "rvv_math.hpp.patch" for patch in patches)
    pcl_headers = overlay if has_patch else args.pcl
    includes = (overlay / "sample_consensus/include",) if has_patch else ()
    if has_math_patch:
        includes += (overlay / "common/include",)
    info = record_build(args, run, f"bench_{benchmark}", "count", (unit,), rvv_include_dirs=includes)
    info["count_version"] = version

    sources = {
        "ordinary_impl": args.pcl / impl_path,
        "pcl_impl": pcl_headers / impl_path,
        "pcl_math": (overlay if has_math_patch else args.pcl) / math_path,
        "point_access_traits": args.pcl / "common/include/pcl/rvv_point_traits.h",
        "pcl_point_load": args.pcl / "common/include/pcl/rvv_point_load.h",
        "pcl_point_load_impl": args.pcl / "common/include/pcl/impl/rvv_point_load.hpp",
        "driver": topic_dir / "perf/src" / f"{unit}.cpp",
        "fixture": topic_dir / "perf/include/bench_normal_plane.hpp",
        "plane_distance": pcl_headers / "sample_consensus/include/pcl/sample_consensus/sac_model_plane.h",
        "count_declaration": pcl_headers / "sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h",
    }
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit, (sources["ordinary_impl"],))
    rvv_headers = ("pcl_impl", "pcl_math", "point_access_traits", "pcl_point_load",
                   "pcl_point_load_impl", "plane_distance", "count_declaration")
    record_dependency(args.build_dir, run, "rvv", unit, (sources[header] for header in rvv_headers))
    for patch in patches:
        sources[f"patch/{patch.name}"] = patch
    info["source_sha256"] = {name: sha256(path.read_bytes()).hexdigest() for name, path in sources.items()}
    return info


def check_outputs(benchmark, rows):
    inliers = {}
    for row in rows:
        size = row["points"]
        expected = (size + (benchmark != "nan-tail")) // 2
        if (type(row["inliers"]) is not int or row["inliers"] != expected or
                type(row["count_sum"]) is not int or row["count_sum"] != expected * row["iterations"]):
            raise ValueError(f"count mismatch for {size} indices, round {row['round']}, {row['method']}")
        inliers[str(size)] = expected
    return dict(inliers=inliers)


if __name__ == "__main__":
    if len(sys.argv) < 4:
        raise SystemExit("expected TOPIC, BENCH and COUNT_VERSION from Make")
    topic, benchmark, version = sys.argv[1:4]
    del sys.argv[1:4]
    if benchmark not in DATASETS:
        raise SystemExit(f"expected BENCH from {', '.join(DATASETS)}")
    latest = f"latest-board-{benchmark}" if version == "v1" else f"latest-board-{benchmark}-{version}"
    workflow = BoardWorkflow(topic, benchmark, presentation.CONFIG, "indices", parse_sizes,
                             partial(build_evidence, topic, benchmark, version), partial(check_outputs, benchmark),
                             presentation, requires_libraries=True, latest_board=latest,
                             figure_root=ROOT / "doc" / "topic" / topic / "img",
                             version=version, version_field='count_version')
    raise SystemExit(workflow.main())
