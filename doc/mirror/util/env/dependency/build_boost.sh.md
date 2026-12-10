# Boost 构建脚本

- `build_boost.sh` 先生成宿主可运行的 b2（Boost 构建引擎），再用 b2 为目标架构构建库。首次使用请[准备 zlib 和 Boost 的构建参数](../../../../env/dependency/boost.md#首次构建)[^entry]。
- 在工作台根目录查看公共参数及 `--host-cxx`、`--zlib-dir` 的用法。

```bash
bash util/env/dependency/build_boost.sh --help
```

## 生成宿主 b2

1. `wb_init` 检查路径和工具链，`wb_zlib` 检查目标 zlib。`--host-cxx` 默认为 `g++`，用 `-dumpmachine` 的结果核对 Linux 宿主架构。路径限制见依赖环境说明[^entry]<sup>,</sup>[^paths]。
2. 将 `tools/build/src/engine` 复制到 `<build-dir>/engine/`，排除已有 b2 和旧对象文件。上游 `build.sh` 会切入自己的目录并生成 b2，因此调用副本中的脚本[^entry]。
3. 写入 `<build-dir>/user-config.jam`，把交叉 g++、归档工具、编译选项和目标 zlib 路径交给 b2。Jam 路径经过引号与反斜杠处理，普通空格可随参数传入[^entry]。

## 构建目标库

- `run_command install` 从原始源码目录加载 `Jamroot`。下面是该命令中选择配置来源、输出目录和组件的连续参数[^entry]。

```bash
  --site-config= "--user-config=$build_dir/user-config.jam" --project-config= \
  "--build-dir=$build_dir/b2" "--prefix=$install_dir" \
  "--libdir=$install_dir/lib" "--includedir=$install_dir/include" \
  "--cmakedir=$install_dir/lib/cmake" --layout=system \
  --with-headers --with-system --with-iostreams --with-filesystem --with-serialization \
```

- 空 `--site-config=` 和 `--project-config=` 配合显式 `--user-config`，让 b2 使用本次工具链和依赖。`install` 目标同时执行编译和安装，因此构建终端只显示一个覆盖这两步的 `install` 阶段[^entry]。
- 安装包含完整头、所选共享组件和对应的 CMake Config 包。后续可[验收目标库和 zlib 依赖](../../../../env/dependency/boost.md#检查安装与运行)[^entry]。

## 参考资料

[^entry]: [Boost 入口的 b2、Jam 配置与安装命令](../../../../../util/env/dependency/build_boost.sh)
[^paths]: [宿主编译器与 Jam 路径要求](../../../../env/dependency/README.md#文件工具与目录)
