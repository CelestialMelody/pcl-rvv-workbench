# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`DisparityMapConverter::compute`](analysis/disparity.md#disparitymapconvertercompute) | 可独立检查批量将视差还原为坐标和可选纹理 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`doStereoRatioFilter`](analysis/matching.md#dostereoratiofilter) | 可独立检查分别归约最佳视差邻域两旁的最小代价 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`AdaptiveCostSOStereoMatching::compute_impl`](analysis/matching.md#adaptivecostsostereomatchingcompute_impl) | 可独立检查按视差并行形成自适应代价、前后向转移与极值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`BlockBasedStereoMatching::compute_impl`](analysis/matching.md#blockbasedstereomatchingcompute_impl) | 可独立检查沿视差批算绝对差、滑窗增减和最小值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`StereoMatching::getVisualMap`](analysis/disparity.md#stereomatchinggetvisualmap) | 可独立检查按视差符号与比例生成可视颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`StereoMatching::leftRightCheck`](analysis/disparity.md#stereomatchingleftrightcheck) | 可独立检查批量计算回查位置并判定左右差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`StereoMatching::getPointCloud(PointXYZRGB, texture)`](analysis/disparity.md#stereomatchinggetpointcloudpointxyzrgb-texture) | 可独立检查批量将视差还原为坐标和可选纹理 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`StereoMatching::getPointCloud(PointXYZ)`](analysis/disparity.md#stereomatchinggetpointcloudpointxyz) | 可独立检查批量将视差还原为坐标和可选纹理 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`GrayStereoMatching::preProcessing`](analysis/matching.md#graystereomatchingpreprocessing) | 可独立检查跨列更新竖向窗口和并批量限幅 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`GrayStereoMatching::imgFlip`](analysis/matching.md#graystereomatchingimgflip) | 可独立检查反向读取行内像素并批量写回 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`GrayStereoMatching::compute(PointCloud<RGB>& ref, PointCloud<RGB>& trg)`](analysis/matching.md#graystereomatchingcomputepointcloudrgb-ref-pointcloudrgb-trg) | 可独立检查批量拆色并求左右图灰度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`](analysis/matching.md#graystereomatchingcomputeunsigned-char-ref_img-unsigned-char-trg_img-int-width-int-height) | 可独立检查反转回配结果并条件更新正视差偏移 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`DigitalElevationMapBuilder::compute`](analysis/disparity.md#digitalelevationmapbuildercompute) | 可独立检查批量筛选视差并计算网格位置 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
