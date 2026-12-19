# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`visualization::ImageViewer::convertRGBCloudToUChar`](analysis/image.md#visualizationimageviewerconvertrgbcloudtouchar) | 可独立检查成批提取 RGB 或亮度并窄化 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`visualization::PCLVisualizer::convertPointCloudToVTKPolyData`](analysis/vtk.md#visualizationpclvisualizerconvertpointcloudtovtkpolydata) | 可独立检查批量筛选有效坐标并压紧 XYZ 三元组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`visualization::PointCloudColorHandlerRGBField<PointT>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerrgbfieldpointtgetcolor) | 可独立检查成批抽取 RGB 或 RGBA 并交错输出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`visualization::PointCloudColorHandlerHSVField<PointT>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerhsvfieldpointtgetcolor) | 可独立检查成批量判断色相扇区并换算 RGB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`visualization::PointCloudColorHandlerRGBAField<PointT>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerrgbafieldpointtgetcolor) | 可独立检查成批抽取 RGB 或 RGBA 并交错输出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`visualization::PointCloudColorHandlerLabelField<PointT>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerlabelfieldpointtgetcolor) | 可独立检查按标签批量查颜色并写入 RGB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`visualization::PointCloudColorHandlerGenericField::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlergenericfieldgetcolor) | 可独立检查批量抽取标量并压缩有效输出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`visualization::PointCloudGeometryHandlerXYZ::getGeometry`](analysis/vtk.md#visualizationpointcloudgeometryhandlerxyzgetgeometry) | 可独立检查批量筛选有效坐标并压紧 XYZ 三元组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`visualization::FloatImageUtils::getVisualImage(const float*)`](analysis/image.md#visualizationfloatimageutilsgetvisualimageconst-float) | 可独立检查并行求自动范围并映射浮点像素 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`visualization::FloatImageUtils::getVisualImage(const unsigned short*)`](analysis/image.md#visualizationfloatimageutilsgetvisualimageconst-unsigned-short) | 可独立检查并行求自动范围并映射浮点像素 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`visualization::ImageViewer::convertIntensityCloudToUChar`](analysis/image.md#visualizationimageviewerconvertintensitycloudtouchar) | 可独立检查成批提取 RGB 或亮度并窄化 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`visualization::ImageViewer::convertIntensityCloud8uToUChar`](analysis/image.md#visualizationimageviewerconvertintensitycloud8utouchar) | 可独立检查成批提取 RGB 或亮度并窄化 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`visualization::PCLVisualizer::updateCells`](analysis/vtk.md#visualizationpclvisualizerupdatecells) | 可独立检查批量生成连续编号的单点连接记录 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`visualization::PointCloudColorHandlerRGBField<pcl::PCLPointCloud2>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerrgbfieldpclpclpointcloud2getcolor) | 可独立检查成批抽取 RGB 或 RGBA 并交错输出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`visualization::PointCloudColorHandlerHSVField<pcl::PCLPointCloud2>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerhsvfieldpclpclpointcloud2getcolor) | 可独立检查成批量判断色相扇区并换算 RGB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`visualization::PointCloudColorHandlerRGBAField<pcl::PCLPointCloud2>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerrgbafieldpclpclpointcloud2getcolor) | 可独立检查成批抽取 RGB 或 RGBA 并交错输出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`visualization::PointCloudColorHandlerLabelField<pcl::PCLPointCloud2>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerlabelfieldpclpclpointcloud2getcolor) | 可独立检查按标签批量查颜色并写入 RGB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`visualization::PointCloudColorHandlerCustom::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlercustomgetcolor) | 可独立检查把固定三通道值批量交织到颜色数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`visualization::PointCloudColorHandlerRandom::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerrandomgetcolor) | 可独立检查把固定三通道值批量交织到颜色数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 20 | [`visualization::FloatImageUtils::getVisualAngleImage`](analysis/image.md#visualizationfloatimageutilsgetvisualangleimage) | 可独立检查跨像素按角度分段计算颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`visualization::FloatImageUtils::getVisualHalfAngleImage`](analysis/image.md#visualizationfloatimageutilsgetvisualhalfangleimage) | 可独立检查跨像素按角度分段计算颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`visualization::PCLPlotter::computeHistogram`](analysis/plot.md#visualizationpclplottercomputehistogram) | 可独立检查并行求有限极值、生成箱中心并量化样本 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 23 | [`visualization::PointCloudColorHandlerCustom<pcl::PCLPointCloud2>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlercustompclpclpointcloud2getcolor) | 可独立检查把固定三通道值批量交织到颜色数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 24 | [`visualization::PointCloudColorHandlerRandom<pcl::PCLPointCloud2>::getColor`](analysis/vtk.md#visualizationpointcloudcolorhandlerrandompclpclpointcloud2getcolor) | 可独立检查把固定三通道值批量交织到颜色数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
