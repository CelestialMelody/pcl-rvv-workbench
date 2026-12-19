# 建树输入与查询结果映射

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

仅处理 PCL 自有的数组转换，搜索树遍历归后端。

核对默认与自定义表示、无效点、乱序重复索引、零结果及原序映射。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `detail::knn_search(C&)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L164) · 推荐优化

非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。

默认下标配置见 [CMake 选项](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/cmake/pcl_options.cmake#L110) 与 [配置模板](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/pcl_config.h.in#L1)，只有 NotCompatWithFlann 允许的实例走这一转换。

单行转换的长度为 请求的 k，末端仍返回 FLANN 的实际 ret。

**批量操作**　将 FLANN 的 size_t 结果按行批量转为点索引。

**验收**　保持每行长度、逐项转换和后端返回计数，兼容类型直接转发。

## `detail::knn_search(vector<Indices>&)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L193) · 推荐优化

非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。

源码中的遍历范围为 `it != indices.cend()`。

默认下标配置见 [CMake 选项](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/cmake/pcl_options.cmake#L110) 与 [配置模板](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/pcl_config.h.in#L1)，只有 NotCompatWithFlann 允许的实例走这一转换。

嵌套结果需逐行 resize，内层 std::copy 涉及不同整数类型的转换，行间不假定连续。

**批量操作**　将 FLANN 的 size_t 结果按行批量转为点索引。

**验收**　保持每行长度、逐项转换和后端返回计数，兼容类型直接转发。

## `KdTreeFLANN::nearestKSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L234) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的遍历范围为 `i < static_cast<std::size_t>(k)`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `detail::radius_search(C&)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L303) · 推荐优化

非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。

默认下标配置见 [CMake 选项](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/cmake/pcl_options.cmake#L110) 与 [配置模板](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/pcl_config.h.in#L1)，只有 NotCompatWithFlann 允许的实例走这一转换。

单行转换的长度为 indices[0].size()，末端返回半径内邻居数。

**批量操作**　将 FLANN 的 size_t 结果按行批量转为点索引。

**验收**　保持每行长度、逐项转换和后端返回计数，兼容类型直接转发。

## `detail::radius_search(vector<Indices>&)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L330) · 推荐优化

非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。

源码中的遍历范围为 `it != indices.cend()`。

默认下标配置见 [CMake 选项](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/cmake/pcl_options.cmake#L110) 与 [配置模板](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/pcl_config.h.in#L1)，只有 NotCompatWithFlann 允许的实例走这一转换。

嵌套结果需逐行 resize，内层 std::copy 涉及不同整数类型的转换，行间不假定连续。

**批量操作**　将 FLANN 的 size_t 结果按行批量转为点索引。

**验收**　保持每行长度、逐项转换和后端返回计数，兼容类型直接转发。

## `KdTreeFLANN::radiusSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L372) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的遍历范围为 `i < neighbors_in_radius`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `KdTreeFLANN::convertCloudToArray(const PointCloud &cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L428) · 推荐优化

已知 XYZ 表示可绕开逐点虚转换，使用同一有效掩码生成两份输出。

源码中的遍历范围为 `cloud_index < original_no_of_points`。

**批量操作**　并行检验默认表示并压缩有效坐标和映射。

**相关计算**　[`PointRepresentation::isValid`](../../common/analysis/representation.md#pointrepresentationisvalid)、[`PointRepresentation::vectorize(const PointT &p, float* out)`](../../common/analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-float-out)。

**验收**　已有直接映射保留，非平凡缩放和自定义表示回退，核对 identity_mapping 与有效行数。

## `KdTreeFLANN::convertCloudToArray(const PointCloud &cloud, const Indices &indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L462) · 推荐优化

已知 XYZ 表示可绕开逐点虚转换，使用同一有效掩码生成两份输出。

源码中的遍历范围为 `indices`。

**批量操作**　并行检验默认表示并压缩有效坐标和映射。

**相关计算**　[`PointRepresentation::isValid`](../../common/analysis/representation.md#pointrepresentationisvalid)、[`PointRepresentation::vectorize(const PointT &p, float* out)`](../../common/analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-float-out)。

**验收**　已有直接映射保留，非平凡缩放和自定义表示回退，核对 identity_mapping 与有效行数。

## 本页定义

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- [`template <class IndexT, class A, class B, class C, class D, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::knn_search(A& index, B& query, C& k_indices, D& dists, unsigned int k, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L164)，代表函数。
- [`template <class IndexT, class A, class B, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::knn_search(A& index, B& query, std::vector<Indices>& k_indices, std::vector<std::vector<float>>& dists, unsigned int k, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L193)，代表函数。
- [`template <typename PointT, typename Dist> int pcl::KdTreeFLANN<PointT, Dist>::nearestKSearch (const PointT &point, unsigned int k, Indices &k_indices, std::vector<float> &k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L234)，代表函数。
- [`template <class IndexT, class A, class B, class C, class D, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::radius_search(A& index, B& query, C& k_indices, D& dists, float radius, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L303)，代表函数。
- [`template <class IndexT, class A, class B, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::radius_search(A& index, B& query, std::vector<Indices>& k_indices, std::vector<std::vector<float>>& dists, float radius, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L330)，代表函数。
- [`template <typename PointT, typename Dist> int pcl::KdTreeFLANN<PointT, Dist>::radiusSearch (const PointT &point, double radius, Indices &k_indices, std::vector<float> &k_sqr_dists, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L372)，代表函数。
- [`template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::convertCloudToArray (const PointCloud &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L428)，代表函数。
- [`template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::convertCloudToArray (const PointCloud &cloud, const Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L462)，代表函数。
