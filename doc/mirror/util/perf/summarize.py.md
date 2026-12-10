# 主机离线汇总命令

## 选择样本与方法

- 主机用 `make perf-summary` 复算已采集的逐行 JSON 样本。点字段主题 Makefile 传入 `SAMPLE_FILE`、`BENCH`、基线 `compiler-auto-vec` 及两个候选 `field-wise` 和 `segment`。从已经完成的采集[回看与复算](../../../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)时，`BENCH` 要与样本的测量任务一致[^topic-make]<sup>,</sup>[^summary-cli]。
- 要直接调用此脚本，在工作台根运行下例，按提示操作时输入一个已有样本文件的路径。示例对应 `indexed_xyz_load` 样本，使用 Python 3.11 或更新版本。

```bash
read -r -p 'Sample file: ' sample_file
python3 util/perf/summarize.py --benchmark indexed_xyz_load \
  --baseline compiler-auto-vec --candidate field-wise --candidate segment -- "$sample_file"
```

## 替换同目录汇总

- `main()` 用 UTF-8 读取样本，交给配对统计库计算，再填入原始文件名。下面的写入片段先将完整 JSON 写进汇总目录内的临时目录，再替换已有的 `summary.json`[^summary-cli]<sup>,</sup>[^summary-lib]。

```python
        with TemporaryDirectory(dir=output.parent) as scratch:
            pending = Path(scratch) / output.name
            pending.write_text(json.dumps(summary, indent=2, allow_nan=False) + '\n', encoding='utf-8')
            pending.replace(output)
```

- 成功时打印汇总路径。输入指向输出文件、样本不合规或文件操作失败时返回 2。替换前失败会保留原汇总。字段、单位和复算条件见性能样本与配对汇总[^summary-cli]<sup>,</sup>[^output-format]。

## 参考资料

[^summary-cli]: [主机汇总工具的参数、样本输入及输出](../../../../util/perf/summarize.py)
[^topic-make]: [主题为 perf-summary 选择测量任务与方法的位置](../../../../topic/common/rvv-point-kernel/Makefile)
[^summary-lib]: [样本分组、配对和中位数计算](../lib/python/perf/summary.py.md)
[^output-format]: [性能样本和汇总的字段与单位](../../../output/perf.md)
