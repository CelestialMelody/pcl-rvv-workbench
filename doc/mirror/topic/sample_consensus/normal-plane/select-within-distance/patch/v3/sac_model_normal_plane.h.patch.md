# 选点成员声明

公开头为 RVV 选点及普通距离判断声明私有成员。普通成员在确认内点后调用写回回调，使普通入口和向量中的待修正项可以复用同一判断。公开的选点接口保持原签名。

[补丁入口](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md) · [写回回调说明](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#让比较决定掩码)
