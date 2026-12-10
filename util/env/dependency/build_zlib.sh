#!/usr/bin/env bash
# 用途：从已有 zlib 源码交叉构建共享库、静态库，并安装到一个新目录。
# 输入：已有源码、全新的构建与安装目录，以及交叉工具链前缀。
# 输出：构建目录中的缓存/库、安装目录中的头文件/库/包配置。
# 运行：bash util/env/dependency/build_zlib.sh --help
# 文件说明：doc/mirror/util/env/dependency/build_zlib.sh.md
set -euo pipefail
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
source "$project_root/util/env/command.sh"
package=zlib

usage() {
  cat <<'EOF'
Usage: build_zlib.sh --source-dir DIR --build-dir DIR --install-dir DIR
                     --cross-prefix PREFIX [--march ISA] [--mabi ABI]
                     [--jobs N] [--dry-run]

Required:
  --source-dir     Existing zlib source root with CMakeLists.txt, zlib.h and zconf.h
  --build-dir      New directory for CMake cache and compiled files
  --install-dir    New directory for installed headers, libraries and package files
  --cross-prefix   Compiler prefix, for example /opt/riscv/bin/riscv64-linux-gnu-

Optional:
  --march          RISC-V 64-bit ISA (default: rv64gcv_zvl256b)
  --mabi           RISC-V ABI (default: lp64d)
  --jobs           Parallel build jobs (default: 4)
  --dry-run        Print commands without creating directories or building
  --help           Show this help

Source files are read-only. Existing output paths are rejected, including empty
directories. Output directories must be separate and outside the source tree.
DESTDIR must be unset or empty; choose the installation root with --install-dir.
Exit codes: 0 success, 1 command failure, 2 invalid input, 130 SIGINT, 143 SIGTERM.
EOF
}


source_dir=
build_dir=
install_dir=
cross_prefix=
march=rv64gcv_zvl256b
mabi=lp64d
jobs=4
dry_run=0

# 第一步：解析参数。所有路径以调用时的工作目录为基准，不绑定脚本所在机器。
while (($#)); do
  case "$1" in
    --source-dir|--build-dir|--install-dir|--cross-prefix|--march|--mabi|--jobs)
      (($# >= 2)) || command_input_error "missing value for $1"
      [[ -n "$2" && "$2" != --* ]] || command_input_error "missing value for $1"
      case "$1" in
        --source-dir) source_dir=$2 ;;
        --build-dir) build_dir=$2 ;;
        --install-dir) install_dir=$2 ;;
        --cross-prefix) cross_prefix=$2 ;;
        --march) march=$2 ;;
        --mabi) mabi=$2 ;;
        --jobs) jobs=$2 ;;
      esac
      shift 2 ;;
    --dry-run) dry_run=1; shift ;;
    --help|-h) usage; exit 0 ;;
    *) command_input_error "unknown argument: $1" ;;
  esac
done
for name in source_dir build_dir install_dir cross_prefix; do
  [[ -n "${!name}" ]] || command_input_error "missing required option: --${name//_/-}"
done
[[ "$jobs" =~ ^[1-9][0-9]*$ ]] || command_input_error "jobs must be a positive integer"
[[ "$march" =~ ^rv64[a-zA-Z0-9_]+$ ]] || command_input_error "march must describe a RISC-V 64-bit ISA"
[[ "$mabi" =~ ^[a-zA-Z0-9_]+$ ]] || command_input_error "invalid ABI"
[[ -z "${DESTDIR:-}" ]] || command_input_error "DESTDIR must be unset; use --install-dir instead"

# 先检查用户传入的路径，避免悬空软链接经 realpath 解析后变成不存在的目标而被放行。
for output in "$build_dir" "$install_dir"; do
  while [[ "$output" != / && "$output" == */ ]]; do output=${output%/}; done
  [[ ! -e "$output" && ! -L "$output" ]] || command_input_error "output path already exists: $output"
done

# 第二步：在写文件之前检查工具、源码与目录关系。realpath 同时消除软链接歧义。
for tool in cmake make realpath python3; do
  command -v "$tool" >/dev/null || command_input_error "tool not found: $tool"
done
compiler=$(command -v "${cross_prefix}gcc") || command_input_error "compiler not found: ${cross_prefix}gcc"
archiver=$(command -v "${cross_prefix}ar") || command_input_error "archiver not found: ${cross_prefix}ar"
ranlib=$(command -v "${cross_prefix}ranlib") || command_input_error "ranlib not found: ${cross_prefix}ranlib"
# 只转为绝对路径，保留工具名软链接，兼容依赖调用名称的编译器包装程序。
compiler=$(realpath -s -- "$compiler")
archiver=$(realpath -s -- "$archiver")
ranlib=$(realpath -s -- "$ranlib")
source_dir=$(realpath -m -- "$source_dir")
build_dir=$(realpath -m -- "$build_dir")
install_dir=$(realpath -m -- "$install_dir")
[[ -f "$source_dir/CMakeLists.txt" && -f "$source_dir/zlib.h" && -f "$source_dir/zconf.h" ]] ||
  command_input_error "not a zlib source tree: $source_dir"
for output in "$build_dir" "$install_dir"; do
  [[ ! -e "$output" && ! -L "$output" ]] || command_input_error "output path already exists: $output"
  [[ "$output/" != "$source_dir/"* ]] || command_input_error "output path is inside source tree: $output"
  [[ "$source_dir/" != "$output/"* ]] || command_input_error "output path contains source tree: $output"
done
[[ "$build_dir/" != "$install_dir/"* && "$install_dir/" != "$build_dir/"* ]] ||
  command_input_error "build and install paths must not contain each other"

# 第三步：把编译和安装位置同时交给 CMake，.pc 在配置时就使用正确的安装前缀。
# zlib 1.3.2 的 CMake 入口位于源码根；配置头与 .pc 写入构建目录，不使用源码里的旧 Makefile。
# 两种库均启用，上游测试与 contrib 默认可选目标保持关闭，安装保留标准 zlib 符号名。
configure=(cmake -S "$source_dir" -B "$build_dir" -G 'Unix Makefiles'
  -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=riscv64
  "-DCMAKE_C_COMPILER=$compiler" "-DCMAKE_AR=$archiver" "-DCMAKE_RANLIB=$ranlib"
  "-DCMAKE_C_FLAGS=-O3 -fPIC -march=$march -mabi=$mabi"
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
  -DCMAKE_COLOR_MAKEFILE=OFF -DCMAKE_COLOR_DIAGNOSTICS=OFF
  "-DCMAKE_INSTALL_PREFIX=$install_dir" -DCMAKE_INSTALL_LIBDIR=lib
  -DZLIB_BUILD_SHARED=ON -DZLIB_BUILD_STATIC=ON
  -DZLIB_BUILD_TESTING=OFF -DZLIB_INSTALL=ON -DZLIB_PREFIX=OFF)
build=(cmake --build "$build_dir" --parallel "$jobs")
install=(cmake --install "$build_dir")
if ((dry_run)); then
  printf '%q ' "${configure[@]}"; printf '\n'
  printf '%q ' "${build[@]}"; printf '\n'
  printf '%q ' "${install[@]}"; printf '\n'
  exit 0
fi

# 第四步：复用公共命令工具，完整日志与终端结果分别保存。
init_command_output
run_command configure "${configure[@]}"
run_command build "${build[@]}"
run_command install "${install[@]}"
finish_command_output
