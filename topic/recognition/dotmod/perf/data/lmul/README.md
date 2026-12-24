# DOTMOD 分组实测

[复算与绘图](../../../doc/run-command.md#从归档重绘五程序结果) · [诊断复算](../../../doc/run-command.md#单行与分流诊断) · [报告](../../../../../../doc/topic/recognition/dotmod/report.md#直接评分的寄存器分组)

- 每个五程序 CSV 对应[清单](manifest.json)中一个独立批次，按测量顺序保留原始总纳秒。case 从零开始，points 为图宽，tw、th 为有效窗口格数，round 从一开始。scope 为清空输出和完整检测。计划含每档图宽高、窗宽高和重复次数、各轮排列、程序及对象来源摘要、非计时分批读数。没有合并早期三程序计时。
- [诊断摘要校验](diagnostics.json)对应四个无表头文件。rows.csv 各列为模式、分组、宽度、偏移、重复次数、总纳秒和命中总数。每个程序按固定顺序输出 46 项。四组依次轮换首位，共四轮。
- selection.csv、confirmation.csv 和 layout.csv 依次为实现、范围、图宽高、窗宽高、轮号、迭代、预热、检测数、校验值及总纳秒。前两批每档六轮，最后一批五轮，各轮循环左移一位。selection 先排通用、m1、m2、m4、m8、select。confirmation 先排 m8、m4、通用、select、m1、m2。layout 先排通用、m4、m8、select、forced。分流程序只用于研究。
- 发布数据移除了机器路径、网络地址和启动标识。每条完整检测都在计时外核对有序列表，时间包括入口内分配、复制、评分和写回。程序中 check、validate 和 probe 都不计时。
