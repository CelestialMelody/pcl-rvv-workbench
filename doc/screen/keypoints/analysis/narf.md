# NARF 兴趣图与关键点

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `NarfKeypoint::calculateCompleteInterestImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L217) · 暂缓优化

每层的资格判断夹在逐中心处理中，能否在原循环内跳过整块邻域准备取决于掩码布局和分流分布。

**批量操作**　按块筛出无效中心和可复用粗层分数的像素。

逐层从粗到细处理，中心先清零，量程无效或命中阴影、帷幕标志就跳过。

量程严格小于启用门限时从裁边后的半分辨率坐标取值，其余中心才扩展队列并累计方向箱。

这里没有独立写 2 的扫描，保留各层依赖和逐中心生长。

**复筛**　关闭稀疏模式，对单层和递归输入记录每块跳过、复用、需生长的比例及提取标志的成本。

若能就地分流并降低整层开销，逐层对照裁边、量程等号及最终得分后试做。

若仍逐点拆掩码且额外整理抵消节省，则不做。

## `NarfKeypoint::calculateSparseInterestImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L422) · 推荐优化

邻域扩展前有独立的整图扫描，按像素合并判定可减少分支和有效像素的重复写入。

**批量操作**　分块检查量程与边界标志，连续写入 0 或 2。

[公开示例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/doc/tutorials/content/sources/narf_keypoint_extraction/narf_keypoint_extraction.cpp#L162)设置距离图与正支撑尺寸后调用 `compute`，经检测与选点进入[兴趣图分流](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L203)，[默认启用稀疏模式](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/narf_keypoint.h#L108)。

已有缓存直接返回，也可用 `getInterestImage` 触发首次计算。

[初始化](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L457)覆盖 `width × height` 个像素。

[量程有限](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L464)且既非阴影边界也非遮挡帷幕点时写 2，表示待算，其余写 0。

量程按点记录跨步读，只有有效像素才需取[两位标志](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types.h#L190)。

保留 `bitset` 接口或按已验证布局提取，不能假定其存储就是 32 位整数。

[邻域阶段](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L486)跳过已写成不大于 1 的像素。

队列随访问扩展，访问位和方向箱会重复命中，低分可清零一片邻居，高分则按同方向排序、剔除近点并重算邻居得分，写回影响后续中心。

保留生长次序、18 箱归约、原范数与平方门限的比较和抑制顺序。

固定方向列表后可批算距离及分数，先查列表长度和间接读开销，能保留极值且抵消整理才试，否则只做初始化。

**验收**　使用未缓存的普通单线程路径，覆盖有限值、NaN、正负无穷、两种标志各自及同时置位、仅障碍边界、短行和尾块。

先逐像素比对初始化的 0 与 2，再查最终兴趣图、关键点和输出顺序。

分开量初始化和整次调用，与编译器优化过的单次赋值版本比较，计入标志提取成本。

## `NarfKeypoint::calculateInterestPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L703) · 推荐优化

排序前已取得整幅兴趣图，成批比较可减少逐像素分支，按行序交回通过的中心。

**批量操作**　按行并行筛选量程和兴趣值，再检查局部极大值。

[首轮扫描](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L730)跳过无效量程或兴趣值严格低于门限的像素。

开启抑制时，内区可以跨中心比较 3 × 3 窗，边界只看图内邻居。

保持 `邻值 <= 中心值` 时继续的语义，保留并列和非有限比较结果。

后续拟合逐圈传播无效射线。

排序后按已接受点做最小间距检查，首次过近即退出，接受后更新点集与图像位。

固定当前点可分块比较已选点，先查实际早退位置和集合长度，若多读抵消收益则保留逐点早退。

**相关计算**　[`NarfKeypoint::calculateSparseInterestImage`](narf.md#narfkeypointcalculatesparseinterestimage)。

**验收**　固定同一兴趣图，对照无效量程、门限两侧及等号、平台并列、四边四角、抑制开关和拟合失败。

核对排序前顺序、强度、最终三维点、标记图及数量上限，计入排序和拟合。

## `NarfKeypoint::detectKeypoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L875) · 暂缓优化

标记图完成后可按块独立取号，但 `vector<bool>` 不提供可移植的连续布尔数组视图。

**批量操作**　按标记位压缩连续像素编号并保序追加。

先清空输出，指定索引、缺少边界提取器或距离图时早返。

正常路径等选点完成后，按像素编号从小到大读完整标记图，同一位置只输出一次。

验证时对照标记图，不能按强度排序的三维点列表直接推断下标顺序。

**相关计算**　[`NarfKeypoint::calculateInterestPoints`](narf.md#narfkeypointcalculateinterestpoints)。

**复筛**　用全空、稀疏、密集和跨字尾块核对结果大小、宽高及递增下标。

查目标实现能否合法低成本取批量掩码，连同解包和追加仍省时才做，若只能逐位转存且无净收益则不做。

## 本页定义

`keypoints/src/narf_keypoint.cpp`

- [`void pcl::NarfKeypoint::calculateCompleteInterestImage ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L217)，代表函数。
- [`void pcl::NarfKeypoint::calculateSparseInterestImage ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L422)，代表函数。
- [`void pcl::NarfKeypoint::calculateInterestPoints ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L703)，代表函数。
- [`void pcl::NarfKeypoint::detectKeypoints (NarfKeypoint::PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L875)，代表函数。
