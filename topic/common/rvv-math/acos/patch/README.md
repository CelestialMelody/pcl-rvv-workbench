# 反余弦与锐角的 PCL 版本补丁

V1 从 PCL 加入 RVV 反余弦前的版本出发，含现行数学头及配套原生测试。`make verify-pcl` 从这组补丁构建两项 PCL 测试。工作台拟合对照仍由自己的 `src/acos.cpp` 提供。[PCL 验证命令](../doc/run-command.md#验证-pcl-数学头)

## 数学头与原生用例

- `rvv_math.hpp` 提供反余弦与锐角函数，锐角保留非有限点积的结果。[数学头补丁](v1/rvv_math.hpp.patch)
- `common/CMakeLists.txt` 登记数学头，随 common 安装。[安装清单补丁](v1/common-CMakeLists.txt.patch)
- `test_rvv_math.cpp` 添加两项 PCL 原生用例。[用例补丁](v1/test_rvv_math.cpp.patch)
- `test/common/CMakeLists.txt` 将用例纳入 `test_common`。[测试清单补丁](v1/test-common-CMakeLists.txt.patch)

从固定 V0 生成候选后，使用 PCL 原生测试复验。已接入源码用 `verify-pcl TOPIC_VERSION=pcl` 直接编译，复验安装头时按所选源码配置和构建 common。[编译与加载来源检查](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查)
