# 法线平面计数的版本补丁

默认补丁以已接入 RVV 计数的 PCL 为起点。Make 为 RVV 模式在 `pcl-overlay/` 中准备法线平面实现和共用数学头。复验已接入的源码时选 `COUNT_VERSION=pcl`。[源码选择](../doc/run-command.md#选择计数版本) · [补丁工作流程](../../../../../doc/workflow/pcl-patch.md)

## 计数内核与基类点距

- `sac_model_normal_plane.h` 声明计数使用的内核模板，原入口继续通过同一个 RVV 成员分流。[公开头补丁](v4/sac_model_normal_plane.h.patch)
- `impl/sac_model_normal_plane.hpp` 先在编译期筛选点型，进入内核后按整次调用的条件提前退出。通过后用一个向量循环读取点和法线、比较残差并累加。[法线平面实现头补丁](v4/sac_model_normal_plane.hpp.patch)
- `impl/rvv_math.hpp` 增加向量对标量方向的锐角重载。它直接使用三个平面系数，用掩码限定有限点积的截断范围，并复用同一多项式。[公共数学头补丁](v4/rvv_math.hpp.patch)

## 历史补丁构建

- `COUNT_VERSION=v0` 只构建普通计数。
- `COUNT_VERSION=v1` 使用 `patch/v1/` 中的三个文件。起点为字段组检查及数学修正已接入、RVV 计数尚未接入的 PCL 源码。也可指定仅包含该组计数改动的源码，工作台先在副本中还原再应用该组补丁。[初次接入的公开头](v1/sac_model_normal_plane.h.patch) · [基类点距](v1/sac_model_plane.h.patch) · [计数实现](v1/sac_model_normal_plane.hpp.patch)
- `COUNT_VERSION=v2` 对应按调用规模选择加载的试验。[暂缓记录](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/deferred/size-based-normal-load.md)
- `COUNT_VERSION=v3` 对应整理入口和内核之前的单循环。
- `COUNT_VERSION=v4` 是默认增量补丁。起点为初次接入后的计数源码。已包含同组增量改动的源码可在副本中还原再复跑。[主题 Makefile](../Makefile)

字段组检查和锐角的 NaN 处理由 `PCL_SOURCE` 中的共用头提供。[点字段补丁](../../../../common/rvv-point-kernel/patch/README.md) · [数学补丁](../../../../common/rvv-math/acos/patch/README.md)
