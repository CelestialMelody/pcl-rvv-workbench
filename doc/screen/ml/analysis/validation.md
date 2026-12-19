# 交叉验证的结果统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

LIBSVM 负责交叉验证，预测表返回后再按类型统计。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SVMTrain::doCrossValidation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L69) · 推荐优化

LIBSVM 返回连续预测数组后，分类相等计数和回归误差及五项统计均由 PCL 完成。

遍历范围见 `i < prob_.l`。

交叉验证后归约误差及相关性统计。

LIBSVM 返回整段 target，回归可并行生成五组积和，分类可用比较掩码计数。

**批量操作**　交叉验证后归约误差及相关性统计。

训练路径在交叉验证分支调用此函数。

分类累计相等数，回归保留平方误差、两组和、两组平方和及乘积和，检查常量标签导致零分母时的输出。

**验收**　与普通实现逐项对照，核对回归与分类分支、常量标签及打印的指标。

## 本页定义

`ml/src/svm_wrapper.cpp`

- [`void pcl::SVMTrain::doCrossValidation()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L69)，代表函数。
