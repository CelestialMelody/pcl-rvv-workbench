# 数学主题 Make 入口

- 根 Make 以 `TOPIC=common/rvv-math/acos` 载入本文件。默认构建 `test_rvv_math`，性能短命令由子 Make 选择 `bench_acos` 或 `bench_acute`。
- `PCL_SOURCE` 提供正确性对照的普通角度入口。精度测试和性能程序共用 `experiment/acos.cpp`。两侧都从 `experiment/` 读取 `acos.hpp` 和 `acos_coefficients.hpp`。
- 测试与性能构建同用 `-fno-fast-math` 并沿用目标编译器的默认乘加融合设置。两个模式由 `-U__RVV10__` 与 `-D__RVV10__` 区分。可以从对象的 `.command` 和 `.d` 检查实际选项及头。
- `fit` 在 NumPy/SciPy 环境中求解，把 `fit.json` 保存到本轮日志目录，再由工作台宿主 Python 打印系数表。`FIT_METHOD` 选择配方，`FIT_PYTHON` 指定求解用解释器。
- `verify` 由公共执行器保存完整 QEMU 日志，默认只显示通过数。 `TEST_DETAIL=1` 展开完整输出。
- `verify-pcl` 默认直接编译所选 PCL，按 `RVVMath.Acos*:RVVMath.AcuteAngle*` 筛选本题三项。`TOPIC_VERSION=v1` 通过[通用版本入口](../../../../mk/topic-version.mk.md)只重放[数学头](patch/v1/rvv_math.hpp.patch.md)和[用例](patch/v1/test_rvv_math.cpp.patch.md)的局部增量。两种模式对应不同的版本目录。[原生测试命令](../../../../../../topic/common/rvv-math/acos/doc/run-command.md#验证-pcl-数学头)

[原文件](../../../../../../topic/common/rvv-math/acos/Makefile) · [源码教程](../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](README.md)

从[上游起点](baseline/upstream.patch.md)运行 `verify-pcl TOPIC_VERSION=v1` 时，两个共享文件都缺失，Make 先加入前置补丁并把两份 CMake 清单列入构建副本。已有两个文件时只处理本题增量。`TOPIC_VERSION=pcl` 始终直接读取所选源码。
