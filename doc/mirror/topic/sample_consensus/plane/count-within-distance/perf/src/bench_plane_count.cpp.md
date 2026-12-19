# 完整公开计数测量程序

用已知几何位置生成 PointXYZI，约 60% 点预先定义为内点。`boundary-mixed` 每 16 项放置一个确切临界点，核对 threshold 转换及完整向量计数。`axis-identity`、`axis-adjacent-swap` 使用 PointXYZ 正弦余弦数据、轴向平面及相同的局部换位方式。`plane_count_call` 通过基础模型的公开虚函数调计数。`--check` 只核对输出，`--measure` 创建计时器、先预热再计全部调用，核对返回值并输出带索引规模、云大小和内点数的一行 JSON。

[源文件](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/src/bench_plane_count.cpp) · [运行命令](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/plane/count-within-distance/report.md)
