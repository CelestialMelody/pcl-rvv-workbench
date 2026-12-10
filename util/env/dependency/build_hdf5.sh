#!/usr/bin/env bash
# 用途：从已有 HDF5 源码交叉构建 C/C++ 与高层接口共享库，安装到新目录。
# 输入：源码、构建、安装目录、交叉工具链前缀，以及新 zlib 安装目录。
# 输出：构建目录中的缓存/生成头/共享库，安装目录中的头文件/库/包配置。
# 运行：bash util/env/dependency/build_hdf5.sh --source-dir DIR --build-dir DIR --install-dir DIR --cross-prefix PREFIX --zlib-dir DIR
# 文件说明：doc/mirror/util/env/dependency/build_hdf5.sh.md
set -euo pipefail

# 第一步：复用公共参数、交叉配置和阶段输出，原始 HDF5 源码直接作为只读输入。
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
source "$project_root/util/env/common.sh"
package=HDF5
script_name=build_hdf5.sh
source_markers=(CMakeLists.txt CMakeBuildOptions.cmake CMakeFilters.cmake src/H5public.h)
extra_options=(zlib-dir)
extra_help='Required dependency: --zlib-dir DIR (new zlib install with headers, libz.so and zlib.pc)'
wb_init "$@"

# 第二步：启用 deflate 压缩，并把头文件和各配置的 zlib 库固定为同一新安装。
wb_zlib
# HDF5 会把全局链接标志原样嵌入 H5build_settings.c 的 C 字符串。
# zlib 已由绝对路径的导入目标提供，清掉额外带引号的 -L/rpath-link，避免破坏生成代码。
link_flags=
cmake_options+=(
  "-DCMAKE_BUILD_RPATH:STRING=$zlib_dir/lib"
  "-DCMAKE_INSTALL_RPATH:STRING=$zlib_dir/lib"
  -DBUILD_SHARED_LIBS=ON -DBUILD_STATIC_LIBS=OFF
  -DHDF5_BUILD_CPP_LIB=ON -DHDF5_BUILD_HL_LIB=ON
  -DHDF5_BUILD_TOOLS=OFF -DHDF5_BUILD_UTILS=OFF -DHDF5_BUILD_PARALLEL_TOOLS=OFF
  -DHDF5_BUILD_FORTRAN=OFF -DHDF5_BUILD_JAVA=OFF
  -DBUILD_TESTING=OFF -DHDF5_BUILD_EXAMPLES=OFF -DHDF5_BUILD_DOC=OFF
  -DHDF5_ENABLE_PARALLEL=OFF -DHDF5_ENABLE_PLUGIN_SUPPORT=OFF
  -DHDF5_ENABLE_ZLIB_SUPPORT=ON -DHDF5_ENABLE_SZIP_SUPPORT=OFF
  -DHDF5_ALLOW_EXTERNAL_SUPPORT=NO -DZLIB_USE_EXTERNAL=OFF
  -DHDF5_MODULE_MODE_ZLIB=ON -DHDF5_USE_ZLIB_STATIC=OFF
  -DHDF5_GENERATE_HEADERS=OFF
  -DHDF5_INSTALL_LIB_DIR=lib -DHDF5_INSTALL_CMAKE_DIR=lib/cmake/hdf5
)

# 第三步：关闭源码头重新生成和外部下载，配置生成物留在独立构建目录。
# 无模拟器的交叉转换探测使用上游默认值，不设置伪造的运行探测缓存。
selected_source=$source_dir
wb_cmake "$selected_source"
wb_finish
