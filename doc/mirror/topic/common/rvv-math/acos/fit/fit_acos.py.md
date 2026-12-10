# acos 系数求解脚本

- 入口是 `python -B topic/common/rvv-math/acos/fit/fit_acos.py METHOD`。METHOD 使用成果表的完整方法名，例如 `rvv-powell-6`。脚本用 NumPy/SciPy 计算，标准输出为 JSON，可重定向到文件。传入 `all` 时，输出按配方顺序排列的五个结果组成的 JSON 数组。指定 `--output` 时将结果保存到文件，根 Make 的 `fit` 入口再将该文件排成终端表格。
- `solve_minimax` 以 `basis` 构造正负两组约束，用最后一列共享的 `-E` 限制两侧误差。 `fit_powell` 先用单项式基拟合约化函数，再从该解出发对完整角度做方向搜索。 `fit_angle_lp` 直接用乘了平方根的基函数拟合角度。
- `fit_nelder_mead` 复算旧 PCL SIMD 的八常数。 `source_decimal_format` 给出按源码八位小数格式再量化的值。`rvv-angle-lp-6` 输出六个角度误差最小化的系数。
- `objective_value` 是各求解器的目标值，单位由 `objective` 给出。 `model_float64` 和 `model_with_float32_coefficients` 用 200,001 个点检查模型误差，第二个对象先量化系数。实际 RVV 运算误差从 C++ 正确性入口取得。
- 执行 `rvv-powell-6` 会复算写入工作台系数头的六个 float32 位型。`make fit` 打印表格并记录 JSON，供核对编译常量。

[原文件](../../../../../../../topic/common/rvv-math/acos/fit/fit_acos.py) · [源码教程](../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../README.md)
