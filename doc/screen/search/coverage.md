# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`search/include/pcl/search/auto.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/auto.h) | 1 | 0 | 0 | 1 | [不做](not-planned.md#searchincludepclsearchautoh) 1 |
| [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h) | 8 | 0 | 0 | 8 | [不做](not-planned.md#searchincludepclsearchbrute_forceh) 8 |
| [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h) | 13 | 0 | 0 | 13 | [不做](not-planned.md#searchincludepclsearchflann_searchh) 13 |
| [`search/include/pcl/search/impl/auto.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/auto.hpp) | 2 | 0 | 0 | 2 | [不做](not-planned.md#searchincludepclsearchimplautohpp) 2 |
| [`search/include/pcl/search/impl/brute_force.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp) | 7 | 7 | 0 | 0 | [穷举近邻搜索](analysis/brute.md) 7 |
| [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp) | 11 | 1 | 4 | 6 | [建树输入与查询结果映射](analysis/index.md) 5 · [不做](not-planned.md#searchincludepclsearchimplflann_searchhpp) 6 |
| [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp) | 8 | 0 | 0 | 8 | [不做](not-planned.md#searchincludepclsearchimplkdtreehpp) 8 |
| [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp) | 7 | 1 | 1 | 5 | [有组织点云搜索](analysis/organized.md) 2 · [不做](not-planned.md#searchincludepclsearchimplorganizedhpp) 5 |
| [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp) | 12 | 1 | 0 | 11 | [近邻结果重排](analysis/ordering.md) 1 · [不做](not-planned.md#searchincludepclsearchimplsearchhpp) 11 |
| [`search/include/pcl/search/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree.h) | 3 | 0 | 0 | 3 | [不做](not-planned.md#searchincludepclsearchkdtreeh) 3 |
| [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h) | 32 | 2 | 2 | 28 | [建树输入与查询结果映射](analysis/index.md) 4 · [不做](not-planned.md#searchincludepclsearchkdtree_nanoflannh) 28 |
| [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h) | 14 | 0 | 0 | 14 | [不做](not-planned.md#searchincludepclsearchoctreeh) 14 |
| [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h) | 10 | 1 | 0 | 9 | [有组织点云搜索](analysis/organized.md) 1 · [不做](not-planned.md#searchincludepclsearchorganizedh) 9 |
| [`search/include/pcl/search/pcl_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/pcl_search.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头 |
| [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h) | 11 | 0 | 0 | 11 | [不做](not-planned.md#searchincludepclsearchsearchh) 11 |
| [`search/src/auto.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/src/auto.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [auto.h](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/auto.h) |
| [`search/src/brute_force.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/src/brute_force.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [brute_force.h](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h) |
| [`search/src/kdtree.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/src/kdtree.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [kdtree.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp) |
| [`search/src/octree.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/src/octree.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [octree.h](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h) |
| [`search/src/organized.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/src/organized.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [organized.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp) |
| [`search/src/search.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/src/search.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [search.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp) |
| 合计 | 139 | 13 | 7 | 119 | 21 个文件 |
