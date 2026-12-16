# FPFH 加权合成命令

- 在工作台根目录运行。配置需指向带普通加权分支和配套回归用例的 PCL 源码、RISC-V 支撑安装、交叉编译器和 QEMU。GNU `patch` 默认从 `PATH` 查询。[工作副本设置](../../../../AGENTS.md#工作副本设置) · [构建配置](../../../../doc/config/topic-build.md)

## 选择构建版本

- `TOPIC_VERSION=v0` 编译普通加权。
- 默认验证33 箱 RVV 加权（`TOPIC_VERSION=v1`），普通模式从 `PCL_SOURCE` 实例化，RVV 模式从版本补丁生成的头实例化。
- `TOPIC_VERSION=pcl` 的两种模式都读已接入的 PCL 源码，用于直接复验。[补丁清单](../patch/README.md) · [补丁工作流程](../../../../doc/workflow/pcl-patch.md)

**日常复验。** 使用工作台配置的 PCL 源码。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v1
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl
```

**从同一基线复验**

- 可以把 PCL 提交 `9b98b6ec1` 检出到独立目录，再把下方的 `"$pcl_base"` 换成该目录的路径。
- 该基线已包含原生加权用例，使用普通 FPFH 加权。
- 两条命令分别检查普通实现和采用[向量加权补丁](../patch/README.md)的构建。
- 板卡采样也可用 `PCL_SOURCE` 指定同一目录。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v0 PCL_SOURCE="$pcl_base"
make verify TOPIC=features/fpfh TOPIC_VERSION=v1 PCL_SOURCE="$pcl_base"
```

## 配置与完整验证

1. 查入口、输入和测试源。配置通过时显示 `[OK] config features/fpfh`。

```bash
make help TOPIC=features/fpfh
make check-config TOPIC=features/fpfh
make list-tests TOPIC=features/fpfh
```

2. 构建两份 `test_fpfh`，核对最终程序中定义的加权入口，再用 QEMU 运行。默认普通 C++ 模式通过 4 项，显式 RVV 模式通过 5 项。具名用例和筛选方法见[单项测试](test-command.md)。

```bash
make build TOPIC=features/fpfh
make verify TOPIC=features/fpfh
```

- 预览可添加 `DRY_RUN=1`。实际构建把对象、`.command` 和测试程序写入 `build/topic/features/fpfh/<version>/<mode>/`，QEMU 与符号检查日志位于 `log/topic/features/fpfh/<run_id>/<version>/`。
- 应用补丁后，加权声明和实现头生成到 `pcl-overlay/features/include/`。
- 用 `<mode>/obj/weighting.o.d` 查对应模式实际读取的 `fpfh.hpp`，用 `prepare-pcl-overlay.log` 查补丁处理。[构建入口说明](../../../../doc/mirror/topic/features/fpfh/Makefile.md)

## 性能程序与指令

1. `list-benches` 显示 `weighted_spfh`。主题只有一项测量任务。预览可核对两种模式的共同 `-O3`、ISA（指令集架构）选项及 `-U__RVV10__`、`-D__RVV10__`。

```bash
make list-benches TOPIC=features/fpfh
make perf-build TOPIC=features/fpfh DRY_RUN=1
```

2. 构建两份 `bench_weighted_spfh`，用 QEMU 对 1、8、16、32、64 个邻居条目核对 33 个箱。每侧输出五行最大绝对误差，成功时显示 `[PASS] verify bench_weighted_spfh`。

```bash
make perf-build TOPIC=features/fpfh
make perf-check TOPIC=features/fpfh
```

3. 导出公开入口和该模式的加权实现。读取 `log/topic/features/fpfh/<run_id>/<version>/perf/weighting-<mode>.asm`，耗时由下一节的板卡入口采集。性能程序位于 `build/topic/features/fpfh/<version>/perf/<mode>/`。

```bash
make perf-asm TOPIC=features/fpfh
```

## 板卡测量与报告

1. 用 `BOARD_TARGET` 指定已配置的板卡 SSH 目标。通过 `BOARD_CPU` 指定核心，省略时选可用的首个 RVV 核。板卡需有 Python 3、`taskset` 和与二进制兼容的系统运行库。采样在私有目录部署两份程序与同一批 PCL 支撑库，开始前校验传输内容、CPU 与实际向量位宽[^board]<sup>,</sup>[^worker]。

```bash
make check-board TOPIC=features/fpfh
make board-benchmark TOPIC=features/fpfh DRY_RUN=1
```

2. 默认用 4、6、8、12、16、24、32、48、64、96、128 个邻居条目，共 11 个规模档位。每档六轮，每轮两种方法各产生一条样本，共 132 条。奇数轮普通 C++ 先运行，偶数轮显式 RVV 先运行。一个条目为零距离。每条样本预热 2,048 次调用，计时 32,768 次。采样完成后显示 `[PASS] board weighted_spfh` 和汇总表。

```bash
make board-benchmark TOPIC=features/fpfh
```

| 配置 | 用法 |
| --- | --- |
| `BOARD_SIZES` | 空格分隔的互异邻居条目数，每项 1 至 4,096 |
| `BOARD_ROUNDS` | 每档配对轮数，正整数 |
| `BOARD_ITERATIONS` | 各样本的计时调用次数，正整数 |
| `BOARD_WARMUP` | 各样本的预热调用次数，可取 0 |

- 例如预览 16 和 64 个邻居各两轮的冒烟计划时，横轴有两档，计划采集 8 条原始样本。

```bash
make board-benchmark TOPIC=features/fpfh DRY_RUN=1 BOARD_SIZES='16 64' BOARD_ROUNDS=2
```

3. 从最近一次板卡尝试取运行编号。也可直接给 `RUN_ID` 选择其他成功批次。报告和图会重新读取原始样本并核对汇总及逐箱误差。

```bash
run_id=$(make -s print-run-id TOPIC=features/fpfh)
make report TOPIC=features/fpfh RUN_ID="$run_id"
make report-detail TOPIC=features/fpfh RUN_ID="$run_id"
```

### 回落区间扩档复测

- 首次扫描到 128 个邻居条目时观察到加速比回落。下列命令重测原 11 档，在 96–144 附近加密并扩展到 512，共 21 档、252 条原始样本。每条计时 8,192 次调用，每档六轮，预热 2,048 次。

```bash
make board-benchmark TOPIC=features/fpfh \
  BOARD_SIZES='4 6 8 12 16 24 32 48 64 96 104 112 120 128 136 144 160 192 256 384 512' \
  BOARD_ROUNDS=6 BOARD_ITERATIONS=8192 BOARD_WARMUP=2048
```

## 离线重绘与复算

- 在 Make 使用的 Python 环境[安装 vecorge-plot](../../../../doc/config/benchmark-plot.md#安装绘图库)。每次从已完成的运行绘制每调用耗时和配对加速比。论文版与详版分别保存在 `plot/paper/` 和 `plot/detail/`，各有 PNG、SVG 和 PDF。

```bash
run_id=$(make -s print-run-id TOPIC=features/fpfh)
make plot TOPIC=features/fpfh RUN_ID="$run_id"
```

- 发布正式报告的附件时，给报告对应批次的重绘命令加 `PUBLISH_REPORT=1`。主题的 `perf/report/weighted_spfh/` 保存脱敏简报和论文版 PNG。[发布板卡证据](../../../../doc/output/perf.md#发布板卡证据)

- 共用样本字段 `points` 在本主题表示邻居条目数。每调用耗时 `µs/call = total_ns / (1000 × iterations)`，配对加速比取同档同轮的普通 C++ 耗时除以 RVV 耗时。下面从一份样本副本重算 `summary.json`。

```bash
run_dir=$(make -s print-run-dir TOPIC=features/fpfh)
scratch=$(mktemp -d)
cp "$run_dir/sample.jsonl" "$scratch/sample.jsonl"
make perf-summary TOPIC=features/fpfh SAMPLE_FILE="$scratch/sample.jsonl"
cmp "$run_dir/summary.json" "$scratch/summary.json"
```

## 查看产物

| 位置 | 内容 |
| --- | --- |
| `board/build/` | 本批编译与链接命令、诊断和最终程序反汇编 |
| `board/context.json` | 采样计划与状态、板卡环境、编译选项、PCL revision、部署文件的 SHA-256 和逐箱检查上界 |
| `board/board.log`、`board/sample.jsonl` | 实际执行顺序、部署诊断与逐条原始样本。样本增加 `max_abs_error`，为计时前后两次检查的最大绝对箱差 |
| `board/summary.json`、`board/report.txt` | 配对统计与离线可重印的完整文本 |

- `make print-run-dir TOPIC=features/fpfh` 默认显示向量加权补丁最近的板卡批次。
- 用 `TOPIC_VERSION=pcl` 选择直接编译 PCL 的最近批次，或用 `RUN_ID` 指定已有批次。
- 采样失败时先查 `context.json` 和构建或 SSH 日志，再以新的 `RUN_ID` 重跑。

## 参考资料

[^board]: [主机部署、轮换、校验与写盘](../../../../util/lib/python/perf/board.py)
[^worker]: [板端核心绑定、运行环境和私有目录](../../../../util/lib/python/perf/board_worker.py)
