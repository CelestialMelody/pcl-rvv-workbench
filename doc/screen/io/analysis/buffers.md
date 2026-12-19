# 帧缓冲的时间统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

同一帧的像素在时间窗口中按下标一一对应。

对照窗口初次填充、环绕及有效和无效样本互换。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::MedianBuffer::push`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L149) · 暂缓优化

每个像素的插入位置和移动次数可不同。

源码中的主要遍历范围为 `i < size_`、`j < window_size_`、`j >= 0`。

**批量操作**　按像素并行比较和移动有序窗口。

**复筛**　统计窗口大小与同批移动长度差异，比较掩码移动和原早退。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `io::AverageBuffer::push`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L259) · 推荐优化

跨帧有状态但各像素独立，计数可用掩码调整。

源码中的遍历范围为 `i < size_`。

**批量操作**　同时扣除旧值、加入新值并更新无效数。

**验收**　保持类型提升、窗口交换及输入清空。

## 本页定义

`io/include/pcl/io/impl/buffers.hpp`

- [`template <typename T> void pcl::io::MedianBuffer<T>::push (std::vector<T>& data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L149)，代表函数。
- [`template <typename T> void pcl::io::AverageBuffer<T>::push (std::vector<T>& data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L259)，代表函数。
