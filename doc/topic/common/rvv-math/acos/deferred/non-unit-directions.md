# 哪些调用需要在求角前单位化

现有 `getAcuteAngle3DRVV_f32m2` 的两个重载都要求输入单位方向。是否增加处理一般方向的向量函数，取决于调用者提供的向量和需要的角度范围。

## 分别核对两个操作数

| 调用位置 | 实际输入 | 当前选择 |
| --- | --- | --- |
| [法线平面计数和选点](../../../../sample_consensus/normal-plane/select-within-distance/deferred/input-domain-recheck.md) | 已准备的单位点法线和单位平面法向 | 直接求锐角，非单位输入的兼容性单独复验 |
| [普通球计数](../../../../sample_consensus/sphere/count-within-distance/tutorial.md#普通路径) | 点和球心的坐标差 | 只比较平方距离，保留长度，不求角 |
| [法线球计数](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L140) | 点法线和从球心指向点的径向量 | 保留径向量长度用于距离项，求角时再取得单位方向 |
| [圆柱计数](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L251) | 点法线和从轴线指向点的径向量 | 轴线方向已经单位化，径向量长度仍是点到轴线的距离 |
| [LCCP 分割](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/segmentation/include/pcl/segmentation/impl/lccp_segmentation.hpp#L442) | 两法线的叉积和两质心之差 | 保留通用求角及原有角度单位，逐处核实是否允许折叠为锐角 |

[普通 `getAngle3D`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/common/include/pcl/common/impl/common.hpp#L47) 先对两个方向各取单位化副本，可以返回 0° 至 180° 的夹角或对应弧度。

当前 RVV 锐角助手对点积取绝对值，平行和反平行的方向都得到零锐角。[求角与传参](../tutorial.md#两个方向怎样传给锐角函数)

若任一输入的长度没有保证，保留通用求角，或在调用者完成必要的单位化后再用锐角助手。仅当调用者只需要锐角时，才可用后者替换原计算。

## 法线球的判定例子

取球心为原点、半径为 5、点为 `(3,0,4)`，点法线为 `(0,0,1)`。

1. 径向量长度为 5，点恰在球面上，几何误差为零。
2. 单位径向量为 `(0.6,0,0.8)`，与点法线的点积为 0.8。
3. 法线权重取 0.5，混合残差为 `0.5 × acos(0.8) ≈ 0.32175`，阈值为 0.1 时落选。
4. 若直接把未单位化的径向量传给单位方向助手，点积为 4，截到 1 后角度变成零，导致误选。

即使每条点法线都已单位化，这个问题仍会出现。径向量随候选球心变化，可复用本轮几何项算出的长度，不能预先对整片点云单位化来解决。

## 何时增加公共实现

- 先看实际调用能否复用已有长度或在上游一次准备方向，避免为已知单位输入增加逐点检查。
- 若多个入口都需要处理一般方向，比较调用者预处理、复用已算长度和公共向量求角三种方案，计入各自的完整调用成本。
- 验收时分别缩放两个非零向量，检查夹角是否保持，再核对平行、反平行、近共线、零向量、非有限值和长度平方上溢或下溢。
- 法线球需显式设置非零法线权重，分别检查计数、选点顺序与残差、全量距离。
- 几何项提前退出只适用于计数和选点。
- [现有 RANSAC 用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/test/sample_consensus/test_sample_consensus_quadric_models.cpp#L256)设置了点法线，沿用[默认零权重](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/sac_model.h#L666)，仅凭最后选中 27 个点无法验证角度贡献。
