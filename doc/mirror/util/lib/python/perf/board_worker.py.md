# 板端查询、部署与样本回传

**部署之前**

- 主机通过 SSH 向板端 Python 3 发送工作进程源码。`probe` 检查可辨认的物理 riscv64 板卡、可用的 RVV（RISC-V 向量扩展）核心和 `taskset`。板卡型号、当前允许的核心、调频及传感器读数随查询结果返回[^source]<sup>,</sup>[^host]。
- `collect` 再检查板卡，在当前用户主目录内建立独占临时目录，接收两份程序和可选的支撑库。提供支撑库时，子进程的 `LD_LIBRARY_PATH` 指向本次的库目录。随后在指定核心执行 RVV 程序的 `--vlen`，随 `ready` 回传向量位宽、初始环境和文件哈希[^source]<sup>,</sup>[^runner]。

- `runtime_info()` 验证板端根目录、启动器、库及 glibc 版本。每次部署后，`inspect_program()` 在计时前按相同库搜索路径运行配套启动器的 `--list` 或系统 `ldd`，记录核心库实际路径与 SHA-256。指定独立库却解析到其他同名文件时拒绝采集。
- `board_command()` 统一组织绑核、可选启动器、程序与参数。普通采集和点字段研究共用此入口，球计数及 DOTMOD 的分组脚本也导入该函数。

**单条请求**

- 主机请求依次给出构建侧、方法、输入规模、计时遍数、轮号、预热遍数。工作进程将其交给同一核心上的 C++ 计时程序。下列是 `collect()` 内转发的调用[^source]。

```python
measure(board_command(board, root / mode, '--measure', method, points,
                      iterations, number, warmup), env)
```

- 子进程退出码为零且标准输出恰有一行完整数据时，工作进程逐字节转发。计时、结果校验在 C++ 入口完成，返回值的任务和规模等字段由主机校验。异常诊断由主机写入 `board.log`[^source]<sup>,</sup>[^runner]<sup>,</sup>[^host]。

**会话结束**

- 接收部署内容和每次等候请求分别设 60 秒上限，单条测量限 120 秒。探测到控制端断开、超时等异常时，工作进程回收当前测量进程组。
- 收到 `finish` 后读取最后一份环境快照，释放临时目录，再回发 `environment_end`。环境包含 CPU 调频策略、频率（kHz）、温区温度（千分之一摄氏度）和平均负载[^source]。

## 参考资料

[^source]: [板端的运行、超时、清理和传感器读数](../../../../../../util/lib/python/perf/board_worker.py)
[^host]: [主机的部署、请求和样本校验](board.py.md)
[^runner]: [FPFH 测量程序的计时、校验与位宽查询](../../../../../../topic/features/fpfh/perf/src/bench_weighted_spfh.cpp)

## 显式多程序研究协议

点字段研究可选用 `collect-study`，传入两个默认模式或三个公开平面/球模型对照模式。可同时传输一个私有 `data/trace.bin`，将该目录内的文件路径传给研究程序。所有部署文件仍逐个计算 SHA-256，连接结束释放私有目录。原 `collect` 入口维持两程序与支撑库约定。
