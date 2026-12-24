# 主机采集器的连接、轮换与写盘

**两次连接**

- `check_board()` 通过 SSH（远程登录）查询板型、内核、可绑定核心和环境。核号留空时，板端选择满足向量指令与绑定条件的最小核号。连接使用本机非交互认证和已核验的主机密钥[^source]<sup>,</sup>[^worker]。
- `collect()` 再开一个会话，核对两次连接的板型、架构、内核、启动标识、核心和指令集。主机将两份程序与主题指定的支撑库部署到板端，核对各件文件的 SHA-256 后再在同一会话内逐条请求样本[^source]<sup>,</sup>[^worker]。

- `_session()` 显式传递 `BOARD_GLIBC_ROOT`，包括空值。`check_board()` 显示板端 glibc 版本和选择的目录。`collect()` 比较探测与部署两次返回的 `runtime`。不同则停止，不发送计时请求。
- `save_study_context()` 为两种 LMUL 实验从首条事件保存运行编号和板卡信息，检查目录与本次配置一致。字段见[板端运行库记录](../../../../../output/perf.md#板端运行库记录)。

**方法轮换**

- `sample_plan()` 为每个输入规模从第 1 轮开始，用下面的切片轮换调用方传入的方法。FPFH 的第二轮先测 RVV，点字段的第二轮先测 `field-wise`[^source]。

```python
offset = (number - 1) % len(methods)
for method in methods[offset:] + methods[:offset]:
    yield points, number, method
```

**接受一条样本**

1. 主机用主题的显示名更新进度行，将构建侧、方法、输入规模、计时遍数、轮号和预热遍数写入 `board.log`，再发送请求[^source]<sup>,</sup>[^labels]。
2. 核对返回的测量 ID 与各计划字段，并要求 `total_ns` 是无符号 64 位范围内的正整数。通过后写入并刷新 `sample.jsonl`，然后增加完成数。样本行序即实际采集次序[^source]<sup>,</sup>[^output]。
3. 采样前后的环境快照分别写进日志，向调用方返回含实测向量位宽、文件哈希和环境读数的板卡信息。失败或中断时，从本次日志定位已接受的样本数和诊断[^source]<sup>,</sup>[^workflow]。

## 参考资料

[^source]: [主机查询、逐轮请求、校验和落盘](../../../../../../util/lib/python/perf/board.py)
[^worker]: [板端的查询、绑核与回传](board_worker.py.md)
[^labels]: [采样进度的显示名配置](../../../../../config/benchmark-progress.md)
[^output]: [样本字段与同轮配对](../../../../../output/perf.md)
[^workflow]: [两模式采集如何生成汇总和报告](../../../../../../util/lib/python/perf/workflow.py)
