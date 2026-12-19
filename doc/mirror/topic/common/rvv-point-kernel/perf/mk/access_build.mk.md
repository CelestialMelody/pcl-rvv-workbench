# 补充实验的编译入口

- 直接 PCL 使用 `TOPIC_VERSION=pcl`。普通与 RVV 热点依然走通用对象、依赖及链接命令规则。
- 完整平面以 PCL 源码头优先、模板直接实例化，采用与原主题一致的 Release 宏。真实近邻捕获链接已有 PCL I/O、搜索及支撑库。
- QEMU 正确性和实际 ELF 反汇编由相应入口或准备流程执行。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/mk/access_build.mk)
