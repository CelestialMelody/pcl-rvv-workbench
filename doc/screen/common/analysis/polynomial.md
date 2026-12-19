# 多项式拟合的法方程

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

拟合次数决定系数表大小，每个样本独立生成一组基项。

用不同次数及秩不足的输入检验返回状态与系数误差。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `PolynomialCalculationsT::bivariatePolynomialApproximation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/polynomial_calculations.hpp#L407) · 推荐优化

固定阶数下各样本产生相同形状的基函数，可跨样本生成乘积并保序累加，求解留给 Eigen。

源码中的主要遍历范围为 `samplePoints`、`xDegree<=polynomial_degree`、`yDegree<=polynomial_degree-xDegree`、`i<parameters_size`、`j<parameters_size`。

**批量操作**　批量生成同阶样本的基函数积并累加法方程。

**验收**　保留同一样本内幂次递推、矩阵对称填充和逆解，检查残差大于 1e-5 的退出。

## 本页定义

`common/include/pcl/common/impl/polynomial_calculations.hpp`

- [`template<typename real> inline bool pcl::PolynomialCalculationsT<real>::bivariatePolynomialApproximation ( std::vector<Eigen::Matrix<real, 3, 1>, Eigen::aligned_allocator<Eigen::Matrix<real, 3, 1> > >& samplePoints, unsigned int polynomial_degree, pcl::BivariatePolynomialT<real>& ret) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/polynomial_calculations.hpp#L407)，代表函数。
