#!/usr/bin/env bash
# 用途：从已有 PCL 源码交叉构建一套无图形界面的 RVV 共享支撑库。
# 输入：源码、新构建/安装目录、交叉工具链前缀和依赖安装总目录。
# 输出：构建目录中的源码副本/缓存/目标文件，以及安装目录中的 PCL 库、头和包配置。
# 使用：使用者按 doc/env/pcl/rvv.md 直接调用；不下载、修改生产源码或删除旧输出。
# 文件说明：doc/mirror/util/env/pcl/build_rvv.sh.md
set -euo pipefail
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
source "$project_root/util/env/common.sh"

package=pcl-riscv
script_name=build_rvv.sh
source_markers=(CMakeLists.txt cmake/pcl_find_boost.cmake common/include/pcl/point_types.h
  features/include/pcl/features/impl/fpfh.hpp recognition/src/dotmod.cpp)
extra_options=(dependency-dir)
extra_help='Required: --dependency-dir DIR (installed eigen/boost/flann/lz4/libpng/zlib prefixes).
Builds one RVV support installation with OpenMP; tests, tools, GUI and sensors are disabled.
Copies source to BUILD_DIR/source and applies only the RANSAC OpenMP directive patch.
The input source remains unchanged; the patch requires OpenMP 5.1 or newer.'
wb_init "$@"

# 第一步：依赖总目录只组织各安装前缀；逐个检查配置文件与共享库后才交给 CMake。
# HDF5/GTest 不属于这组 PCL 模块的必需依赖，不因其缺失拒绝配置。
[[ -n "$dependency_dir" ]] || wb_input_error 'missing --dependency-dir'
dependency_dir=$(realpath -m -- "$dependency_dir")
[[ -d "$dependency_dir" ]] || wb_input_error "dependency directory not found: $dependency_dir"
eigen_dir="$dependency_dir/eigen"
boost_dir="$dependency_dir/boost"
flann_dir="$dependency_dir/flann"
lz4_dir="$dependency_dir/lz4"
png_dir="$dependency_dir/libpng"
zlib_dir="$dependency_dir/zlib"
wb_need_prefix eigen_dir include/eigen3/Eigen/Core \
  include/eigen3/Eigen/src/Core/util/ConfigureVectorization.h share/eigen3/cmake/Eigen3Config.cmake
wb_need_prefix boost_dir include/boost/version.hpp lib/cmake/Boost-1.88.0/BoostConfig.cmake \
  lib/libboost_system.so lib/libboost_iostreams.so lib/libboost_filesystem.so lib/libboost_serialization.so
wb_need_prefix flann_dir include/flann/flann.hpp lib/libflann_cpp.so \
  lib/cmake/flann/flann-config.cmake lib/cmake/flann/flann-targets.cmake
wb_need_prefix lz4_dir include/lz4.h lib/liblz4.so lib/pkgconfig/liblz4.pc
wb_need_prefix png_dir include/png.h lib/libpng16.so lib/cmake/PNG/PNGConfig.cmake
wb_zlib
command -v patch >/dev/null || wb_input_error 'tool not found: patch'
ransac_patch="$project_root/util/env/pcl/patch/ransac-master-to-masked.patch"
[[ -f "$ransac_patch" ]] || wb_input_error "patch not found: $ransac_patch"

# 第二步：固定 ISA、Eigen 向量后端与显式 PCL RVV 宏，使用编译器默认告警级别。
# 自定义 CXX_FLAGS 时 PCL 不会自动追加 Wall/Wextra，本入口也不额外添加。
# LZ4 头经 FLANN 头被包含；发现用的 prefix 不能代替真正编译参数中的 -I。
c_flags+=' -fno-strict-aliasing'
cxx_flags="$c_flags -mrvv-vector-bits=zvl -DEIGEN_RISCV64_USE_RVV10 -DEIGEN_RISCV64_DEFAULT_LMUL=2 -D__RVV10__"
cxx_flags+=" -I\"$lz4_dir/include\""
cmake_options+=(
  -DLIB_INSTALL_DIR=lib -DPCL_SHARED_LIBS=ON -DPCL_FLANN_REQUIRED_TYPE=SHARED
  -DPCL_ONLY_CORE_POINT_TYPES=ON -DPCL_NO_PRECOMPILE=OFF
  -DPCL_ENABLE_SSE=OFF -DPCL_ENABLE_AVX=OFF -DPCL_ENABLE_MARCHNATIVE=OFF
  -DPCL_WARNINGS_ARE_ERRORS=OFF -DPCL_PREFER_BOOST_FILESYSTEM=OFF
  -DWITH_OPENMP=ON -DCMAKE_REQUIRE_FIND_PACKAGE_OpenMP=ON
  "-DEigen3_DIR=$eigen_dir/share/eigen3/cmake"
  "-DBoost_DIR=$boost_dir/lib/cmake/Boost-1.88.0" "-DBoost_ROOT=$boost_dir"
  -DBoost_USE_STATIC_LIBS=OFF
  "-Dflann_DIR=$flann_dir/lib/cmake/flann"
  "-DPNG_ROOT=$png_dir"
  "-DPNG_PNG_INCLUDE_DIR=$png_dir/include" "-DPNG_LIBRARY=$png_dir/lib/libpng16.so"
  "-DPNG_LIBRARY_RELEASE=$png_dir/lib/libpng16.so" "-DPNG_LIBRARY_DEBUG=$png_dir/lib/libpng16.so"
  -DCMAKE_REQUIRE_FIND_PACKAGE_FLANN=ON -DCMAKE_REQUIRE_FIND_PACKAGE_PNG=ON
  -DCMAKE_REQUIRE_FIND_PACKAGE_ZLIB=ON -DCMAKE_POLICY_DEFAULT_CMP0144=NEW)

# 第三步：显式列出共享安装的模块，避免缺少可选依赖时悄悄改变安装范围。
# 2d、geometry 为头文件接口库，其余模块生成共享库；不启用上游测试或应用。
for module in common kdtree octree search sample_consensus filters 2d geometry io \
  features keypoints registration segmentation surface recognition ml tracking stereo outofcore; do
  cmake_options+=("-DBUILD_${module}=ON")
done
for module in visualization people simulation apps examples benchmarks tools global_tests; do
  cmake_options+=("-DBUILD_${module}=OFF")
done
cmake_options+=(-DBUILD_GPU=OFF -DBUILD_CUDA=OFF -DBUILD_surface_on_nurbs=OFF -DWITH_DOCS=OFF
  -DWITH_PNG=ON -DWITH_QT=NO -DWITH_SYSTEM_CJSON=OFF
  -DCMAKE_DISABLE_FIND_PACKAGE_nanoflann=ON)
for feature in CUDA VTK OPENGL GLEW LIBUSB PCAP QHULL \
  OPENNI OPENNI2 ENSENSO DAVIDSDK DSSDK RSSDK RSSDK2; do
  cmake_options+=("-DWITH_${feature}=OFF")
done

# 第四步：只对构建副本应用已采纳的 RANSAC 指令改名，不改原始仓库。
wb_stage_source --exclude=./.git --exclude=./build
selected_source="$build_dir/source"
run_command patch patch --batch --forward --fuzz=0 -p1 -d "$selected_source" -i "$ransac_patch"

# 第五步：公共层限制依赖查找到已检查的前缀和目标 sysroot，配置、构建与安装副本。
# 这里只建立一套 RVV 支撑安装；以后局部比较仍须自行编入两侧被测实现并核对符号来源。
wb_cmake "$selected_source"
wb_finish
