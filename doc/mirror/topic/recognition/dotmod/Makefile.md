# DOTMOD 检测候选构建

根 Make 选中 `TOPIC=recognition/dotmod` 后，候选模式从补丁准备 `dotmod.cpp`、`dotmod.h` 的副本。直接窗口评分的 RVV 实现从副本编译，普通模式编译所选 PCL 源文件。`TOPIC_VERSION=pcl` 时两侧都编译所选 PCL 源文件。其余两个编译单元 `quantizable_modality.cpp` 和 `mask_map.cpp` 均来自该源码树。[主题 Makefile](../../../../../topic/recognition/dotmod/Makefile) · [版本补丁](../../../../../topic/recognition/dotmod/patch/README.md)

从工作台根执行 `make verify TOPIC=recognition/dotmod`。打开 `build/topic/recognition/dotmod/<version>/<mode>/obj/dotmod.o.command` 核对 `-c` 的源文件路径，打开 `.o.d` 核对声明头。性能程序在同一版本目录下的 `perf/` 使用相同的编译来源。[运行命令](../../../../../topic/recognition/dotmod/doc/run-command.md)

## 分组复验

[主题命令](../../../../../topic/recognition/dotmod/doc/run-command.md#比较直接评分的寄存器分组)说明 DOTMOD_LMUL、DOTMOD_PROFILE 和独立采集。v1 非默认分组的目录为 v1/&lt;分组&gt;，在生成的 m8 源码后应用一个增量。其余版本保留原构建规则。

lmul-probes 单独编译行探针与按宽度选择的对照，lmul-diagnostics 读取脱敏计时。DOTMOD_ARCHIVE 只影响分组离线目标，入口和字段见[归档命令](../../../../../topic/recognition/dotmod/doc/run-command.md#从归档重绘五程序结果)。
