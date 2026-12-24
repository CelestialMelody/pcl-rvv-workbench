# 从原始计时算出法线平面计数的加速比

[总览](tutorial.md) · [构建与验证](build.md) · [实板采集](board-benchmark.md) · **离线报告** · [离线绘图](plot.md)

`make report` 表格里有普通 C++ 耗时、显式 RVV 耗时和加速比。如果把同一行的两个耗时相除，为什么结果有时和加速比列不同？下面以法线平面内点计数的连续访问任务为例，跟着一批样本看主机怎样配对。

## 定位一次采集

主机有完整记录时，在工作台根目录运行下列命令。同一终端里保留 `topic`、`run_id` 和 `run_dir`，供后面使用。尚未采集时，可以先打开[连续访问简报](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/report/count-contiguous/summary.txt)对照下文的列名。

```bash
topic=sample_consensus/normal-plane/count-within-distance
run_id=$(make -s print-run-id TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous)
run_dir=$(make -s print-run-dir TOPIC="$topic" COUNT_VERSION=pcl \
  BENCH=count-contiguous RUN_ID="$run_id")
printf '%s\n' "$run_dir"
```

采集时省略编号会自动生成一个新编号。回看时同样省略编号，怎么会找到刚才那批？在 `mk/env.mk` 里，第一行用 `:=` 立即记下调用方传入的编号，接下来才为本次 Make 准备默认编号[^env-make]。

```make
REQUESTED_RUN_ID := $(RUN_ID)
RUN_ID ?= $(shell date -u +%Y%m%dT%H%M%S%N)
RUN_ID := $(RUN_ID)
```

`board.mk` 用 `REQUESTED_RUN_ID` 决定是否向 Python 传入 `--run-id`。留空时，计数主题按照任务和版本选择最近一次尝试。本例读取 `log/topic/<TOPIC>/latest-board-count-contiguous-pcl`，里面只有一个编号。指定编号时，直接在该主题的记录根目录下查找 `<run_id>/board/`[^board-make]<sup>,</sup>[^workflow]。

记住这个区别就能解释两个常见现象。

- 报 `no previous board attempt` 时，先核对 `LOG_ROOT`、`BENCH` 和 `COUNT_VERSION`。有旧批次时，可以把 `run_id` 设为已有目录的编号，从第二条定位命令继续。
- 最近一次尝试可能在构建或采集中失败。定位命令仍能找到它，`report` 却会拒绝未完成批次。查看 `context.json` 的状态、任务和 `build.count_version`，再决定要回看哪一批。请求版本和记录版本冲突时，命令会给出运行号、请求版本和记录版本[^shared-workflow]。

### 按编号核对版本

同一主题和任务下，省略 `COUNT_VERSION`、只传 `RUN_ID` 时，报告使用记录中的版本，并在状态行显示。例如下面的编号来自前面的 `pcl` 批次，即使当前默认补丁版本不同，也应看到 `COUNT_VERSION=pcl`。

```bash
make report TOPIC="$topic" BENCH=count-contiguous RUN_ID="$run_id"
```

同时给出版本与编号时，两者必须匹配。把上例改为 `COUNT_VERSION=v2` 会在读取计时样本前报错。查阅其他版本时，应换用对应的编号。

同一个编号若出现在该任务的多个版本目录中，显式指定版本再查询。旧记录缺少版本字段时，可以用 `print-run-dir` 定位，或仅按编号重印报告与明细。重印会提示版本未知，不能据此绘图或发布。具体适用入口见[批次版本检查](../../mirror/util/lib/python/perf/workflow.py.md#核对批次版本)。

## 已经有 report.txt，为什么还要读样本

沿用上面的变量。第一条打印各档汇总，第二条还列出每一轮的配对结果。两条命令都在主机执行，不会连接板卡。

```bash
make report TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous RUN_ID="$run_id"
make report-detail TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous RUN_ID="$run_id"
```

`report.txt` 是采集时留下的详细文本。`BoardWorkflow.offline()` 会检查这份文件是否存在，并从同批记录重新生成终端表格。下面几行决定能不能继续显示[^shared-workflow]。

```python
        summary, checks = self.checked_summary(run, context)
        if summary != read(run / 'summary.json') or any(context[key] != value for key, value in checks.items()):
            raise ValueError('recorded summary or output checks differ from sample.jsonl')
```

`checked_summary()` 先按照 `context.json` 重建采样顺序，逐条核对 `sample.jsonl`。即使同一轮的样本齐全，调换方法的执行顺序也会触发检查。然后主题的 `check_outputs()` 核对每轮的内点数和累加值。最后公共汇总器按规模、计时次数、预热次数分组，在组内按轮号配对[^workflow]<sup>,</sup>[^summary]。

上面代码中的 `summary` 是复算结果，`checks` 包含每档应有的内点数。两者必须分别与保存的汇总和上下文一致。计数主题在 `report`、`report-detail` 和 `plot` 内完成复算，未定义单独的 `perf-summary` 目标[^topic-make]<sup>,</sup>[^board-make]。

## 从样本到每次调用耗时

在 `run_dir` 下打开 `sample.jsonl`，选一条样本。先看 `method`，确认它来自普通 C++ 还是显式 RVV。接着看 `points`、`iterations` 和 `total_ns`。这几个字段记录的范围不同[^samples]。

| 想知道什么 | 从样本怎样取得 |
| --- | --- |
| 一次计数访问多少个索引 | `points` |
| 整段计时包含多少次调用 | `iterations` |
| 整段计时用了多少纳秒 | `total_ns` |
| 平均每次调用用了多少纳秒 | `total_ns / iterations` |
| 平均每个索引用了多少纳秒 | `total_ns / (iterations × points)` |

公共汇总器把每个索引的平均耗时写入 `ns_per_point`。计数主题要展示的是一次完整调用的耗时，于是 `presentation.py` 把这个值乘回 `points`，再从纳秒换成微秒，填入 `auto µs/call` 或 `RVV µs/call` 列[^summary]<sup>,</sup>[^presentation]。

为什么不用 `inliers` 做分母？程序需要访问所有给定索引，才能知道哪些是内点。`points` 表示访问量，`inliers` 用来检查返回值。

## 配对加速比怎样计算

回到刚才选中的样本。在同一批次里找到规模、计时次数、预热次数和轮号都相同的另一种方法。方法的执行次序会轮换，所以要看 `method` 和 `round`，不能固定把先出现的记录当作基线[^summary]。

同一轮的两种方法执行相同次数的计数调用，计算加速比时，调用次数会约掉。直接用普通 C++ 的 `total_ns` 除以同轮 RVV 的 `total_ns`，就是这一轮的配对加速比。`make report-detail` 的 `Paired rounds` 表保留了各轮结果[^presentation]。

接下来，主机按列分别取中位数。

| `make report` 的列 | 同一规模内取中位数的对象 |
| --- | --- |
| `auto µs/call` | 普通 C++ 各轮的每次调用耗时 |
| `RVV µs/call` | 显式 RVV 各轮的每次调用耗时 |
| `auto/RVV` | 每轮配对算出的加速比 |

这就回答了开头的问题。两列耗时各自排序后，居中的测量可能来自不同轮次。先在每轮相除，再取比值的中位数，才能保留同一轮的比较关系。`summary.json` 中的 `median_speedup.rvv` 保存这个值，`min..max` 则来自逐轮比值的最小值和最大值[^summary]<sup>,</sup>[^presentation]。

下一篇[离线绘图](plot.md)从这一行出发，把中位数和观测范围对应到图上的点和误差棒。

## 参考资料

[^env-make]: [路径、工具和运行编号的解析](../../../mk/env.mk)
[^board-make]: [实板目标、运行目录与参数传递](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk)
[^workflow]: [计数主题的版本记录、计数检查与批次选择](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/workflow.py)
[^shared-workflow]: [共用的 BoardWorkflow 及其离线校验](../../../util/lib/python/perf/workflow.py)
[^summary]: [按同一轮的总耗时计算加速比和中位数](../../../util/lib/python/perf/summary.py)
[^topic-make]: [法线平面计数的版本、源文件与目标](../../../topic/sample_consensus/normal-plane/count-within-distance/Makefile)
[^samples]: [原始样本、配对分组和汇总字段](../../output/perf.md#配对与汇总)
[^presentation]: [每次调用耗时、表格和双子图](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/presentation.py)
