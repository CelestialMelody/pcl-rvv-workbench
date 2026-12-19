# 合法矩阵形状的普通回退

`VariableBinsPreserveOrdinaryFallback` 由两种编译模式执行。先为 7/5/9 三段提供共同有效的行号，再缩短中段的矩阵行数或将其列数改为零。输入仍能由普通加权计算，RVV 助手拒绝这些矩阵形状。测试用独立参考核对输出长度、各箱及零段，并检查非零旧输出被覆盖。其余四项变长公开行为由 PCL 原生加权测试直接提供。

[源码](../../../../../../../../topic/features/fpfh/test/src/case/test_variable_bins.cpp) · [运行与检查](../../../../../../../../topic/features/fpfh/doc/test-command.md)
