# 坐标变换与主轴投影

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

同一变换参数供整批点使用，先处理规则浮点布局，索引版按输入下标聚集。

核对原地与异地、非稠密跳过项、重复下标、非坐标字段和齐次分量。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `demeanPointCloud(ConstCloudIterator, PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L932) · 暂缓优化

未知长度要先遍历再复位，逐项虚调用可能抵消算术节省。

源码中的遍历范围为 `cloud_iterator.isValid()`。

**批量操作**　分段读取迭代器并减去质心。

**复筛**　检查常用迭代器是否支持不改变消费语义的块访问并比较整理与三次减法的成本。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `demeanPointCloud(cloud, PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L965) · 推荐优化

各输出点或矩阵列独立，可合并定步读写与坐标减法。

源码中的遍历范围为 `cloud_out`。

**批量操作**　对多点广播质心并减去三个坐标。

**验收**　保留整云复制或列矩阵初始化，区分先转 float 再减与减后转换。

## `demeanPointCloud(cloud, indices, PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L982) · 推荐优化

各输出点或矩阵列独立，可合并定步读写与坐标减法。

源码中的遍历范围为 `i < indices.size()`。

**批量操作**　对多点广播质心并减去三个坐标。

**验收**　保留整云复制或列矩阵初始化，区分先转 float 再减与减后转换。

## `demeanPointCloud(ConstCloudIterator, Matrix)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1022) · 暂缓优化

未知长度要先遍历再复位，逐项虚调用可能抵消算术节省。

源码中的遍历范围为 `cloud_iterator.isValid()`。

**批量操作**　分段读取迭代器并减去质心。

**复筛**　检查常用迭代器是否支持不改变消费语义的块访问并比较整理与三次减法的成本。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `demeanPointCloud(cloud, Matrix)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1053) · 推荐优化

各输出点或矩阵列独立，可合并定步读写与坐标减法。

源码中的遍历范围为 `i < npts`。

**批量操作**　对多点广播质心并减去三个坐标。

**验收**　保留整云复制或列矩阵初始化，区分先转 float 再减与减后转换。

## `demeanPointCloud(cloud, indices, Matrix)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1076) · 推荐优化

各输出点或矩阵列独立，可合并定步读写与坐标减法。

源码中的遍历范围为 `i < npts`。

**批量操作**　对多点广播质心并减去三个坐标。

**验收**　保留整云复制或列矩阵初始化，区分先转 float 再减与减后转换。

## `PCA::update`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L95) · 暂缓优化

关闭 basis_only 时调整了动态矩阵尺寸，旧列是否仍有可对照的有效输入尚待确认。

源码中的主要遍历范围为 `i < a.size()`、`i<eigenvalues_.size()`、`i <(coefficients_.cols() - 1)`。

仅在系数矩阵有多列且分支实际使用这些列时评估，先核对动态 resize 后的数据有效性。

**批量操作**　对旧系数列批量左乘同一旋转并平移。

**复筛**　核查 coefficients_ 调整行列数后旧列内容与 R、etha 的实际维度，验证能否保留原有语义并批算多列。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `PCA::project`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L178) · 推荐优化

PCA 初始化完成后每个稠密点使用同一组基向量。

源码中的主要遍历范围为 `i < input.size()`、`input`。

**批量操作**　用固定特征向量矩阵成批投影或重建。

**验收**　仅对独立稠密缓冲改写，重建非稠密分支读 input.size 并追加，保留原循环。

## `PCA::reconstruct`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L220) · 推荐优化

PCA 初始化完成后每个稠密点使用同一组基向量。

源码中的主要遍历范围为 `i < projection.size()`、`i < input.size()`。

**批量操作**　用固定特征向量矩阵成批投影或重建。

**验收**　仅对独立稠密缓冲改写，重建非稠密分支读 input.size 并追加，保留原循环。

## `estimateProjectionMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/projection_matrix.hpp#L82) · 推荐优化

每个像素坐标与空间坐标能同时贡献多个积。

源码中的遍历范围为 `pointIt`。

**批量操作**　按点构造投影方程的四组矩阵项。

**验收**　保留只看 x 有限的判断、原始像素下标和 Eigen 末端求解，核对残差。

## `transformPointCloud(cloud, Matrix4)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L220) · 推荐优化

普通 Transformer 每次仅变换一个点，跨点可复用系数并合并有限性判断。

源码中的遍历范围为 `i < cloud_out.size()`。

RV64 使用 [普通 se3](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L91)，逐点把前三个输入分量复制到局部数组后计算三行，x86 特化把一个点的输出分量放在同一寄存器中。

[变换用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_transforms.cpp#L109)使用 100 点整云和隔点取得的 50 个索引，检查坐标及尺寸，另有带法向和字段复制开关的分支。

输入与输出不同才准备目标云，copy_all_fields 打开时先赋整云，否则按宽高调整尺寸，不能把被跳过点的字段一律写零。

**批量操作**　跨点广播三行仿射系数计算 XYZ。

[稠密与稀疏用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_transforms.cpp#L109)分别检查元数据、逐点坐标和首个无效点，另需哨兵字段区分复制与未覆盖位置。

**验收**　保留 copy_all_fields 分流，先读完当前块再写，乱序索引与输出重叠时回退，普通路径写齐次一。

## `transformPointCloud(cloud, indices, Matrix4)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L262) · 推荐优化

普通 Transformer 每次仅变换一个点，跨点可复用系数并合并有限性判断。

源码中的遍历范围为 `i < npts`。

RV64 使用 [普通 se3](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L91)，逐点把前三个输入分量复制到局部数组后计算三行，x86 特化把一个点的输出分量放在同一寄存器中。

[变换用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_transforms.cpp#L109)使用 100 点整云和隔点取得的 50 个索引，检查坐标及尺寸，另有带法向和字段复制开关的分支。

第 i 项从 cloud_in[indices[i]] 读取，写入第 i 个输出槽，下标相同也必须产生多个结果。

**批量操作**　跨点广播三行仿射系数计算 XYZ。

**验收**　保留 copy_all_fields 分流，先读完当前块再写，乱序索引与输出重叠时回退，普通路径写齐次一。

## `transformPointCloud(PointXY, Affine2f)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L309) · 推荐优化

PointXY 只需两行系数，能并行替代逐点小矩阵乘法。

源码中的遍历范围为 `i < cloud_out.size()`。

**批量操作**　按二维坐标对成批做仿射变换。

**验收**　仅按 XY 有限性判断，验证平移及跳过点的原值。

## `transformPointCloudWithNormals(cloud, Matrix4)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L348) · 推荐优化

两次小矩阵乘法共享旋转系数和位置有效掩码。

源码中的遍历范围为 `i < cloud_out.size()`。

RV64 使用 [普通 se3](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L91)，逐点把前三个输入分量复制到局部数组后计算三行，x86 特化把一个点的输出分量放在同一寄存器中。

法向使用 [so3](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L79)，普通路径不平移且写零到第四槽。

[变换用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_transforms.cpp#L109)使用 100 点整云和隔点取得的 50 个索引，检查坐标及尺寸，另有带法向和字段复制开关的分支。

输入与输出不同才准备目标云，copy_all_fields 打开时先赋整云，否则按宽高调整尺寸，不能把被跳过点的字段一律写零。

**批量操作**　同批变换坐标与法向量。

**验收**　位置含平移而法向仅旋转，检查齐次一与零、无效法向及字段复制开关。

## `transformPointCloudWithNormals(cloud, indices, Matrix4)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L394) · 推荐优化

两次小矩阵乘法共享旋转系数和位置有效掩码。

源码中的遍历范围为 `i < cloud_out.size()`。

RV64 使用 [普通 se3](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L91)，逐点把前三个输入分量复制到局部数组后计算三行，x86 特化把一个点的输出分量放在同一寄存器中。

法向使用 [so3](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L79)，普通路径不平移且写零到第四槽。

[变换用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_transforms.cpp#L109)使用 100 点整云和隔点取得的 50 个索引，检查坐标及尺寸，另有带法向和字段复制开关的分支。

第 i 项从 cloud_in[indices[i]] 读取，写入第 i 个输出槽，下标相同也必须产生多个结果。

**批量操作**　同批变换坐标与法向量。

**验收**　位置含平移而法向仅旋转，检查齐次一与零、无效法向及字段复制开关。

## 本页定义

`common/include/pcl/common/centroid.h`

- [`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L660)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L669)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L689)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L697)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L718)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L727)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L749)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L758)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L782)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L791)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L813)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L821)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L844)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L853)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L877)，参数适配或转发入口。
- [`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L886)，参数适配或转发入口。

`common/include/pcl/common/impl/centroid.hpp`

- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out, int npts)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L932)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L965)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L982)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1012)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out, int npts)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1022)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1053)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1076)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1100)，参数适配或转发，共用同一结果。

`common/include/pcl/common/impl/pca.hpp`

- [`template<typename PointT> inline void pcl::PCA<PointT>::update (const PointT& input_point, FLAG flag)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L95)，代表函数。
- [`template<typename PointT> inline void pcl::PCA<PointT>::project (const PointT& input, PointT& projection)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L165)，共用的逐项计算或适配。
- [`template<typename PointT> inline void pcl::PCA<PointT>::project (const PointCloud& input, PointCloud& projection)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L178)，代表函数。
- [`template<typename PointT> inline void pcl::PCA<PointT>::reconstruct (const PointT& projection, PointT& input)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L207)，共用的逐项计算或适配。
- [`template<typename PointT> inline void pcl::PCA<PointT>::reconstruct (const PointCloud& projection, PointCloud& input)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L220)，代表函数。

`common/include/pcl/common/impl/projection_matrix.hpp`

- [`template <typename PointT> double pcl::estimateProjectionMatrix ( typename pcl::PointCloud<PointT>::ConstPtr cloud, Eigen::Matrix<float, 3, 4, Eigen::RowMajor>& projection_matrix, const Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/projection_matrix.hpp#L82)，代表函数。

`common/include/pcl/common/impl/transforms.hpp`

- [`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L220)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L262)，代表函数。
- [`inline void pcl::transformPointCloud(const pcl::PointCloud<pcl::PointXY> &cloud_in, pcl::PointCloud<pcl::PointXY> &cloud_out, const Eigen::Affine2f &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L309)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L348)，代表函数。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L394)，代表函数。
- [`template <typename PointT, typename Scalar> inline void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 3, 1> &offset, const Eigen::Quaternion<Scalar> &rotation, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L445)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> inline void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 3, 1> &offset, const Eigen::Quaternion<Scalar> &rotation, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L459)，参数适配或转发，共用同一结果。

`common/include/pcl/common/transforms.h`

- [`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L58)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L67)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L85)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L95)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L114)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L124)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L143)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L152)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L170)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L180)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L199)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L210)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L235)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L260)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L279)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L289)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L316)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L344)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L365)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L376)，参数适配或转发，共用同一结果。
- [`template <typename PointT> inline void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Vector3f &offset, const Eigen::Quaternionf &rotation, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L402)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Vector3f &offset, const Eigen::Quaternionf &rotation, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L429)，参数适配或转发，共用同一结果。
