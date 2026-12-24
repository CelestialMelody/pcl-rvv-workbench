# 从根目标选择测试或计时程序


[查看原文件](../../../../../../topic/common/rvv-math/log/Makefile) · [运行与核对](../../../../../../topic/common/rvv-math/log/doc/run-command.md)

根 Make 按 TOPIC 加载这里的构建选择。两个模式都关闭隐式收缩与快速数学，显式 fma 仍然只舍入一次。verify 编译测试和算法，perf-check 以 bench_log 重入同一文件，复用算法源。

```
MATH_FLAGS := -fno-fast-math -ffp-contract=off
```

`make verify` 使用 `test/src/case/*.cpp` 与 `experiment/log.cpp`。宏关闭时检查通用入口，宏开启时同一套测试还会检查向量结果。筛选到单项时，默认只跑 rvv。若日志里少了一个用例，先用 `make list-tests` 确认源码进入集合，再看 GoogleTest 实际通过数。

`make fit` 独立运行 Python 脚本。它只核对已冻结的系数，测试与计时从不依赖此前是否执行过 fit。

[继续阅读 perf/mk/bench.mk](perf/mk/bench.mk.md)

## 单独构建寄存器实现

`make verify-patch` 将测试源切换为构建副本中的 `test/common/test_rvv_math.cpp`，并把同一副本的 common 头目录放到搜索路径首位。只运行 rvv 模式，默认先检查 Log，再检查其余数学入口。指定 TEST_FILTER 时仅运行对应筛选。`make verify-pcl` 跳过补丁过程，直接编译所选源码。两个命令单独执行，避免与独立数组共用源列表。详见[接入命令](../../../../../../topic/common/rvv-math/log/doc/run-command.md#验证寄存器接入)。

`fit-register` 独立运行九次配方，不改变原 `fit` 的工具依赖和十次结果文件。

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/log`，标准库单精度符号仍为 `logf`。只有[读取更名前的批次](../../../../../../topic/common/rvv-math/log/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。
