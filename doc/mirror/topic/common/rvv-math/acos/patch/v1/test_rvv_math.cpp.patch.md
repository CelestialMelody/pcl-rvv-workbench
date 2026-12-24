# PCL 原生数学用例

按活动向量长度核对反余弦端点、尾部和三维锐角，使用普通数学函数作数值参照。第三项将有限值与 NaN、正负无穷混在同一批，检查两种锐角重载都保留有效结果并对非有限点积返回 NaN。[补丁源文件](../../../../../../../../topic/common/rvv-math/acos/patch/v1/test_rvv_math.cpp.patch) · [构建入口](../../Makefile.md)

从[固定起点](../../../../../../../../topic/common/rvv-math/acos/patch/README.md#重放起点)只重放反余弦和锐角部分，保留 atan2。创建共享文件和 CMake 登记不在此增量内。
