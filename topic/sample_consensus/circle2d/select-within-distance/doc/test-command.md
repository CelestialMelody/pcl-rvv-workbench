# selectWithinDistance 回归测试

按[运行准备](run-command.md)配置环境。默认直接读取组合源码，构建通用与显式两侧，各运行六项。[测试入口](../test/src/case/circle.cpp) 使用[本题夹具](../test/include/fixture.hpp)。以下每条命令分别在两个模式各执行一项。默认日志在 `log/topic/sample_consensus/circle2d/select-within-distance/<run_id>/pcl/verify-*-test_circle_select.log`。加 `TOPIC_VERSION=v1` 可重放保留的补丁。未知用例名返回非零。

## Boundaries

空列表、16 和 32 两侧、重复乱序、同 XY 异 z、非有限值及无效模型。另查闭界相邻值、内界归零、不可精确收窄的阈值。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance TEST_FILTER=Circle.Boundaries
```

## AliasAndGap

注册 x 指向 42，间隔填 99。结果应由真实成员 x 和 y 决定。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance TEST_FILTER=Circle.AliasAndGap
```

## Fallback

非标准布局走普通入口。测试注册宏可能提示 offsetof 条件支持。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance TEST_FILTER=Circle.Fallback
```

## ZeroThresholdRounding

单位圆、阈值 0 和 2⁻²⁸ 下，两端平方存为 float 均为 1。分别访问 (0.1056056f, 0.9944081f) 和交换坐标后的点。显式 RVV 的平方距离依次为 1 和 1−2⁻²⁴，残差为 0 和 2⁻²⁴，前者选中并计 1，后者排除并计 0。普通路径单独记录输出与计数的差异。加 `CPPFLAGS=-DNDEBUG` 可复核正式构建。测试不按断言宏切换预期。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance TEST_FILTER=Circle.ZeroThresholdRounding
```

## TranslatedCenter

验证点号 [1,0,1] 及三项 0.25 残差。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance TEST_FILTER=Circle.TranslatedCenter
```

## SelectionState

用点号 [1,0] 建立残差 [0.25,0]。使半径无效后点号清空、残差保留。恢复有效后再测仅有外点的列表，两列都清空。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance TEST_FILTER=Circle.SelectionState
```

## 超过 32 位的偏移

[大地址用例](../test/src/case/large.cpp) 需要超过 4 GiB 的虚拟地址空间。两模式各一例，末点与点零不能混淆。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance LARGE=1 BUILD_ROOT=build/circle-large
```

## 原生调用

另可加 `NATIVE=1`，从 PCL 的 `test/sample_consensus/test_sample_consensus_quadric_models.cpp` 复用 `SampleConsensusModelCircle2D.RANSAC` 和 main。两侧各运行七项，需匹配 sample_consensus、search 及其运行依赖。不得同时选 LARGE。

```bash
make verify TOPIC=sample_consensus/circle2d/select-within-distance NATIVE=1 BUILD_ROOT=build/native-circle
```

RANSAC 验证模型调用，不能替代 `Circle.TranslatedCenter` 对具体输出的断言。
