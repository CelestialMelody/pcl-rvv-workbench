# 注册点类型的数组运算

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

注册宏为每型产生十六个运算符，数组字段经 traits 重载进入这里，标量字段仍走原重载。

通过带长数组的特征点运算核对逐元素结果和操作数方向。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `traits::plus`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L98) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## `traits::plusscalar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L115) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## `traits::minus`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L132) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## `traits::minusscalar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L149) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## `traits::mulscalar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L166) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## `traits::divscalar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L183) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## `traits::divscalar2`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L200) · 推荐优化

注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。

源码中的遍历范围为 `i < count`。

可经 [特征注册](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/feature_types.hpp#L520) 和 [算术运算符宏](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L253) 提供长数组，按 sizeof 数组与元素大小之比确定长度。

**批量操作**　沿特征数组维度做算术更新。

**验收**　覆盖自引用、两种除法方向、浮点零分母和窄类型转换，短字段原路处理。

## 本页定义

`common/include/pcl/register_point_struct.h`

- [`template<typename T> inline std::enable_if_t<std::is_array<T>::value> pcl::traits::plus (std::remove_const_t<T> &l, const T &r)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L98)，代表函数。
- [`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::plusscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L115)，代表函数。
- [`template<typename T> inline std::enable_if_t<std::is_array<T>::value> pcl::traits::minus (std::remove_const_t<T> &l, const T &r)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L132)，代表函数。
- [`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::minusscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L149)，代表函数。
- [`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::mulscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L166)，代表函数。
- [`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::divscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L183)，代表函数。
- [`template<typename ArrayT, typename ScalarT> inline std::enable_if_t<std::is_array<ArrayT>::value> pcl::traits::divscalar2 (ArrayT &p, const ScalarT &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L200)，代表函数。
