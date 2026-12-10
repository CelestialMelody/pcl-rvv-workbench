#!/usr/bin/env python3
"""在工作台根执行 python -B topic/common/rvv-math/acos/fit/fit_acos.py METHOD。
输入为方法名或 all。输出为求解设置、系数、float32 位型和模型误差的 JSON，可用 --output 保存。
文件说明见 doc/mirror/topic/common/rvv-math/acos/fit/fit_acos.py.md。
"""
import argparse
import json
import math
from pathlib import Path
import struct
from tempfile import TemporaryDirectory

import numpy as np
import scipy
from scipy.optimize import linprog, minimize

RECIPES = ('rvv-powell-5', 'rvv-powell-6', 'rvv-powell-8', 'rvv-angle-lp-6', 'rvv-nelder-mead-8')


def solve_minimax(basis, target, solver, options):
    # 每个样本约束两侧偏差。最后一列是两行共享的 -E。
    error_column = -np.ones(target.size)
    upper = np.vstack([np.c_[basis, error_column], np.c_[-basis, error_column]])
    count = basis.shape[1]
    result = linprog([0] * count + [1], A_ub=upper, b_ub=np.r_[target, -target],
                     bounds=[(None, None)] * count + [(0, None)], method=solver, options=options)
    return ensure_success(result)


def ensure_success(result):
    if not result.success:
        raise RuntimeError(result.message)
    return result


def fit_powell(count):
    hi, seed_points, angle_points = 0.999, 10_000, 200_001
    u = np.linspace(1 - hi, 1, seed_points)
    reduced_target = np.arccos(1 - u) / np.sqrt(u)
    seed_options = {'presolve': True}
    seed = solve_minimax(np.column_stack([u**i for i in range(count)]), reduced_target,
                         'highs', seed_options)
    initial = seed.x[:-1]

    x = np.linspace(0, hi, angle_points)
    u = 1 - x
    weight = np.sqrt(u)
    angles = np.arccos(x)

    def max_angle_error(coefs):
        return np.max(np.abs(weight * np.polyval(coefs[::-1], u) - angles))

    options = {'maxiter': 800, 'ftol': 1e-15}
    result = ensure_success(minimize(max_angle_error, initial, method='Powell', options=options))
    settings = dict(solver='Powell', objective='max absolute angle error (rad)', x_range=[0, hi],
                    grid=angle_points, options=options,
                    initial_lp=dict(solver='highs', grid=seed_points, u_range=[1-hi, 1],
                                    objective='max absolute error of acos(1-u)/sqrt(u)',
                                    options=seed_options, grid_error=float(seed.fun),
                                    float64=initial.tolist()))
    return result.x, result, settings


def fit_angle_lp(count):
    points = 50_001
    u = np.linspace(0, 1, points)
    angles = np.arccos(1 - u)
    basis = np.sqrt(u[:, None]) * u[:, None] ** np.arange(count)
    options = {'presolve': True, 'primal_feasibility_tolerance': 1e-9,
               'dual_feasibility_tolerance': 1e-9}
    result = solve_minimax(basis, angles, 'highs-ds', options)
    settings = dict(solver='highs-ds', objective='max absolute angle error (rad)',
                    x_range=[0, 1], grid=points, options=options)
    return result.x[:-1], result, settings


def legacy_terms(x, coefs):
    a0, a1, a2, b0, b1, c0, c1, c2 = coefs
    return a0 + x * (a1 + x*a2), b0 + b1*x, c0 + x * (c1 + x*c2)


def fit_nelder_mead():
    step = 0.0025
    x = np.arange(0, 1, step)
    angles = np.fromiter((math.acos(value) for value in x), dtype=np.float64, count=len(x))
    initial = [1.57, 0, 0, 1, -1, 0, 0, 0]
    options = {'maxiter': 42_000, 'maxfev': 42_000, 'xatol': 1e-6, 'fatol': 1e-6}

    def mean_squared_error(coefs):
        scale, radicand, shift = legacy_terms(x, coefs)
        error = scale * np.sqrt(np.maximum(0, radicand)) + shift - angles
        terms = np.where(radicand < 0, 10, error**2)
        # 按 x 递增累加，对齐旧 PCL 注释的累加方向。
        return np.cumsum(terms)[-1] / len(x)

    result = ensure_success(minimize(mean_squared_error, initial, method='Nelder-Mead', options=options))
    settings = dict(solver='Nelder-Mead', objective='mean squared angle error (rad^2) with penalty',
                    x_range=[0, float(x[-1])], grid=len(x), grid_step=step, initial=initial,
                    negative_radicand_penalty=10, options=options)
    return result.x, result, settings


def measure_model(coefs, legacy):
    x = np.linspace(0, 1, 200_001)
    if legacy:
        scale, radicand, shift = legacy_terms(x, coefs)
        valid = radicand >= 0
        actual = scale[valid] * np.sqrt(radicand[valid]) + shift[valid]
    else:
        valid = np.ones(x.size, dtype=bool)
        u = 1 - x
        actual = np.sqrt(u) * np.polyval(coefs[::-1], u)
    errors = np.abs(np.arccos(x[valid]) - actual)
    index = int(np.argmax(errors))
    return dict(grid=len(x), max_abs_rad=float(errors[index]), worst_x=float(x[valid][index]),
                invalid=int(x.size - len(actual)))


def fit(method):
    solver, _, size = method.removeprefix('rvv-').rpartition('-')
    count = int(size)
    if solver == 'powell':
        coefs, result, settings = fit_powell(count)
    elif solver == 'angle-lp':
        coefs, result, settings = fit_angle_lp(count)
    else:
        coefs, result, settings = fit_nelder_mead()

    legacy = solver == 'nelder-mead'
    rounded = coefs.astype(np.float32).astype(np.float64)
    output = dict(method=method, coefficient_names=(
                    ['a0', 'a1', 'a2', 'b0', 'b1', 'c0', 'c1', 'c2'] if legacy
                    else [f'q{i}' for i in range(count)]),
                versions=dict(numpy=np.__version__, scipy=scipy.__version__), **settings,
                iterations=int(result.nit), objective_value=float(result.fun),
                float64=coefs.tolist(), float32_bits=[struct.pack('>f', value).hex() for value in rounded],
                model_float64=measure_model(coefs, legacy),
                model_with_float32_coefficients=measure_model(rounded, legacy))
    if legacy:
        decimal = [f'{value:.8f}' for value in coefs]
        output['source_decimal_format'] = dict(
            literals=decimal, float32_bits=[struct.pack('>f', float(value)).hex() for value in decimal])
    return output


def main():
    parser = argparse.ArgumentParser(description='Fit one or all acos recipes and print the coefficients as JSON.')
    parser.add_argument('method', choices=(*RECIPES, 'all'))
    parser.add_argument('--output', type=Path, help='save JSON to a file')
    args = parser.parse_args()
    try:
        output = [fit(recipe) for recipe in RECIPES] if args.method == 'all' else fit(args.method)
        data = json.dumps(output, ensure_ascii=False, indent=2, allow_nan=False)
        if args.output is None:
            print(data)
        else:
            with TemporaryDirectory(dir=args.output.parent) as directory:
                pending = Path(directory) / args.output.name
                pending.write_text(data + '\n', encoding='utf-8')
                pending.replace(args.output)
    except (OSError, RuntimeError, ValueError) as error:
        parser.exit(1, f'acos fit: {error}\n')


if __name__ == '__main__':
    main()
