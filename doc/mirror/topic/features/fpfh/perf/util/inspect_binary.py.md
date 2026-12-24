# 加权入口与指令归属

`make verify` 检查各测试对象的头依赖，并拒绝从动态库导入加权成员。测试允许内联。`perf-check` 检查公开入口及普通回退成员由本地实例化对象提供，`perf-asm` 导出两种模式的热点指令。专用路径核对融合乘加及跨步加载，统一路径按照显式构建选项检查跨步读、float 乘/加、拓宽与窄化。逐邻居归约必须含 `vfwredosum.vs`，寄存器内累加必须含 `vfwadd.wv` 与 `vfredosum.vs`。

[源码](../../../../../../../topic/features/fpfh/perf/util/inspect_binary.py) · [运行与检查](../../../../../../../topic/features/fpfh/doc/run-command.md)
