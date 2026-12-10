#!/usr/bin/env bash
# 用途：从已有 Boost 发行源码交叉构建并安装 PCL 所需共享库和完整头文件。
# 输入：源码、全新构建/安装目录、交叉工具链前缀、已安装 zlib 和宿主 g++。
# 输出：build-dir 中的宿主 b2、Jam 配置与目标产物；install-dir 中的 Boost 库和 CMake 包。
# 运行：bash util/env/dependency/build_boost.sh --help
# 文件说明：doc/mirror/util/env/dependency/build_boost.sh.md
set -euo pipefail

# 第一步：复用公共参数、路径和阶段处理，额外声明 Boost 需要的两个输入。
script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
project_root=$(cd -- "$script_dir/../../.." && pwd)
source "$project_root/util/env/common.sh"
package=boost
script_name=build_boost.sh
source_markers=(Jamroot boost-build.jam boost/version.hpp tools/build/src/engine/build.sh
  libs/headers/build/Jamfile tools/boost_install/boost-install.jam)
extra_options=(zlib-dir host-cxx)
extra_help=$'Boost options:\n  --zlib-dir DIR   Required installed target zlib prefix\n  --host-cxx CXX   Native Linux g++ for the build engine (default: g++)'
wb_init "$@"
wb_zlib

# 第二步：先验证附加工具和宿主编译器，再允许任何准备阶段写文件。
# 宿主 g++ 生成本机运行的 b2，RISC-V 交叉 g++ 生成目标库。
for tool in tar bash uname; do
  command -v "$tool" >/dev/null || wb_input_error "tool not found: $tool"
done
host_cxx=${host_cxx:-g++}
host_cxx=$(command -v "$host_cxx") || wb_input_error "host compiler not found: $host_cxx"
host_cxx=$(realpath -s -- "$host_cxx")
[[ -f "$host_cxx" && -x "$host_cxx" ]] || wb_input_error "host compiler is not executable: $host_cxx"

# Jam 会展开 $(...) 和 @(...)，b2 生成的 shell 命令也会解释 $ 与反引号。
# 这些字符及控制换行不作为路径支持；普通空格由下面的 Jam 引号保留。
for path in "$source_dir" "$build_dir" "$install_dir" "$zlib_dir" "$cxx" "$archiver" "$host_cxx"; do
  case "$path" in
    *$'\n'*|*$'\r'*|*'$'*|*'`'*|*'"'*|*'@('*)
      wb_input_error 'Boost paths cannot contain newlines, carriage returns, $, backticks, double quotes or @(' ;;
  esac
done
# 上游 engine/build.sh 把宿主命令保存为字符串后拆词，不能支持带空白的可执行文件路径。
[[ "$host_cxx" != *[[:space:]]* ]] || wb_input_error 'host compiler path cannot contain whitespace'
host_machine=$(uname -m)
host_target=$("$host_cxx" -fdiagnostics-color=never -dumpmachine) || wb_input_error 'cannot query host compiler target'
[[ "$host_target" == "$host_machine-"*linux* ]] ||
  wb_input_error "host compiler must target native Linux $host_machine; got $host_target"

# 第三步：生成 Jam 字符串。正文作为 bash -c 的独立参数传入，不拼进可执行代码。
# 双引号保留空格，反斜杠转义后不会被 Jam 词法分析器吞掉。
boost_jam_quote() {
  local value=$1
  value=${value//\\/\\\\}
  value=${value//\"/\\\"}
  printf '"%s"' "$value"
}
printf -v jam_config 'using gcc : riscv64 : %s\n  : <cxxflags>%s\n    <linkflags>%s\n    <archiver>%s\n  ;\nusing zlib :\n  : <include>%s <search>%s <name>z\n  ;\n' \
  "$(boost_jam_quote "$cxx")" \
  "$(boost_jam_quote "$cxx_flags -fdiagnostics-color=never")" \
  "$(boost_jam_quote "-march=$march -mabi=$mabi -fdiagnostics-color=never")" \
  "$(boost_jam_quote "$archiver")" \
  "$(boost_jam_quote "$zlib_dir/include")" \
  "$(boost_jam_quote "$zlib_dir/lib")"
engine_dir=$build_dir/engine

# 第四步：复制 engine 手写源码并运行副本，Boost 头文件与库源码从原树读取。
# engine/build.sh 在自身目录生成新 b2，原始 b2 与旧产物保留。
run_command prepare mkdir -p "$engine_dir"
run_command copy bash -o pipefail -c \
  'tar -C "$1" --exclude=b2 --exclude=b2.exe --exclude="bin.*" --exclude="*.o" -cf - . | tar -C "$2" -xf -' \
  _ "$source_dir/tools/build/src/engine" "$engine_dir"
run_command configure bash -c 'printf "%s" "$1" > "$2"' _ "$jam_config" "$build_dir/user-config.jam"
run_command bootstrap bash "$engine_dir/build.sh" gcc "--cxx=$host_cxx" --cxxflags=-fdiagnostics-color=never

# 第五步：b2 读取原发行源码，但使用新 engine、外置构建目录与本次 Jam 配置。
# 空 site/project 配置屏蔽旧前缀、宿主探测和用户配置；install 同时完成编译与安装。
# headers 安装完整头文件；system 也供 PCLConfig 的安装后消费者查找。
run_command install cmake -E chdir "$source_dir" "$engine_dir/b2" \
  "--boost-build=$source_dir/tools/build/src" \
  --site-config= "--user-config=$build_dir/user-config.jam" --project-config= \
  "--build-dir=$build_dir/b2" "--prefix=$install_dir" \
  "--libdir=$install_dir/lib" "--includedir=$install_dir/include" \
  "--cmakedir=$install_dir/lib/cmake" --layout=system \
  --with-headers --with-system --with-iostreams --with-filesystem --with-serialization \
  --disable-icu -sNO_BZIP2=1 -sNO_LZMA=1 -sNO_ZSTD=1 \
  toolset=gcc-riscv64 target-os=linux architecture=riscv address-model=64 \
  variant=release cxxstd=17 link=shared threading=multi runtime-link=shared \
  "-j$jobs" install
wb_finish
