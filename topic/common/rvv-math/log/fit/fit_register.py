"""由 make fit-register 重建九次多项式，核对接入补丁并写入指定批次 JSON。
文件说明见 doc/mirror/topic/common/rvv-math/log/fit/fit_register.py.md。
"""
import json
from pathlib import Path
import platform
import re
import struct
import sys

import numpy as np
import scipy
from scipy.optimize import linprog


def fit():
    # 固定零点和斜率。按最终 log1p 的相对误差加权，零点由公式保证。
    u = np.linspace(-1/3, 1/3, 16385)
    u = u[u != 0]
    y = np.log1p(u)
    basis = np.vander(u, 8, increasing=True) * u[:, None]**2
    start = np.array([(-1)**(i+1)/(i+2) for i in range(8)])
    target = (y - u - basis @ start) / abs(y) * 2**26
    b = basis / abs(y)[:, None]
    # 未知量是相对 Taylor 系数的修正量和最大残差，最后一列为误差界。
    ones = np.ones(len(u))
    result = linprog(
        np.r_[np.zeros(8), 1.],
        A_ub=np.vstack((np.c_[b, -ones], np.c_[-b, -ones])),
        b_ub=np.r_[target, -target], bounds=[(None, None)]*8 + [(0, None)],
        method="highs-ds",
        options={"primal_feasibility_tolerance": 1e-9,
                 "dual_feasibility_tolerance": 1e-9},
    )
    if not result.success:
        raise ArithmeticError(result.message)
    return (start + result.x[:-1] * 2**-26)[::-1]


def main(output, run):
    patch = Path(__file__).resolve().parents[1]/'patch/v1/rvv_math.hpp.patch'
    literals = re.findall(r'^\+.*broadcast\((-?0x[0-9a-f.]+p[+-]\d+)f\)',
                          patch.read_text(), re.MULTILINE)
    frozen = np.array([float.fromhex(x) for x in literals], dtype=np.float32)
    coefficients = fit()
    grid = (np.arange(500000)+0.5)/750000 - 1/3
    ref = np.log1p(grid)
    errors = []
    for p in (coefficients, frozen):
        delta = grid + grid*grid*np.polyval(p, grid) - ref
        errors.append(dict(absolute=float(max(abs(delta))),
                           relative=float(max(abs(delta / ref)))))

    def words(values):
        return [struct.pack('>f', x).hex() for x in values]

    generated, actual = words(coefficients), words(frozen)
    data = dict(run=run, python=platform.python_version(), numpy=np.__version__,
                scipy=scipy.__version__, solver="highs-ds", nonzero_samples=16384,
                interval=[-1/3, 1/3], residual_scale=2**26, descending=coefficients.tolist(),
                generated=generated, frozen=actual, check_samples=len(grid),
                ideal_and_frozen=errors)
    Path(output).write_text(json.dumps(data, indent=2, allow_nan=False)+'\n')
    if actual != generated or errors[-1]['relative'] > 4e-8:
        raise SystemExit('register coefficients or shifted-grid check failed')
    print('Verified 8 binary32 coefficients in the register patch')


if __name__ == '__main__':
    main(*sys.argv[1:])
