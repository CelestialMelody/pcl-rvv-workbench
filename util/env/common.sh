#!/usr/bin/env bash
# 用途：供依赖与 PCL 入口 source，统一参数、路径、交叉配置和阶段输出。
# 输入：调用方的 package/source_markers/extra_options，以及命令行参数。
# 输出：规范化变量、cmake_options 数组和显式调用的构建/安装命令。
# 使用：由各 build_*.sh 调用 wb_init，再补充自身选项。
# 文件说明：doc/mirror/util/env/common.sh.md

source "$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)/command.sh"

wb_input_error() {
  command_input_error "$@"
}

wb_usage() {
  cat <<EOF_HELP
Usage: $script_name --source-dir DIR --build-dir DIR --install-dir DIR
       --cross-prefix PREFIX [--march ISA] [--mabi ABI] [--jobs N] [--dry-run]
$extra_help
Common defaults: --march rv64gcv_zvl256b --mabi lp64d --jobs 4
Output paths must not exist, overlap each other, or overlap the source tree.
No download, source update or removal of existing output directories is performed.
--dry-run prints commands after input/util/dependency checks; --help shows help.
Exit codes: 0 success, 1 command failure, 2 input error, 130 SIGINT, 143 SIGTERM.
EOF_HELP
}

# 公共初始化保持一个调用入口；内部按默认值、解析、检查、运行环境四步展开。
wb_init() {
  # 第一步：为本次调用准备默认值和选项数组。
  source_dir=
  build_dir=
  install_dir=
  cross_prefix=
  march=rv64gcv_zvl256b
  mabi=lp64d
  jobs=4
  dry_run=0
  cmake_options=()
  dependency_prefixes=()

  # 第二步：解析调用方声明的公共参数和附加参数。
  wb_parse_options "$@"

  # 第三步：写入产物前完成工具、源码、输出路径和目标 sysroot 检查。
  wb_validate_inputs

  # 第四步：准备共同编译参数、终端环境及中断处理。
  c_flags="-O3 -fPIC -march=$march -mabi=$mabi"
  cxx_flags=$c_flags
  link_flags=
  init_command_output
}

# 内部解析步骤：参数值仍写入入口使用的同名变量。
wb_parse_options() {
  local option name matched
  for option in "${extra_options[@]}"; do
    printf -v "${option//-/_}" '%s' ''
  done

  while (($#)); do
    case "$1" in
      --help|-h)
        wb_usage
        exit 0
        ;;
      --dry-run)
        dry_run=1
        shift
        continue
        ;;
    esac
    (($# >= 2)) || wb_input_error "missing value for $1"
    [[ -n "$2" && "$2" != --* ]] || wb_input_error "missing value for $1"
    option=${1#--}
    matched=0
    case "$option" in
      source-dir|build-dir|install-dir|cross-prefix|march|mabi|jobs)
        matched=1
        ;;
      *)
        for name in "${extra_options[@]}"; do
          [[ "$option" != "$name" ]] || matched=1
        done
        ;;
    esac
    ((matched)) || wb_input_error "unknown argument: $1"
    [[ "$1" == --* ]] || wb_input_error "unknown argument: $1"
    printf -v "${option//-/_}" '%s' "$2"
    shift 2
  done
}

# 内部检查步骤：先检查用户路径，再规范化，保留悬空软链接的拒绝条件。
wb_validate_inputs() {
  local name output tool
  for name in source_dir build_dir install_dir cross_prefix; do
    [[ -n "${!name}" ]] || wb_input_error "missing --${name//_/-}"
  done
  [[ "$jobs" =~ ^[1-9][0-9]*$ ]] || wb_input_error "jobs must be a positive integer"
  [[ "$march" =~ ^rv64[a-zA-Z0-9_]+$ ]] || wb_input_error "invalid RISC-V 64-bit ISA"
  [[ "$mabi" =~ ^[a-zA-Z0-9_]+$ ]] || wb_input_error "invalid ABI"
  [[ -z "${DESTDIR:-}" ]] || wb_input_error "DESTDIR must be empty"

  for output in "$build_dir" "$install_dir"; do
    while [[ "$output" != / && "$output" == */ ]]; do
      output=${output%/}
    done
    [[ ! -e "$output" && ! -L "$output" ]] || wb_input_error "output exists: $output"
  done
  for tool in cmake make realpath; do
    command -v "$tool" >/dev/null || wb_input_error "tool not found: $tool"
  done
  compiler=$(command -v "${cross_prefix}gcc") || wb_input_error "compiler not found: ${cross_prefix}gcc"
  cxx=$(command -v "${cross_prefix}g++") || wb_input_error "compiler not found: ${cross_prefix}g++"
  archiver=$(command -v "${cross_prefix}ar") || wb_input_error "tool not found: ${cross_prefix}ar"
  ranlib=$(command -v "${cross_prefix}ranlib") || wb_input_error "tool not found: ${cross_prefix}ranlib"
  compiler=$(realpath -s -- "$compiler")
  cxx=$(realpath -s -- "$cxx")
  archiver=$(realpath -s -- "$archiver")
  ranlib=$(realpath -s -- "$ranlib")
  source_dir=$(realpath -m -- "$source_dir")
  build_dir=$(realpath -m -- "$build_dir")
  install_dir=$(realpath -m -- "$install_dir")

  for name in "${source_markers[@]}"; do
    [[ -f "$source_dir/$name" ]] || wb_input_error "missing source file: $source_dir/$name"
  done
  for output in "$build_dir" "$install_dir"; do
    [[ ! -e "$output" && ! -L "$output" ]] || wb_input_error "output exists: $output"
    [[ "$output/" != "$source_dir/"* && "$source_dir/" != "$output/"* ]] || wb_input_error "source/output paths overlap"
  done
  [[ "$build_dir/" != "$install_dir/"* && "$install_dir/" != "$build_dir/"* ]] || wb_input_error "output paths overlap"

  # 查询编译器提供的目标 sysroot，供后续交叉查找使用。
  sysroot=$("$compiler" -print-sysroot) || wb_input_error "cannot query compiler sysroot"
  [[ -n "$sysroot" && -d "$sysroot" ]] || wb_input_error "compiler has no usable sysroot"
  sysroot=$(realpath -m -- "$sysroot")
}

# 入口列出前置安装及标记文件，公共层保存实际使用的前缀和链接路径。
wb_need_prefix() {
  local variable=$1 path marker
  shift
  path=${!variable}
  [[ -n "$path" ]] || wb_input_error "missing --${variable//_/-}"
  path=$(realpath -m -- "$path")
  for marker in "$@"; do
    [[ -f "$path/$marker" ]] || wb_input_error "missing dependency: $path/$marker"
  done
  printf -v "$variable" '%s' "$path"
  dependency_prefixes+=("$path")
  link_flags+=" -L\"$path/lib\" -Wl,-rpath-link,\"$path/lib\""
}

wb_zlib() {
  wb_need_prefix zlib_dir include/zlib.h lib/libz.so lib/pkgconfig/zlib.pc
  cmake_options+=("-DZLIB_ROOT=$zlib_dir" "-DZLIB_INCLUDE_DIR=$zlib_dir/include"
    "-DZLIB_LIBRARY=$zlib_dir/lib/libz.so" "-DZLIB_LIBRARY_RELEASE=$zlib_dir/lib/libz.so"
    "-DZLIB_LIBRARY_DEBUG=$zlib_dir/lib/libz.so" -DZLIB_USE_STATIC_LIBS=OFF)
}

# 需要隔离补丁、源码回写或旧生成头的包制作副本；过滤范围由入口明确列出。
wb_stage_source() {
  command -v tar >/dev/null || wb_input_error "tool not found: tar"
  run_command prepare mkdir -p "$build_dir/source"
  run_command copy bash -o pipefail -c 'tar -C "$1" "${@:3}" -cf - . | tar -C "$2" -xf -' \
    _ "$source_dir" "$build_dir/source" "$@"
}

# CMake 路径：先汇总依赖前缀，再按固定参数顺序执行配置、构建、安装。
wb_cmake() {
  local selected_source=$1
  local roots=$sysroot
  local prefixes=
  local pc_dirs=
  local path
  for path in "${dependency_prefixes[@]}"; do
    roots="$path;$roots"
    prefixes+="$path;"
    pc_dirs+="$path/lib/pkgconfig:$path/share/pkgconfig:"
  done
  pc_dirs=${pc_dirs%:}
  [[ -n "$pc_dirs" ]] || pc_dirs="$sysroot/usr/lib/pkgconfig:$sysroot/usr/share/pkgconfig"
  run_command configure env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= "PKG_CONFIG_LIBDIR=$pc_dirs" \
    cmake -S "$selected_source" -B "$build_dir" -G 'Unix Makefiles' \
    -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=riscv64 \
    "-DCMAKE_C_COMPILER=$compiler" "-DCMAKE_CXX_COMPILER=$cxx" \
    "-DCMAKE_AR=$archiver" "-DCMAKE_RANLIB=$ranlib" \
    "-DCMAKE_C_FLAGS=$c_flags" "-DCMAKE_CXX_FLAGS=$cxx_flags" \
    "-DCMAKE_EXE_LINKER_FLAGS=$link_flags" "-DCMAKE_SHARED_LINKER_FLAGS=$link_flags" \
    -DCMAKE_CXX_STANDARD=17 -DCMAKE_BUILD_TYPE=Release -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_COLOR_MAKEFILE=OFF -DCMAKE_COLOR_DIAGNOSTICS=OFF \
    "-DCMAKE_INSTALL_PREFIX=$install_dir" -DCMAKE_INSTALL_LIBDIR=lib \
    "-DCMAKE_PREFIX_PATH=$prefixes" "-DCMAKE_FIND_ROOT_PATH=$roots" \
    -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=ONLY \
    -DCMAKE_FIND_USE_PACKAGE_REGISTRY=OFF -DCMAKE_FIND_USE_SYSTEM_PACKAGE_REGISTRY=OFF \
    -DCMAKE_EXPORT_PACKAGE_REGISTRY=OFF -DCMAKE_CROSSCOMPILING_EMULATOR= \
    -DCMAKE_INSTALL_RPATH_USE_LINK_PATH=ON "${cmake_options[@]}"
  run_command build cmake --build "$build_dir" --parallel "$jobs"
  run_command install cmake --install "$build_dir"
}

wb_finish() {
  finish_command_output
}
