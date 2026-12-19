# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`people/include/pcl/people/ground_based_people_detection_app.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/ground_based_people_detection_app.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [ground_based_people_detection_app.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp) |
| [`people/include/pcl/people/head_based_subcluster.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/head_based_subcluster.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [head_based_subcluster.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/head_based_subcluster.hpp) |
| [`people/include/pcl/people/height_map_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/height_map_2d.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [height_map_2d.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/height_map_2d.hpp) |
| [`people/include/pcl/people/hog.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/hog.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [hog.cpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp) |
| [`people/include/pcl/people/impl/ground_based_people_detection_app.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp) | 28 | 2 | 0 | 26 | [人体候选区域与分类](analysis/classifier.md) 2 · [不做](not-planned.md#peopleincludepclpeopleimplground_based_people_detection_apphpp) 26 |
| [`people/include/pcl/people/impl/head_based_subcluster.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/head_based_subcluster.hpp) | 16 | 0 | 0 | 16 | [不做](not-planned.md#peopleincludepclpeopleimplhead_based_subclusterhpp) 16 |
| [`people/include/pcl/people/impl/height_map_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/height_map_2d.hpp) | 15 | 0 | 0 | 15 | [不做](not-planned.md#peopleincludepclpeopleimplheight_map_2dhpp) 15 |
| [`people/include/pcl/people/impl/person_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp) | 9 | 2 | 0 | 7 | [人体候选区域与分类](analysis/classifier.md) 2 · [不做](not-planned.md#peopleincludepclpeopleimplperson_classifierhpp) 7 |
| [`people/include/pcl/people/impl/person_cluster.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_cluster.hpp) | 24 | 1 | 0 | 23 | [人体候选区域与分类](analysis/classifier.md) 1 · [不做](not-planned.md#peopleincludepclpeopleimplperson_clusterhpp) 23 |
| [`people/include/pcl/people/person_classifier.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/person_classifier.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [person_classifier.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp) |
| [`people/include/pcl/people/person_cluster.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/person_cluster.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [person_cluster.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_cluster.hpp) |
| [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp) | 12 | 6 | 1 | 5 | [人体梯度直方图](analysis/hog.md) 7 · [不做](not-planned.md#peoplesrchogcpp) 5 |
| 合计 | 104 | 11 | 1 | 92 | 12 个文件 |
