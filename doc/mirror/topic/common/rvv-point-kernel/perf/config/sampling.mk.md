# 板卡采样的规模与遍数

**默认计划**

- `perf/mk/board.mk` 包含本文件并生成计划参数。主机校验后将指数闭区间展开成点数。默认指数从 10 到 20，对应 1,024 到 1,048,576 点，共 11 档[^source]<sup>,</sup>[^build]。

```makefile
BOARD_SIZE_LOG2_MIN ?= 10
BOARD_SIZE_LOG2_MAX ?= 20
# 显式点数列表优先，用于指定不规则规模。
BOARD_SIZES ?=
```

- 填写 `BOARD_SIZES` 时优先使用显式点数列表。各档点数须互不相同，范围为 1 至 4,194,304。留空时读取二次幂指数的上下界，指数允许取 0 至 22[^plan]。
- 文件还设置每档六轮、每个样本计时 128 次遍历、计时前预热一次[^source]<sup>,</sup>[^fields]。[预览命令](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#检查与调整采样计划)

## 参考资料

[^source]: [规模、轮数、计时和预热默认值](../../../../../../../topic/common/rvv-point-kernel/perf/config/sampling.mk)
[^build]: [Make 怎样传递采样参数](../mk/board.mk.md)
[^fields]: [通用板卡采样字段](../../../../../../config/topic-build.md#板卡采样参数)
[^plan]: [点数和指数范围校验](../../../../../../../topic/common/rvv-point-kernel/perf/util/workflow.py)
