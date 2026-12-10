#!/usr/bin/env bash
# 用途：从已有 FLANN 源码交叉构建 C/C++ 共享库，安装到新目录。
# 输入：源码、构建、安装目录、交叉工具链前缀，以及新 LZ4 安装目录。
# 输出：构建目录中的源码副本/缓存/共享库，安装目录中的头文件/库/包配置。
# 运行：bash util/env/dependency/build_flann.sh --source-dir DIR --build-dir DIR --install-dir DIR --cross-prefix PREFIX --lz4-dir DIR
# 文件说明：doc/mirror/util/env/dependency/build_flann.sh.md
set -euo pipefail

# 第一步：定位工作台公共实现；源码与安装路径仍由调用参数给出。
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
source "$project_root/util/env/common.sh"
package=FLANN
script_name=build_flann.sh
source_markers=(CMakeLists.txt src/cpp/flann/flann.hpp src/cpp/flann/config.h.in cmake/flann_utils.cmake)
extra_options=(lz4-dir)
extra_help='Required dependency: --lz4-dir DIR (new LZ4 install with headers, liblz4.so and liblz4.pc)'
wb_init "$@"

# 第二步：同时固定 pkg-config 元数据与它解析后的库，避免拾取旧安装或宿主 LZ4。
wb_need_prefix lz4_dir include/lz4.h lib/liblz4.so lib/pkgconfig/liblz4.pc
command -v pkg-config >/dev/null || wb_input_error 'tool not found: pkg-config'
command -v patch >/dev/null || wb_input_error 'tool not found: patch'
flann_patch="$project_root/util/env/dependency/patch/flann-radius-search-and-pkgconfig.patch"
[[ -f "$flann_patch" ]] || wb_input_error "patch not found: $flann_patch"
cmake_options+=(
  -DCMAKE_BUILD_STATIC_LIBS=OFF
  -DBUILD_C_BINDINGS=ON -DBUILD_PYTHON_BINDINGS=OFF -DBUILD_MATLAB_BINDINGS=OFF
  -DBUILD_CUDA_LIB=OFF -DBUILD_EXAMPLES=OFF -DBUILD_TESTS=OFF -DBUILD_DOC=OFF
  -DUSE_MPI=OFF -DUSE_OPENMP=OFF
  -DCMAKE_DISABLE_FIND_PACKAGE_HDF5=TRUE
  -DCMAKE_POLICY_DEFAULT_CMP0135=NEW
  -DPKG_CONFIG_USE_CMAKE_PREFIX_PATH=FALSE
  "-Dpkgcfg_lib_LZ4_lz4:FILEPATH=$lz4_dir/lib/liblz4.so"
)

# 第三步：上游 configure_file 会写 src/cpp/flann/config.h，因此只配置工作副本。
# 旧缓存和旧生成头不进入副本；原始源码不因配置或安装而改变。
wb_stage_source --exclude=./.git --exclude=./build --exclude=./src/cpp/flann/config.h
selected_source="$build_dir/source"
# 修正旧版 double 半径查询的虚函数签名及 .pc 列表分隔，只作用于本次工作副本。
# 不用 -Wno-overloaded-virtual 掩盖接口缺陷；补丁不匹配时停止，保留现场检查。
run_command patch patch --batch --forward --fuzz=0 -p1 -d "$selected_source" -i "$flann_patch"
wb_cmake "$selected_source"
wb_finish
