"""采集与 perf-asm 共用的方法名、符号后缀和融合乘加数。"""
KERNELS = {
    'compiler-auto-vec': ('auto', 0),
    'rvv-clamp': ('clamp', 5),
    'rvv-safe': ('safe', 5),
    'rvv-horner': ('horner', 8),
    'rvv-split': ('split', 8),
}
METHODS = tuple(KERNELS)
REFERENCE = 'rvv-horner'
BENCHMARKS = ('atan2', 'atan2-register', 'atan2-mixed')
ARRAY = 'rvv-split'
REGISTER = 'rvv-register'
KERNELS[REGISTER] = ('register', KERNELS[ARRAY][1])
COMPARISON = (METHODS[0], ARRAY, REGISTER)


def methods_for(benchmark):
    if benchmark not in BENCHMARKS:
        raise ValueError(f'unknown benchmark: {benchmark}')
    return METHODS if benchmark == BENCHMARKS[0] else COMPARISON


def reference_for(benchmark):
    return REFERENCE if benchmark == BENCHMARKS[0] else ARRAY

# 文件说明见 doc/mirror/topic/common/rvv-math/atan2/perf/util/methods.py.md。
