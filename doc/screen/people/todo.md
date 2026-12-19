# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`people::GroundBasedPeopleDetectionApp::extractRGBFromPointCloud`](analysis/classifier.md#peoplegroundbasedpeopledetectionappextractrgbfrompointcloud) | 可独立检查分批拆出 RGB 或分块转置翻转图像 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`people::GroundBasedPeopleDetectionApp::swapDimensions`](analysis/classifier.md#peoplegroundbasedpeopledetectionappswapdimensions) | 可独立检查分批拆出 RGB 或分块转置翻转图像 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`people::PersonClassifier::resize`](analysis/classifier.md#peoplepersonclassifierresize) | 可独立检查同时插值多列 RGB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`people::PersonClassifier::evaluate`](analysis/classifier.md#peoplepersonclassifierevaluate) | 可独立检查并行拆分归一通道并归约分类器点积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`people::HOG::gradMag`](analysis/hog.md#peoplehoggradmag) | 可独立检查同批挑选最强通道并计算幅度和方向表下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`people::HOG::normalization`](analysis/hog.md#peoplehognormalization) | 可独立检查对方向箱累计能量并计算邻块归一与裁剪 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`people::HOG::grad1`](analysis/hog.md#peoplehoggrad1) | 可独立检查同步计算一列的水平与垂直差分 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`people::HOG::gradQuantize`](analysis/hog.md#peoplehoggradquantize) | 可独立检查成批量化方向并分配相邻两箱权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`people::PersonCluster::init`](analysis/classifier.md#peoplepersonclusterinit) | 可独立检查对簇内点批量求界或计算离地高度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`people::HOG::compute`](analysis/hog.md#peoplehogcompute) | 可独立检查批量抽取内部单元并按描述子次序重排 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
