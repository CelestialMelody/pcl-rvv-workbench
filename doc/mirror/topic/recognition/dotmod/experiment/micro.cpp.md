# micro.cpp

独立行探针。reconfig 在循环内重新设置 vl，fixed 把相同配置放在循环外。registers 预载两个输入，compare 预先按位与，count_only 只重复掩码计数与标量累加。load_count 的计数不依赖当前加载，overlap 覆盖输入寄存器，chain 沿用上轮按位与的结果。row 按真实 vl 处理余段。所有模式都累加并检查命中数。

[原文件](../../../../../../topic/recognition/dotmod/experiment/micro.cpp) · [复跑](../../../../../../topic/recognition/dotmod/doc/run-command.md#单行与分流诊断)
