# 声明法线平面 RVV 计数入口

补丁在 `sac_model_normal_plane.h` 的保护区声明 `countWithinDistanceRVV()`，由实现头在 `__RVV10__` 分支调用。外部调用方仍使用公开的 `countWithinDistance()`。[公开头补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v1/sac_model_normal_plane.h.patch) · [实现头补丁](sac_model_normal_plane.hpp.patch.md)
