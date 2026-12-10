#!/usr/bin/env bash
# 用途：从已有 GoogleTest 源码交叉构建 gtest/gmock 共享库，安装到新目录。
# 输入：已有源码、全新的构建与安装目录，以及交叉工具链前缀。
# 输出：构建目录中的缓存/共享库，安装目录中的头文件/库/GTest 包配置。
# 运行：bash util/env/dependency/build_gtest.sh --source-dir DIR --build-dir DIR --install-dir DIR --cross-prefix PREFIX
# 文件说明：doc/mirror/util/env/dependency/build_gtest.sh.md
set -euo pipefail

# 第一步：声明本入口的公共参数和源码标记，复用 C++17 交叉配置。
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
source "$project_root/util/env/common.sh"
package=GoogleTest
script_name=build_gtest.sh
source_markers=(CMakeLists.txt googletest/CMakeLists.txt googletest/include/gtest/gtest.h googlemock/CMakeLists.txt)
extra_options=()
extra_help='No additional third-party library prefix is required.'
wb_init "$@"

# 第二步：安装测试框架与 mock 框架，关闭它们自己的测试/样例及可选 Abseil 依赖。
# 保留 pthread 支持，由交叉配置下的 Threads 模块检查目标系统线程接口。
cmake_options+=(
  -DBUILD_SHARED_LIBS=ON -DBUILD_GMOCK=ON -DINSTALL_GTEST=ON
  -DGTEST_HAS_ABSL=OFF -Dgtest_build_tests=OFF -Dgtest_build_samples=OFF
  -Dgmock_build_tests=OFF -Dgtest_disable_pthreads=OFF
)

# 第三步：上游生成配置留在 binary 目录，直接读取原始源码即可。
selected_source=$source_dir
wb_cmake "$selected_source"
wb_finish
