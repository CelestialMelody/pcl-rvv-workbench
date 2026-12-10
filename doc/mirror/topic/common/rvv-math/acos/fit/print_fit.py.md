# 终端拟合系数表

- 根目录的 make fit TOPIC=common/rvv-math/acos 先调用拟合脚本生成 fit.json，再由工作台的 Python 运行本文件。
- 本文件从结果里的系数名、float64 值和 float32 位型构造每法一张表。旧八常数附带按源码小数格式舍入得到的字面量和位型。
- 通过 vecorge-console 读取工作台输出配置，显示表格和 fit.json 的位置。用 float32 位型可将表中的拟合输出与编译常量逐位核对。原始求解设置和误差信息由 JSON 保留。

[原文件](../../../../../../../topic/common/rvv-math/acos/fit/print_fit.py) · [拟合脚本](fit_acos.py.md) · [运行命令](../../../../../../../topic/common/rvv-math/acos/doc/run-command.md#在终端查看系数)
