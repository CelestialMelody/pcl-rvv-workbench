# RVV 计数成员声明

计数成员保留原签名，并增加内核模板声明。点型匹配时才会实例化内核。内核以空的 `std::optional` 表示整次调用需要普通路径。

[公开头补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v4/sac_model_normal_plane.h.patch) · [计数教程](../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#在公开入口分流)
