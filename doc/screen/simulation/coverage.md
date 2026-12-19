# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`simulation/include/pcl/simulation/camera.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/camera.h) | 18 | 0 | 0 | 18 | [不做](not-planned.md#simulationincludepclsimulationcamerah) 18 |
| [`simulation/include/pcl/simulation/glsl_shader.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/glsl_shader.h) | 1 | 0 | 0 | 1 | [不做](not-planned.md#simulationincludepclsimulationglsl_shaderh) 1 |
| [`simulation/include/pcl/simulation/model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/model.h) | 2 | 0 | 0 | 2 | [不做](not-planned.md#simulationincludepclsimulationmodelh) 2 |
| [`simulation/include/pcl/simulation/range_likelihood.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/range_likelihood.h) | 19 | 0 | 0 | 19 | [不做](not-planned.md#simulationincludepclsimulationrange_likelihoodh) 19 |
| [`simulation/include/pcl/simulation/scene.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/scene.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [scene.cpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/scene.cpp) |
| [`simulation/include/pcl/simulation/sum_reduce.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/include/pcl/simulation/sum_reduce.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [sum_reduce.cpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/sum_reduce.cpp) |
| [`simulation/src/camera.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/camera.cpp) | 4 | 0 | 0 | 4 | [不做](not-planned.md#simulationsrccameracpp) 4 |
| [`simulation/src/glsl_shader.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/glsl_shader.cpp) | 21 | 0 | 0 | 21 | [不做](not-planned.md#simulationsrcglsl_shadercpp) 21 |
| [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp) | 16 | 2 | 0 | 14 | [绘制前的顶点整理](analysis/vertices.md) 2 · [不做](not-planned.md#simulationsrcmodelcpp) 14 |
| [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp) | 24 | 4 | 0 | 20 | [深度渲染后的 CPU 评分](analysis/likelihood.md) 4 · [不做](not-planned.md#simulationsrcrange_likelihoodcpp) 20 |
| [`simulation/src/scene.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/scene.cpp) | 4 | 0 | 0 | 4 | [不做](not-planned.md#simulationsrcscenecpp) 4 |
| [`simulation/src/sum_reduce.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/sum_reduce.cpp) | 3 | 0 | 0 | 3 | [不做](not-planned.md#simulationsrcsum_reducecpp) 3 |
| 合计 | 112 | 6 | 0 | 106 | 12 个文件 |
