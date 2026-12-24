# 固定斜率的插值

[原文件](../../../../../../../topic/common/rvv-math/atan2/fit/fit.py) · [运行入口](../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

make fit 用十进制半角公式和 110 项交错级数计算节点值，再用拉格朗日基还原幂系数。生成日志中的 model 和 rounded 分别记录两组最大绝对误差和对应参数 t。

```text
    nodes = [(1+x)/2 for x in roots]
```

脚本还读取 `patch/v1/rvv_math.hpp.patch` 中的十六进制系数。与重新计算的九个 float 位模式不一致时，make fit 失败，避免补丁和实验分别漂移。
