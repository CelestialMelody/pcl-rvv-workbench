# 组织点云测试数据

`make_cloud(7,5)` 创建 35 点的 `PointXYZI`。点序通过不同坐标和强度编码，标头和位姿字段也设为确定值。第一个点 `(-2,3,0.5)` 经过绕 z 轴旋转和平移，期望为 `(3.25,0.5,3.5)`。

`expect_xyz` 直接使用换轴和平移公式。全部坐标可由二进制浮点精确表示，逐项要求相等。`expect_metadata` 检查输出组织结构、密度及元数据。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/test/include/transform_cloud.hpp) · [单项测试](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
