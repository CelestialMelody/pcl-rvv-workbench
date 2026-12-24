"""make fit 从残差求六次系数，核对两张冻结表，写入本次 fit.json。
文件说明见 doc/mirror/topic/common/rvv-math/exp/fit/fit.py.md。
"""
import json
import platform
from pathlib import Path
import re
import struct
import sys

import numpy as np
import scipy
from scipy.optimize import linprog

HEADER = Path(__file__).resolve().parents[1] / "experiment/exp_coefficients.hpp"
LEGACY = [0.9999999999876557, 1.000000000027863, 0.5000000053614374,
          0.16666666439294, 0.04166635362288752, 0.008333359419394903,
          0.001394106053653905, 0.0001986611354469939]


def bits(values):
    return [struct.pack(">f", v).hex() for v in values]


def compare(name, values):
    block = HEADER.read_text().split(name + "[] = {", 1)[1].split("}", 1)[0]
    actual = [float.fromhex(s) for s in re.findall(r"(0x[0-9a-f.]+p[+-]\d+)f", block)]
    if bits(actual) != bits(values):
        raise ValueError(f"{name}: frozen {bits(actual)} != rebuilt {bits(values)}")
    r = np.linspace(-0.34659, 0.34659, 65537)[1::2]
    relative = np.polyval(np.asarray(actual)[::-1], r) / np.exp(r) - 1
    return dict(coefficients=values, binary32=bits(values),
                max_relative_quantized=float(max(abs(relative))), validation=len(r))


def constant(text, name):
    return float.fromhex(text.split("float " + name + " = ", 1)[1].split("f;", 1)[0])


def check_patch(coeff):
    # 只检查新增的 Q 系数和约化常数。两个固定的 1 由实际求值对照验证。
    path = HEADER.parents[1] / "patch/v1/rvv_math.hpp.patch"
    body = "\n".join(line[1:] for line in path.read_text().splitlines() if line.startswith("+"))
    block = body.split("constexpr float q[] = {", 1)[1].split("}", 1)[0]
    q = [float.fromhex(s) for s in re.findall(r"(0x[0-9a-f.]+p[+-]\d+)f", block)]
    if bits(q) != bits(coeff[2:]):
        raise ValueError(f"patch Q: {bits(q)} != rebuilt {bits(coeff[2:])}")
    for src, dst in (("inverse", "inv_ln2"), ("high", "ln2_hi"), ("low", "ln2_lo")):
        if bits([constant(HEADER.read_text(), src)]) != bits([constant(body, dst)]):
            raise ValueError(f"patch reduction mismatch: {dst}")
    return bits(q)


def fit():
    # 固定常数、斜率和二次项，放大剩余目标以避免求解器容差主导结果。
    r = np.linspace(-0.34659, 0.34659, 8193)
    basis = np.column_stack([r**i for i in range(3, 7)])
    target = 1e8 * (np.expm1(r) - r - r*r*0.5)
    scale = np.exp(r)
    problem = np.vstack((np.c_[basis, -scale], np.c_[-basis, -scale]))
    result = linprog([0., 0., 0., 0., 1.], A_ub=problem, b_ub=np.r_[target, -target],
                     bounds=[(None, None)]*4 + [(0, None)], method="highs-ds",
                     options={"primal_feasibility_tolerance": 1e-9,
                              "dual_feasibility_tolerance": 1e-9})
    if not result.success:
        raise ArithmeticError(result.message)
    coeff = [1., 1., 0.5, *(result.x[:4] * 1e-8)]
    return dict(python=platform.python_version(), numpy=np.__version__, scipy=scipy.__version__,
                grid=len(r), interval=[r[0], r[-1]], solver="highs-ds", scale=1e8,
                max_relative=result.fun/1e8, six=compare("six", coeff),
                patch_q=check_patch(coeff), seven_snapshot=compare("seven", LEGACY))


if __name__ == "__main__":
    output, run_id = sys.argv[1:]
    report = dict(run_id=run_id, **fit())
    Path(output).write_text(json.dumps(report, indent=2, allow_nan=False) + "\n")
    print(f"Verified binary32 tables: {output}")
