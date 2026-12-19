# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`kdtree/include/pcl/kdtree/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/io.hpp) | 2 | 0 | 0 | 2 | [不做](not-planned.md#kdtreeincludepclkdtreeimpliohpp) 2 |
| [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp) | 20 | 6 | 2 | 12 | [建树输入与查询结果映射](analysis/index.md) 8 · [不做](not-planned.md#kdtreeincludepclkdtreeimplkdtree_flannhpp) 12 |
| [`kdtree/include/pcl/kdtree/io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/io.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [io.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/io.hpp) |
| [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h) | 18 | 0 | 0 | 18 | [不做](not-planned.md#kdtreeincludepclkdtreekdtreeh) 18 |
| [`kdtree/include/pcl/kdtree/kdtree_flann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree_flann.h) | 4 | 0 | 0 | 4 | [不做](not-planned.md#kdtreeincludepclkdtreekdtree_flannh) 4 |
| [`kdtree/src/kdtree_flann.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/src/kdtree_flann.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [kdtree_flann.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp) |
| 合计 | 44 | 6 | 2 | 36 | 6 个文件 |
