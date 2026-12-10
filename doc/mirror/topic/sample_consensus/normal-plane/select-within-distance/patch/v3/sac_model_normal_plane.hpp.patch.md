# 向量选点与局部修正

实现头在调用内一次准备输出空间。常规点的单位法线直接参与锐角计算，与几何点距和曲率合成混合距离。常规内点和待修正项按同一掩码压缩，后者用 NaN 标记。普通循环只重算标记项，按原顺序合并两种结果，最后收缩两份输出。

[补丁入口](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md) · [源码教程](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md)
