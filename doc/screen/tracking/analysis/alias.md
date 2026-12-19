# 重采样的别名表

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `tracking::ParticleFilterTracker::genAliasTable`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L57) · 推荐优化

普通及 KLD 重采样均提供完整粒子表，前三次扫描只读权重或已定 q，之后消耗高低两栈的循环仍然递推。

**批量操作**　合批生成缩放权重、初始编号并双向分组。

[普通重采样](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L332)和 [KLD 重采样](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/kld_adaptive_particle_filter.hpp#L61)都消费两张表，更新 q[k] 后才知道下次栈顶。

**验收**　保留 float 乘法再存 double，等于一进高端集合，低权项从尾倒填，两端栈序与最终 a、q 逐项比较，固定随机序列复查抽样结果。

## 本页定义

`tracking/include/pcl/tracking/impl/particle_filter.hpp`

- [`template <typename PointInT, typename StateT> void pcl::tracking::ParticleFilterTracker<PointInT, StateT>::genAliasTable( std::vector<int>& a, std::vector<double>& q, const PointCloudStateConstPtr& particles)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L57)，代表函数。
