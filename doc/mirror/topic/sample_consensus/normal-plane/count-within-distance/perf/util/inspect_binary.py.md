# 法线平面性能程序的反汇编检查

`perf-asm` 向本脚本传入编译模式、`BENCH` 和可执行文件。公开计数任务检查公开调用和普通双精度 `acos`。对 RVV 模式，同时查独立的 RVV 函数与内联到入口的循环。向量除法或分类指令出现时，检查告失败。给定角度的任务导出 `normal_plane_count_precomputed_angle`，检查索引读、点距 FMA、阈值比较和计数。[脚本源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/inspect_binary.py) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#预计算角度的对照)

例如给定角度版的 `vluxseg3ei32.v` 按索引读取 XYZ，`vluxei32.v` 单独读取曲率和角度。`vmflt.vf` 生成阈值掩码，`vcpop.m` 得到本段内点数。检查结果跟随构建日志保存为 `count-<mode>.asm`。[性能构建片段](../mk/bench.mk.md)
