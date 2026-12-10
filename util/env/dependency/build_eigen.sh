#!/usr/bin/env bash
# 用途：从已有 Eigen 源码安装纯头文件及 CMake/pkg-config 包。
# 输入：已有源码、全新构建/安装目录和交叉工具链前缀。
# 输出：build-dir 中的 CMake 文件，install-dir 中的 include/eigen3 与 share 包配置。
# 运行：bash util/env/dependency/build_eigen.sh --help
# 文件说明：doc/mirror/util/env/dependency/build_eigen.sh.md
set -euo pipefail

# 第一步：从入口位置寻找公共实现；用户传入的相对路径仍以调用目录为准。
script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
project_root=$(cd -- "$script_dir/../../.." && pwd)
source "$project_root/util/env/common.sh"
package=eigen
script_name=build_eigen.sh
source_markers=(CMakeLists.txt Eigen/Core Eigen/Version cmake/Eigen3Config.cmake.in)
extra_options=()
extra_help=
wb_init "$@"

# 第二步：安装头文件与包配置，显式关闭 BLAS/LAPACK、演示和测试。
# 包位置用带类型的绝对路径固定，避免未指定类型的相对 -D 值被 CACHE PATH 展开到调用目录。
# 上游会把这些路径转为相对于安装前缀的位置，后续 PCL 使用 Eigen3_DIR 选择本次安装。
cmake_options+=(
  -DBUILD_TESTING=OFF
  -DEIGEN_BUILD_TESTING=OFF
  -DEIGEN_BUILD_BLAS=OFF
  -DEIGEN_BUILD_LAPACK=OFF
  -DEIGEN_BUILD_DOC=OFF
  -DEIGEN_BUILD_DEMOS=OFF
  -DEIGEN_BUILD_CMAKE_PACKAGE=ON
  -DEIGEN_BUILD_PKGCONFIG=ON
  "-DINCLUDE_INSTALL_DIR:PATH=$install_dir/include/eigen3"
  "-DCMAKEPACKAGE_INSTALL_DIR:PATH=$install_dir/share/eigen3/cmake"
  "-DPKGCONFIG_INSTALL_DIR:PATH=$install_dir/share/pkgconfig"
)

# 第三步：由公共实现执行配置、构建、安装三个阶段，并统一预览和中断处理。
# Eigen3::Eigen 提供包含目录；RVV 宏由 PCL/应用的实际编译命令设置。
wb_cmake "$source_dir"
wb_finish
