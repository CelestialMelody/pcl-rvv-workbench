# 在同一计数循环中读法线

`countWithinDistanceRVV()` 在编译期检查三项法线字段的注册偏移。相邻时用一条分段索引加载，有间隔时分别按字段读取。两种布局使用同一份循环和接受标量平面方向的锐角函数。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v3/sac_model_normal_plane.hpp.patch) · [补丁入口](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/README.md)
