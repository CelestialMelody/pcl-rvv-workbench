# RVV 数学主题镜像说明文件

- 文件分工按本地拟合、实际数值核、用例及采样查阅。从数据流顺序阅读可打开[源码教程](../../../../../topic/common/rvv-math/acos/tutorial.md)。

## 构建与模型

- [`Makefile`](Makefile.md) · 数学主题 Make 入口
- [`experiment/acos.hpp`](experiment/acos.hpp.md) · 角度核的数组接口与方法名
- [`experiment/acos_coefficients.hpp`](experiment/acos_coefficients.hpp.md) · 编译使用的 float32 系数
- [`experiment/acos.cpp`](experiment/acos.cpp.md) · 标量与 RVV 角度数组核

## 本地拟合

- [`fit/fit_acos.py`](fit/fit_acos.py.md) · acos 系数求解脚本
- [`fit/print_fit.py`](fit/print_fit.py.md) · 终端拟合系数表
- [`fit/requirements.txt`](fit/requirements.txt.md) · acos 拟合环境

## 数值用例

- [PCL 原生测试](patch/v1/test_rvv_math.cpp.patch.md) · 反余弦、单位方向锐角和两种重载的非有限点积

- [`test/include/precision.hpp`](test/include/precision.hpp.md) · 精度夹具与统计
- [`test/src/case/test_acos_accuracy.cpp`](test/src/case/test_acos_accuracy.cpp.md) · acos 的网格、端点和域外测试
- [`test/src/case/test_acute_angle.cpp`](test/src/case/test_acute_angle.cpp.md) · 锐角输入合同测试
- [`test/src/case/test_tail.cpp`](test/src/case/test_tail.cpp.md) · 向量段边界与写入范围测试
- [`test/src/case/test_plane_distance.cpp`](test/src/case/test_plane_distance.cpp.md) · 锐角误差到平面距离的传播

## 板卡与绘图

- [`perf/src/bench_math.cpp`](perf/src/bench_math.cpp.md) · 角度数组的性能程序
- [`perf/mk/bench.mk`](perf/mk/bench.mk.md) · 两个性能范围的构建规则
- [`perf/mk/board.mk`](perf/mk/board.mk.md) · 实板任务与回看入口
- [`perf/config/sampling.mk`](perf/config/sampling.mk.md) · 采集的规模、轮次和遍数
- [`perf/config/plot.toml`](perf/config/plot.toml.md) · 角度实测的折线配置
- [`perf/util/methods.py`](perf/util/methods.py.md) · 实板方法顺序和符号信息
- [`perf/util/inspect_binary.py`](perf/util/inspect_binary.py.md) · 最终角度循环的指令验收
- [`perf/util/workflow.py`](perf/util/workflow.py.md) · 实板归属、校验与同轮汇总
- [`perf/util/presentation.py`](perf/util/presentation.py.md) · 生成角度报告和分组折线
