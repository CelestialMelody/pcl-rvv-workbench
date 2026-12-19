# V1 法线平面选点实现

沿用原向量系数和从 d 开始的三次融合乘加。调用公共函数 `pcl::getAcuteAngle3DRVV_f32m2` 求锐角，再用同一个掩码分别压缩下标和残差。即便整批命中也执行压缩。点云和法线云按各自布局选读法，曲率单独读取。保留当前入口的参数保护、别名回退与非有限点积处理。

[源补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v1/sac_model_normal_plane.hpp.patch) · [版本说明](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md)
