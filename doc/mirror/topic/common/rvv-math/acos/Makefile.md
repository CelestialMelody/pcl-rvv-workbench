# 数学主题 Make 入口

- 根 Make 以 `TOPIC=common/rvv-math/acos` 载入本文件。默认构建 `test_rvv_math`，性能短命令由子 Make 选择 `bench_acos` 或 `bench_acute`。
- `PCL_SOURCE` 提供正确性对照的普通角度入口。测量源码和常量由本主题的 `src/acos.cpp`、`include/acos_coefficients.hpp` 提供。
- 测试与性能构建同用 `-fno-fast-math` 并沿用目标编译器的默认乘加融合设置。两个模式由 `-U__RVV10__` 与 `-D__RVV10__` 区分。可以从对象的 `.command` 和 `.d` 检查实际选项及头。
- `fit` 在 NumPy/SciPy 环境中求解，把 `fit.json` 保存到本轮日志目录，再由工作台宿主 Python 打印系数表。`FIT_METHOD` 选择配方，`FIT_PYTHON` 指定求解用解释器。
- `verify` 由公共执行器保存完整 QEMU 日志，默认只显示通过数。 `TEST_DETAIL=1` 展开完整输出。
- `verify-pcl` 在 RVV 模式运行原生测试。复跑反余弦和两种锐角重载时，由[通用版本入口](../../../../mk/topic-version.mk.md)收集本主题的四份补丁，在构建副本中生成数学头和测试源。`TOPIC_VERSION=pcl` 直接编译所选源码。当前两种入口各执行三项测试。[原生测试命令](../../../../../../topic/common/rvv-math/acos/doc/run-command.md#验证-pcl-数学头)

[原文件](../../../../../../topic/common/rvv-math/acos/Makefile) · [源码教程](../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](README.md)
