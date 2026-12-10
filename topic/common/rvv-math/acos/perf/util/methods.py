"""采样方法顺序、最终 ELF 符号后缀与 FMA 数，供采样和反汇编读取。"""
KERNELS = {
    'compiler-auto-vec': ('auto', 0),
    'rvv-powell-5': ('powell_5', 4),
    'rvv-powell-6': ('powell_6', 5),
    'rvv-powell-8': ('powell_8', 7),
    'rvv-angle-lp-6': ('angle_lp_6', 5),
    'rvv-nelder-mead-8': ('nelder_mead_8', 6),
}
METHODS = tuple(KERNELS)
REFERENCE = 'rvv-powell-6'
BENCHMARKS = ('acos', 'acute')

# 首轮 JSONL 的采样顺序。只在回看或复算已有批次时读取。
ARCHIVED_METHODS = (
    'compiler-auto-vec', 'rvv-deg5', 'rvv-lp5-historical', 'rvv-refit5', 'rvv-lp5',
    'rvv-remez1-5', 'rvv-angle-lp5', 'rvv-deg4', 'rvv-deg7', 'rvv-pcl8',
)


def reference_method(methods):
    return REFERENCE if REFERENCE in methods else ARCHIVED_METHODS[1]

# 文件说明见 doc/mirror/topic/common/rvv-math/acos/perf/util/methods.py.md。
