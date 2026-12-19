# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`octree/include/pcl/octree/impl/octree2buf_base.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree2buf_base.hpp) | 22 | 0 | 0 | 22 | [不做](not-planned.md#octreeincludepcloctreeimploctree2buf_basehpp) 22 |
| [`octree/include/pcl/octree/impl/octree_base.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_base.hpp) | 19 | 0 | 0 | 19 | [不做](not-planned.md#octreeincludepcloctreeimploctree_basehpp) 19 |
| [`octree/include/pcl/octree/impl/octree_iterator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_iterator.hpp) | 18 | 0 | 0 | 18 | [不做](not-planned.md#octreeincludepcloctreeimploctree_iteratorhpp) 18 |
| [`octree/include/pcl/octree/impl/octree_pointcloud.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_pointcloud.hpp) | 31 | 0 | 0 | 31 | [不做](not-planned.md#octreeincludepcloctreeimploctree_pointcloudhpp) 31 |
| [`octree/include/pcl/octree/impl/octree_pointcloud_adjacency.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_pointcloud_adjacency.hpp) | 8 | 0 | 0 | 8 | [不做](not-planned.md#octreeincludepcloctreeimploctree_pointcloud_adjacencyhpp) 8 |
| [`octree/include/pcl/octree/impl/octree_pointcloud_voxelcentroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_pointcloud_voxelcentroid.hpp) | 3 | 0 | 0 | 3 | [不做](not-planned.md#octreeincludepcloctreeimploctree_pointcloud_voxelcentroidhpp) 3 |
| [`octree/include/pcl/octree/impl/octree_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp) | 20 | 0 | 4 | 16 | [八叉树叶内查询](analysis/leaf.md) 4 · [不做](not-planned.md#octreeincludepcloctreeimploctree_searchhpp) 16 |
| [`octree/include/pcl/octree/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头 |
| [`octree/include/pcl/octree/octree2buf_base.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree2buf_base.h) | 56 | 0 | 0 | 56 | [不做](not-planned.md#octreeincludepcloctreeoctree2buf_baseh) 56 |
| [`octree/include/pcl/octree/octree_base.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_base.h) | 47 | 0 | 0 | 47 | [不做](not-planned.md#octreeincludepcloctreeoctree_baseh) 47 |
| [`octree/include/pcl/octree/octree_container.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_container.h) | 31 | 0 | 0 | 31 | [不做](not-planned.md#octreeincludepcloctreeoctree_containerh) 31 |
| [`octree/include/pcl/octree/octree_impl.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_impl.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头 |
| [`octree/include/pcl/octree/octree_iterator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_iterator.h) | 43 | 0 | 0 | 43 | [不做](not-planned.md#octreeincludepcloctreeoctree_iteratorh) 43 |
| [`octree/include/pcl/octree/octree_key.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_key.h) | 12 | 0 | 0 | 12 | [不做](not-planned.md#octreeincludepcloctreeoctree_keyh) 12 |
| [`octree/include/pcl/octree/octree_node_pool.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_node_pool.h) | 5 | 0 | 0 | 5 | [不做](not-planned.md#octreeincludepcloctreeoctree_node_poolh) 5 |
| [`octree/include/pcl/octree/octree_nodes.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_nodes.h) | 34 | 0 | 0 | 34 | [不做](not-planned.md#octreeincludepcloctreeoctree_nodesh) 34 |
| [`octree/include/pcl/octree/octree_pointcloud.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud.h) | 15 | 0 | 0 | 15 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloudh) 15 |
| [`octree/include/pcl/octree/octree_pointcloud_adjacency.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_adjacency.h) | 5 | 0 | 0 | 5 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_adjacencyh) 5 |
| [`octree/include/pcl/octree/octree_pointcloud_adjacency_container.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_adjacency_container.h) | 20 | 0 | 0 | 20 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_adjacency_containerh) 20 |
| [`octree/include/pcl/octree/octree_pointcloud_changedetector.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_changedetector.h) | 2 | 0 | 0 | 2 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_changedetectorh) 2 |
| [`octree/include/pcl/octree/octree_pointcloud_density.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_density.h) | 10 | 0 | 0 | 10 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_densityh) 10 |
| [`octree/include/pcl/octree/octree_pointcloud_occupancy.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_occupancy.h) | 4 | 0 | 0 | 4 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_occupancyh) 4 |
| [`octree/include/pcl/octree/octree_pointcloud_pointvector.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_pointvector.h) | 2 | 0 | 0 | 2 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_pointvectorh) 2 |
| [`octree/include/pcl/octree/octree_pointcloud_singlepoint.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_singlepoint.h) | 2 | 0 | 0 | 2 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_singlepointh) 2 |
| [`octree/include/pcl/octree/octree_pointcloud_voxelcentroid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_pointcloud_voxelcentroid.h) | 11 | 0 | 0 | 11 | [不做](not-planned.md#octreeincludepcloctreeoctree_pointcloud_voxelcentroidh) 11 |
| [`octree/include/pcl/octree/octree_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/octree_search.h) | 13 | 0 | 0 | 13 | [不做](not-planned.md#octreeincludepcloctreeoctree_searchh) 13 |
| [`octree/src/octree_inst.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/src/octree_inst.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元 |
| 合计 | 433 | 0 | 4 | 429 | 27 个文件 |
