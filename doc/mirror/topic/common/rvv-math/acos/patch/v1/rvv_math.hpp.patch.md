# PCL 反余弦与锐角实现

提供 PCL 原生 RVV 数学函数。双向量与共享标量方向两种锐角重载共用反余弦多项式，锐角的非有限点积继续产生 NaN。[补丁源文件](../../../../../../../../topic/common/rvv-math/acos/patch/v1/rvv_math.hpp.patch) · [构建入口](../../Makefile.md)

从[固定起点](../../../../../../../../topic/common/rvv-math/acos/patch/README.md#重放起点)只重放反余弦和锐角部分，保留 atan2、exp 与 log。创建共享文件和 CMake 登记不在此增量内。
