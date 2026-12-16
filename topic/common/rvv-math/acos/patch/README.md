# 反余弦与锐角的 PCL 版本补丁

反余弦与锐角补丁从接入前的 PCL 生成完整数学头、原生测试和两份 CMake 清单的对应改动。数学头包含双向量和共享标量方向两种锐角重载。两种重载都检查非有限点积。[PCL 验证命令](../doc/run-command.md#验证-pcl-数学头)

- `TOPIC_VERSION=v1` 在构建副本中应用本目录的四份补丁。可以从接入前基线生成，也可以用已包含完整实现的当前 PCL 复验。
- `TOPIC_VERSION=pcl` 直接编译所选 PCL 源码中的数学头和测试。
- 工作台拟合与计时使用本主题的 `src/acos.cpp`。

## 数学头与原生用例

- `rvv_math.hpp` 提供反余弦与锐角函数，锐角保留非有限点积的结果。[数学头补丁](v1/rvv_math.hpp.patch)
- `common/CMakeLists.txt` 登记数学头，随 common 安装。[安装清单补丁](v1/common-CMakeLists.txt.patch)
- `test_rvv_math.cpp` 提供三项原生用例，覆盖反余弦端点与向量长度、单位方向的锐角，以及两种重载的非有限点积。[用例补丁](v1/test_rvv_math.cpp.patch)
- `test/common/CMakeLists.txt` 将用例纳入 `test_common`。[测试清单补丁](v1/test-common-CMakeLists.txt.patch)

从接入前的固定源码生成数学函数后，使用 PCL 原生测试复验。已接入源码用 `verify-pcl TOPIC_VERSION=pcl` 直接编译，复验安装头时按所选源码配置和构建 common。[编译与加载来源检查](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查)
