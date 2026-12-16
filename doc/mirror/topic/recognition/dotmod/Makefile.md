# DOTMOD 检测候选构建

根 Make 选中 `TOPIC=recognition/dotmod` 后，候选模式从补丁准备 `dotmod.cpp`、`dotmod.h` 的副本。直接窗口评分的 RVV 实现从副本编译，普通模式编译所选 PCL 源文件。`TOPIC_VERSION=pcl` 时两侧都编译所选 PCL 源文件。其余两个编译单元 `quantizable_modality.cpp` 和 `mask_map.cpp` 均来自该源码树。[主题 Makefile](../../../../../topic/recognition/dotmod/Makefile) · [版本补丁](../../../../../topic/recognition/dotmod/patch/README.md)

从工作台根执行 `make verify TOPIC=recognition/dotmod`。打开 `build/topic/recognition/dotmod/<version>/<mode>/obj/dotmod.o.command` 核对 `-c` 的源文件路径，打开 `.o.d` 核对声明头。性能程序在同一版本目录下的 `perf/` 使用相同的编译来源。[运行命令](../../../../../topic/recognition/dotmod/doc/run-command.md)
