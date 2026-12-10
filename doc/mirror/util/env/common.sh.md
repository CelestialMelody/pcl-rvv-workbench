# 构建公共函数

- Eigen、Boost、FLANN、HDF5、libpng、GoogleTest 和 PCL RVV 入口先加载 `common.sh`。LZ4 和 zlib 使用各自的参数解析与 CMake 配置。九个入口的真实阶段共用命令与日志适配[^common]<sup>,</sup>[^dependency-guide]<sup>,</sup>[^command]。

## 初始化

1. 入口设置 `package`、`script_name`、`source_markers`、`extra_options` 和 `extra_help`，调用 `wb_init`。
2. `wb_init` 设置默认值，解析公共与附加参数，检查源码标记、独立输出目录、工具链和编译器报告的目标系统根目录（sysroot）。
3. 检查通过后，`wb_init` 组装公共 C/C++ 参数并初始化阶段输出。参数和输入目录约定见[依赖构建顺序](../../../env/dependency/README.md#文件工具与目录)[^common]。

## 固定依赖

- 以 HDF5 传入 `--zlib-dir` 为例。`wb_zlib()` 先检查指定目录的头、共享库和包配置，再将头文件及各构建配置的库传给 CMake[^common]。

```bash
wb_zlib() {
  wb_need_prefix zlib_dir include/zlib.h lib/libz.so lib/pkgconfig/zlib.pc
  cmake_options+=("-DZLIB_ROOT=$zlib_dir" "-DZLIB_INCLUDE_DIR=$zlib_dir/include"
    "-DZLIB_LIBRARY=$zlib_dir/lib/libz.so" "-DZLIB_LIBRARY_RELEASE=$zlib_dir/lib/libz.so"
    "-DZLIB_LIBRARY_DEBUG=$zlib_dir/lib/libz.so" -DZLIB_USE_STATIC_LIBS=OFF)
}
```

- `wb_need_prefix` 还将该安装加入搜索前缀，并准备链接目录。`wb_cmake` 汇总各前缀，把库、头和包的搜索限制到依赖与 sysroot。程序继续从宿主查找。`PKG_CONFIG_LIBDIR` 优先使用依赖的 `lib/pkgconfig` 和 `share/pkgconfig`，无显式依赖时使用 sysroot 下的对应目录[^common]。

## 配置与安装

1. 需要隔离补丁或生成文件的入口先调用 `wb_stage_source`，用 tar 将原始源码复制到 `<build-dir>/source/`，过滤项由调用方传入。
2. `wb_cmake SOURCE` 将选定源码、公共交叉参数和各库的 `cmake_options` 作为独立参数传给 CMake，顺序执行配置、构建、安装。
3. `wb_finish` 报告安装和日志位置。创建目录、复制和 CMake 阶段都经 `run_command`，预览时只展示这些命令[^common]。

## 参考资料

[^common]: [公共初始化、依赖检查、源码复制与 CMake 调用](../../../../util/env/common.sh)
[^dependency-guide]: [依赖环境的工具、目录与执行顺序](../../../env/dependency/README.md)
[^command]: [公共命令的阶段、输出和退出状态](command.sh.md)
