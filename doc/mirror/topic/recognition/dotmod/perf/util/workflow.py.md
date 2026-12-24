# DOTMOD 采样的检测源码与结果

`board-benchmark` 将编译命令、头依赖和反汇编保存在该批次的 `board/build/`。脚本按所选版本核对两个模式实际编译的 `dotmod.cpp` 与读取的 `dotmod.h`，并保存校验值。同一图宽的检测数和结果校验值须一致才写入报告。[脚本源码](../../../../../../../topic/recognition/dotmod/perf/util/workflow.py) · [板卡采样命令](../../../../../../../topic/recognition/dotmod/doc/run-command.md#实板采样)

[离线校验](../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.topic_version`，与请求的 `TOPIC_VERSION` 核对。
