"""采集与 perf-asm 共用的方法名、符号后缀和融合乘加数。"""
KERNELS = {
    'compiler-auto-vec': ('auto', 0),
    'rvv-clamp': ('clamp', 7),
    'rvv-guarded': ('guarded', 7),
    'rvv-horner': ('horner', 6),
    'rvv-split': ('split', 6),
    'rvv-tail': ('tail', 5),
}
METHODS = tuple(KERNELS)
REFERENCE = 'rvv-guarded'
BENCHMARKS = ('exp', 'exp-register', 'exp-mixed')
ARRAY = 'rvv-tail'
REGISTER = 'rvv-register'
KERNELS[REGISTER] = ('register', KERNELS[ARRAY][1])
COMPARISON = (METHODS[0], ARRAY, REGISTER)


def methods_for(benchmark):
    if benchmark == 'expf':
        return METHODS
    if benchmark not in BENCHMARKS:
        raise ValueError(f'unknown benchmark: {benchmark}')
    return METHODS if benchmark == BENCHMARKS[0] else COMPARISON


def reference_for(benchmark):
    return REFERENCE if benchmark in (BENCHMARKS[0], 'expf') else ARRAY

# 文件说明见 doc/mirror/topic/common/rvv-math/exp/perf/util/methods.py.md。
