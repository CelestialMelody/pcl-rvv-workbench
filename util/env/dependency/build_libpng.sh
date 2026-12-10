#!/usr/bin/env bash
# 用途：从已有 libpng 源码交叉构建共享库，安装到新目录。
# 输入：源码、构建、安装目录、交叉工具链前缀，以及新 zlib 安装目录。
# 输出：构建目录中的干净源码副本/配置头/共享库，安装目录中的头文件/库/包配置。
# 运行：bash util/env/dependency/build_libpng.sh --source-dir DIR --build-dir DIR --install-dir DIR --cross-prefix PREFIX --zlib-dir DIR
# 文件说明：doc/mirror/util/env/dependency/build_libpng.sh.md
set -euo pipefail

# 第一步：复用公共参数与交叉配置，明确 zlib 是本入口唯一的外部库输入。
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
source "$project_root/util/env/common.sh"
package=libpng
script_name=build_libpng.sh
source_markers=(CMakeLists.txt png.h pngpriv.h scripts/pnglibconf.dfa scripts/pnglibconf.h.prebuilt)
extra_options=(zlib-dir)
extra_help='Required dependency: --zlib-dir DIR (new zlib install with headers, libz.so and zlib.pc)'
wb_init "$@"

# 第二步：仅构建共享库；上游专用 RVV 实现保持关闭，公共 ISA 仍允许编译器自动向量化。
wb_zlib
command -v awk >/dev/null || wb_input_error 'tool not found: awk'
cmake_options+=(
  -DPNG_SHARED=ON -DPNG_STATIC=OFF -DPNG_TESTS=OFF -DPNG_TOOLS=OFF
  -DPNG_RISCV_RVV=off
)

# 第三步：引号 include 会先找到源码旁的旧 pnglibconf.h，须在副本中排除它。
# 删除规则只作用于复制过程；原始源码、旧配置与旧产物均保留。
wb_stage_source \
  --exclude=./.git --exclude=./build --exclude=./.libs --exclude=./.deps \
  --exclude=./Makefile --exclude=./config.h --exclude=./pnglibconf.h \
  '--exclude=*.o' '--exclude=*.lo' '--exclude=*.a' '--exclude=*.so*'
selected_source="$build_dir/source"
# 新配置头由本机 awk 和交叉编译器预处理生成，不运行目标架构程序。
wb_cmake "$selected_source"
wb_finish
