# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`stereo/include/pcl/stereo/digital_elevation_map.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/digital_elevation_map.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [digital_elevation_map.cpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp) |
| [`stereo/include/pcl/stereo/disparity_map_converter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/disparity_map_converter.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [disparity_map_converter.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp) |
| [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp) | 23 | 1 | 0 | 22 | [视差图后处理与反投影](analysis/disparity.md) 1 · [不做](not-planned.md#stereoincludepclstereoimpldisparity_map_converterhpp) 22 |
| [`stereo/include/pcl/stereo/stereo_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_grabber.h) | 3 | 0 | 0 | 3 | [不做](not-planned.md#stereoincludepclstereostereo_grabberh) 3 |
| [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h) | 19 | 1 | 0 | 18 | [立体匹配与代价聚合](analysis/matching.md) 1 · [不做](not-planned.md#stereoincludepclstereostereo_matchingh) 18 |
| [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp) | 8 | 1 | 0 | 7 | [视差图后处理与反投影](analysis/disparity.md) 1 · [不做](not-planned.md#stereosrcdigital_elevation_mapcpp) 7 |
| [`stereo/src/disparity_map_converter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/disparity_map_converter.cpp) | 0 | 0 | 0 | 0 | 编译或显式实例化单元，见 [disparity_map_converter.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp) |
| [`stereo/src/stereo_adaptive_cost_so.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp) | 2 | 1 | 0 | 1 | [立体匹配与代价聚合](analysis/matching.md) 1 · [不做](not-planned.md#stereosrcstereo_adaptive_cost_socpp) 1 |
| [`stereo/src/stereo_block_based.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp) | 2 | 1 | 0 | 1 | [立体匹配与代价聚合](analysis/matching.md) 1 · [不做](not-planned.md#stereosrcstereo_block_basedcpp) 1 |
| [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp) | 15 | 0 | 0 | 15 | [不做](not-planned.md#stereosrcstereo_grabbercpp) 15 |
| [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp) | 13 | 8 | 1 | 4 | [视差图后处理与反投影](analysis/disparity.md) 5 · [立体匹配与代价聚合](analysis/matching.md) 4 · [不做](not-planned.md#stereosrcstereo_matchingcpp) 4 |
| 合计 | 85 | 13 | 1 | 71 | 11 个文件 |
