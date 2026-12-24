# sac_model_circle.h.patch

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/patch/v1/sac_model_circle.h.patch) · [复跑](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md)

组合声明共用一个平方距离成员，保留输出残差和计数的私有入口。

三个入口共用同一份模型头。`getDistancesToModel` 在共同准备后按平台与布局分发，普通循环由 `getDistancesToModelStandard` 承担，向量循环由 `getDistancesToModelRVV` 承担。
