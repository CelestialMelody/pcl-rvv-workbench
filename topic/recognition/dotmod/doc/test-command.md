# DOTMOD 单项测试

- 在工作台根目录运行。下列命令可分别筛选七个 GoogleTest 用例之一，并在两种构建模式下通过 QEMU 执行。成功时两侧各显示 1 项通过。空选择和断言失败返回非零。[构建与验证](run-command.md#构建和验证)

## 精确命中和阈值

- `DetectsExactTemplate` 用 3×3 量化图匹配 2×2 窗口。四格各命中一次，预期在原点以模板 0 输出 1 条分数为 1 的检测。
- `RequiresResponseAboveThreshold` 用同一输入把阈值设为 1，预期等分检测被排除。

```bash
make verify TOPIC=recognition/dotmod TEST_FILTER=DOTMOD.DetectsExactTemplate
```

```bash
make verify TOPIC=recognition/dotmod TEST_FILTER=DOTMOD.RequiresResponseAboveThreshold
```

## 窗口地址和宽窗口

- `DetectsTemplateAtNonZeroWindowOffset` 用 5×4 图和 2×2 窗口把唯一全匹配放在 (2, 1)。预期输出该坐标与分数 1。
- `CountsEveryByteOfWideWindow` 用宽 600 格的全匹配窗口检查所有分段的字节都得到计数。默认向量位宽 256 位时，`e8,m8` 每段至多 256 格。

```bash
make verify TOPIC=recognition/dotmod TEST_FILTER=DOTMOD.DetectsTemplateAtNonZeroWindowOffset
```

```bash
make verify TOPIC=recognition/dotmod TEST_FILTER=DOTMOD.CountsEveryByteOfWideWindow
```

- 以上四项由所配置的 PCL 源码 `test/recognition/test_dotmod.cpp` 提供，随补丁生成的检测实现编入工作台驱动。

## 多模态和输出顺序

- `AppendsDetectionsInWindowAndTemplateOrder` 用两个模态、两份模板和已有检测调用公开入口。手算的四条新增检测按窗口与模板顺序排列，逐项精确比较坐标、模板编号和分数。漏掉清零会使相邻窗口的旧计数通过阈值。[测试源码](../test/src/case/test_detection_order.cpp) · [同组输入的计算](../../../../doc/topic/recognition/dotmod/tutorial.md)

```bash
make verify TOPIC=recognition/dotmod \
  TEST_FILTER=DOTMOD.AppendsDetectionsInWindowAndTemplateOrder
```

- 完整运行及具名筛选的默认分组下每侧日志都在 `log/topic/recognition/dotmod/<run_id>/<version>/verify-<mode>-detect.log`。
- 单独复跑普通基线时只运行普通模式。
- 查看 `dotmod-<mode>.symbol` 可定位测试驱动绑定的公开入口。

## 跨批末格

```bash
make verify TOPIC=recognition/dotmod DOTMOD_LMUL=m1 TEST_FILTER=DOTMOD.LastColumnAndStrictThreshold
```

该命令对两种模式各运行一项。非默认分组的日志在版本目录下还有同名子目录。`LastColumnAndStrictThreshold` 在 32、64、128、256 格各自前一格、等宽和后一格检查末列。只有第二行末格命中，分数等于阈值时没有输出。

## 非零起点与不同格宽

[AccumulatesAcrossBatchesAtOffset](../test/src/case/test_detection_order.cpp) 使用 259×4 格图与 257×2 格模板。在每格 1 像素和 2 像素两种条件下，唯一命中窗口均为 (1,1)，模板编号 0，分数为 6 乘以单精度的 1/514。查看[手算过程](../../../../doc/topic/recognition/dotmod/tutorial.md#257-格怎样累计六次命中)。

```bash
for m in m1 m2 m4 m8; do
  make verify TOPIC=recognition/dotmod DOTMOD_LMUL="$m" \
    TEST_FILTER=DOTMOD.AccumulatesAcrossBatchesAtOffset || exit 1
done
```

每次普通和显式模式各通过一项。若只有部分分组失败，先按[编译与反汇编命令](run-command.md#比较直接评分的寄存器分组)核对实际分组，再对照行跨度、各批起始列和最后一格。这里不检查哪组更快。

## 离线记录校验

```bash
make TOPIC=recognition/dotmod lmul-test
```

五项主机测试无需板卡。合成计时只用于核对同轮配对与拒收条件。另查四组的合法分批和错误的 m4 探针，并在 33×11 格非整周期窗口上用逐格参考核对检测数量与有序校验值。失败时从终端给出的测试名和断言定位。
