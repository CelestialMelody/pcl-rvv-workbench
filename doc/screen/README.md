# PCL 的 RVV 静态筛选

## 筛选结果

PCL 自有 CPU 库代码已完成静态筛选。点击模块名查看筛选结果，点击文件数查看逐文件覆盖。

| 模块 | 已查文件数 | 函数定义总数 | 推荐优化（项） | 暂缓优化（项） | 优化待办 |
| --- | --- | --- | --- | --- | --- |
| [2d](2d/report.md) | [10](2d/coverage.md) | 86 | 19 | 4 | [待办](2d/todo.md) |
| [common](common/report.md) | [122](common/coverage.md) | 2527 | 113 | 19 | [待办](common/todo.md) |
| [features](features/report.md) | [136](features/coverage.md) | 659 | 59 | 18 | [待办](features/todo.md) |
| [filters](filters/report.md) | [109](filters/coverage.md) | 608 | 46 | 18 | [待办](filters/todo.md) |
| [geometry](geometry/report.md) | [15](geometry/coverage.md) | 206 | 3 | 1 | [待办](geometry/todo.md) |
| [io](io/report.md) | [151](io/coverage.md) | 1349 | 65 | 18 | [待办](io/todo.md) |
| [kdtree](kdtree/report.md) | [6](kdtree/coverage.md) | 44 | 6 | 2 | [待办](kdtree/todo.md) |
| [keypoints](keypoints/report.md) | [29](keypoints/coverage.md) | 282 | 12 | 12 | [待办](keypoints/todo.md) |
| [ml](ml/report.md) | [40](ml/coverage.md) | 245 | 18 | 4 | [待办](ml/todo.md) |
| [octree](octree/report.md) | [27](octree/coverage.md) | 433 | 0 | 4 | — |
| [outofcore](outofcore/report.md) | [32](outofcore/coverage.md) | 288 | 7 | 1 | [待办](outofcore/todo.md) |
| [people](people/report.md) | [12](people/coverage.md) | 104 | 10 | 1 | [待办](people/todo.md) |
| [recognition](recognition/report.md) | [70](recognition/coverage.md) | 840 | 41 | 5 | [待办](recognition/todo.md) |
| [registration](registration/report.md) | [126](registration/coverage.md) | 918 | 34 | 10 | [待办](registration/todo.md) |
| [sample_consensus](sample_consensus/report.md) | [70](sample_consensus/coverage.md) | 387 | 67 | 5 | [待办](sample_consensus/todo.md) |
| [search](search/report.md) | [21](search/coverage.md) | 139 | 8 | 7 | [待办](search/todo.md) |
| [segmentation](segmentation/report.md) | [75](segmentation/coverage.md) | 591 | 20 | 6 | [待办](segmentation/todo.md) |
| [simulation](simulation/report.md) | [12](simulation/coverage.md) | 112 | 6 | 0 | [待办](simulation/todo.md) |
| [stereo](stereo/report.md) | [11](stereo/coverage.md) | 85 | 13 | 1 | [待办](stereo/todo.md) |
| [surface](surface/report.md) | [105](surface/coverage.md) | 791 | 19 | 12 | [待办](surface/todo.md) |
| [tracking](tracking/report.md) | [30](tracking/coverage.md) | 362 | 16 | 0 | [待办](tracking/todo.md) |
| [visualization](visualization/report.md) | [58](visualization/coverage.md) | 784 | 24 | 9 | [待办](visualization/todo.md) |
| 合计 | 1267 | 11840 | 606 | 157 | — |

共 763 个候选。一个候选可以涉及多个函数定义，例如同一计算的普通实现和向量实现。

推荐项涉及 798 个函数定义，暂缓项涉及 169 个，其余 10873 个不做优化。各模块的分类明细见模块总览。

## 版本与范围

目标为 RV64 Linux 单核 RVV 1.0。依据 [PCL 24cd10c25](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/CMakeLists.txt) 的库目标与源码目录检查 22 个模块，包含头文件库、可选驱动和主机端模拟代码。

保留显式默认成员、自有宏、特化和有独立函数体的条件分支，排除生成文件、固定停用代码、第三方主体、设备专属实现、构建占位、应用辅助库、工具、文档、基准、测试和示例。

自有宏包括 60 处注册产生的 960 个运算符、338 个点字段访问器及 16 个 PLY 名称访问器。

## 验证边界

- 对照相同输入、点型、索引宽度和优化选项下的普通实现，允许编译器自动向量化，OpenMP 限定一个线程。
- SSE 和 AVX 只作算法参考。初筛时未确认目标平台能否自动把数学调用转为向量计算。普通对照保留原数学函数、精度、求和次序和非有限值行为。
- 开始或恢复优化时，沿实际调用重新核对可用的向量数学实现。缺少关键函数时指出哪些方案受影响，已有合适实现时单独比较复用效果。按调用方要求验证精度和最终输出，见[梯度幅值与方向的对照](2d/analysis/edge.md#怎样比较幅值计算和方向计算)。
- 按实际向量长度检查合法空输入、短批、整批和余项，逐项对照等号、并列、重复下标、输出顺序和回退。
- 检查别名、回调与并发写入，计时包括分流、重排、分配、搜索、后端和写回。
- 本稿给出静态立项依据，未重新构建或测量，待办中的进度仅适用于所列验证范围。
