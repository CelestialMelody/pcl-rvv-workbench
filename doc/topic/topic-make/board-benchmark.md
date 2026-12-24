# 从采样计划到板卡返回的一行记录

[总览](tutorial.md) · [构建与验证](build.md) · **实板采集** · [离线报告](report.md) · [离线绘图](plot.md)

法线平面计数程序只返回内点数。为什么采集记录里有 `inliers` 和 `count_sum` 两个计数字段？从主机发出的采样计划开始，就能看出它们各自在检查什么。

## 从主机预览采样计划

在工作台根目录使用[法线平面计数的构建环境](../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#准备)。`COUNT_VERSION=pcl` 直接使用选定的 PCL 源码，`count-contiguous` 让程序按顺序访问所有点。下面只检查输入并预览，不创建采集目录，也不连接板卡[^board-make]<sup>,</sup>[^shared-workflow]。

```bash
topic=sample_consensus/normal-plane/count-within-distance
make board-benchmark TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous DRY_RUN=1
```

找到 `[INFO] preview` 中的 `sizes`、`rounds` 和 `methods`。它们告诉你要测多少档规模、每档重复多少轮、每轮比较多少种方法。主题从 `perf/config/sampling.mk` 读取默认采样参数，命令行可以覆盖它们[^sampling]。

| 参数 | 改变什么 |
| --- | --- |
| `BOARD_SIZES` | 每次调用访问的索引数，列表中的每个规模单独测量 |
| `BOARD_ROUNDS` | 每档重复比较的轮数 |
| `BOARD_ITERATIONS` | 每条样本的计时区间内调用计数函数的次数 |
| `BOARD_WARMUP` | 进入计时区间前的预热调用次数 |

**一条样本记录一种方法的一段计时。** 每个规模的每一轮都分别运行普通 C++ 和显式 RVV（RISC-V 向量扩展）。因此样本条数等于规模档数乘以轮数，再乘以方法数。增加 `BOARD_ROUNDS` 会得到更多样本，增加 `BOARD_ITERATIONS` 会让每条样本覆盖更多次调用。

## 主机怎样准备这一批程序

准备实际采集时，先完成[构建与验证](build.md)，再配置 `BOARD_TARGET` 和可用核心 `BOARD_CPU`。以下命令会通过 SSH（远程登录）连接实板。第一条成功后应显示板卡型号和核心，第二条会真正部署程序并创建新批次。[板卡环境与其他访问方式](../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#新建板卡采样)

```bash
topic=sample_consensus/normal-plane/count-within-distance
make check-board TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
make board-benchmark TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
```

打开[计数主题的 board.mk](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk)，从 `board-benchmark:` 往下读。如果所选版本只构建普通程序，Make 会因缺少配对方法而停止。`pcl` 按下面的顺序执行。图中省略了路径和参数[^board-make]。

```text
make board-benchmark
  ├─ make PROGRAM_NAME=bench_count-contiguous check-config
  ├─ 检查 PCL common 共享库
  ├─ workflow.py … begin
  ├─ make perf-asm
  │    └─ make PROGRAM_NAME=bench_count-contiguous asm
  └─ workflow.py … collect
```

`begin()` 在 `log/topic/<TOPIC>/<run_id>/board/` 写入 `context.json`，记下待测任务、采样计划和状态 `building`，再把编号写入 `latest-board-count-contiguous-pcl`。已有编号不能重复使用。最近一次尝试在这里就已登记，后面即使构建失败，也能找到对应目录[^workflow]<sup>,</sup>[^shared-workflow]。

刚刚在主机上做过 `perf-check`，为什么这里又要构建？这次 `perf-asm` 收到独立的 `BUILD_ROOT`，默认为 `build/topic/board/<run_id>/`。即使另一个终端改变了日常构建参数，也不会替换本批准备部署的文件。这次编译和反汇编的日志放在 `board/build/`。子 Make 失败时会调用 `build-failed` 记录失败，后面的部署随之停止[^board-make]<sup>,</sup>[^bench-make]。

## 主机怎样把请求交给板卡

主题的 `perf/util/workflow.py` 把 `build_evidence()` 和 `check_outputs()` 交给公共的 `BoardWorkflow`。前者检查程序从哪里编译而来，后者检查计数。`collect_run()` 核对采样计划，检查两份反汇编文件、两侧的编译参数和实际读入的模型头，再将状态保存为 `collecting`[^workflow]<sup>,</sup>[^shared-workflow]。

随后 `board.py` 检查板型和核心，将两份程序及 PCL common 共享库发给板端的 `board_worker.py`。板端在临时目录中接收文件，主机核对板卡身份和文件哈希。板端先按[运行库配置](../../config/topic-build.md#板端运行库)检查每份程序的加载清单，再用 `taskset` 绑定核心。位宽探测和计时程序使用同一启动方式。采集结束后，板端释放临时目录，主机保留记录[^collector]<sup>,</sup>[^worker]。

每档测量时，普通程序和 RVV 程序交替排在轮首。板端根据请求选择可执行程序，传入下面的测量参数。尖括号表示主机按计划填入的值[^collector]<sup>,</sup>[^worker]。

```text
--measure <method> <points> <iterations> <round> <warmup>
```

`method` 选择方法，`points` 是每次调用访问的索引数。`iterations` 和 `warmup` 分别控制计时和预热，`round` 让主机能找回同一轮的另一种方法。

## 从输入得到预期内点数

`CountInput` 构造点云和法线云。连续访问任务用同一个索引读取点和法线，把点到平面的距离与法线夹角加权，结果小于阈值就计入。构造输入时，偶数索引对应的点足够靠近平面，即使考虑角度项也会计入。奇数索引对应的点仅距离项就超过阈值[^fixture]<sup>,</sup>[^method]。

这样，程序在调用待测函数之前就知道应有多少个内点。`perf-check` 和实板计时都用这个预期值核对普通参考函数和被测入口。如果两边恰好犯了相同的错误，这项检查仍能发现计数偏差。

## 计时包住了什么

`measure()` 在计时前构造输入、核对普通参考函数和被测入口，再预热。接下来这几行决定样本记下的时间和累加值[^fixture]。

```cpp
  std::size_t counted = 0;
  const auto elapsed = timer.elapsed_ns(iterations, [&] { counted += input.invoke(); });
  if (elapsed <= 0 || counted != input.expected * iterations || input.invoke() != input.expected)
    throw std::runtime_error("invalid elapsed time or timed inlier count");
```

计时器围住 `iterations` 次 `input.invoke()` 和返回值累加。每次都调用 `countWithinDistance()`，包含入口分流、按索引取数、加权判定和计数。输入准备、预热、计时前后的检查和 SSH 传输都在区间外[^timer]<sup>,</sup>[^driver]。

这时可以区分样本里的几个字段了。

| 字段 | 记录的内容 |
| --- | --- |
| `inliers` | 根据输入得到的单次预期内点数 |
| `count_sum` | 计时区间内各次调用实际返回的内点数之和 |
| `total_ns` | 整个计时区间的总纳秒数 |

所有计时调用复用同一份输入，因此 `count_sum` 应等于 `inliers × iterations`。计时结束后，程序还会再调用一次，检查单次结果。检查通过后才输出一行 JSON[^fixture]。

主机收到这行后先核对方法、轮次、规模、遍数和总耗时，再追加到 `sample.jsonl`。采完后，公共工作流复查计划顺序，调用主题的 `check_outputs()` 检查每条的 `inliers` 和 `count_sum`，然后配对汇总、保存详细报告，最后写入 `complete`，在终端打印简报[^collector]<sup>,</sup>[^shared-workflow]<sup>,</sup>[^workflow]。

## 这一批留下哪些文件

在终端显示的 `report.txt` 所在目录中，可以找到以下记录。

```text
log/topic/<TOPIC>/<run_id>/board/
├── context.json    采样计划、构建来源、设备、计数和状态
├── sample.jsonl    逐条记录的原始样本
├── summary.json    每轮指标和各档中位数
├── report.txt      采集时的详细报告
├── board.log       板卡检查、部署和逐次请求
└── build/          编译、链接、依赖和反汇编记录
```

如果中途失败，先看 `context.json` 的状态和错误信息，再按阶段检查 `build/` 或 `board.log`。已经写下的部分样本可用于排查，完整报告只接受完成的批次[^shared-workflow]。

下一篇[离线报告](report.md)从 `sample.jsonl` 找回同一轮的两种方法，说明怎样从 `total_ns` 得到每次调用耗时和配对加速比。

## 参考资料

[^board-make]: [实板目标、运行目录与参数传递](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk)
[^shared-workflow]: [共用的 BoardWorkflow 及其离线校验](../../../util/lib/python/perf/workflow.py)
[^sampling]: [计数主题的采样默认值](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/config/sampling.mk)
[^workflow]: [计数主题的版本记录、计数检查与批次选择](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/workflow.py)
[^bench-make]: [性能程序的源码选择、检查与反汇编](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/bench.mk)
[^collector]: [主机的板卡检查、轮换、部署与样本校验](../../../util/lib/python/perf/board.py)
[^worker]: [板端的临时目录、绑核与测量请求](../../../util/lib/python/perf/board_worker.py)
[^fixture]: [计时输入、输出检查与计时区间](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp)
[^method]: [内点判定与混合残差](../sample_consensus/normal-plane/count-within-distance/tutorial.md#问题与手算)
[^timer]: [硬件检查和遍历计时循环](../../../util/lib/cpp/perf/timer.hpp)
[^driver]: [公开计数调用和任务选择](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_normal_plane.cpp)
