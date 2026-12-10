# HDF5 构建脚本

- `build_hdf5.sh` 读取原始 HDF5 源码，在独立目录构建 C、C++ 和高层接口共享库。传入已经验收的 `--zlib-dir` 后，按[首次构建步骤](../../../../env/dependency/hdf5.md#首次构建)执行[^entry]。
- 在工作台根目录查看入口参数。

```bash
bash util/env/dependency/build_hdf5.sh --help
```

## 生成构建设置

- `wb_zlib` 验证并固定目标 zlib 的头文件、共享库、包配置和各构建配置的库路径。HDF5 会把全局链接参数写入生成的 `H5build_settings.c`，其中的引号会破坏 C 字符串。入口设置公共链接参数为空，通过绝对路径导入 zlib，并单独传入构建和安装的运行时库搜索路径（RPATH）[^entry]<sup>,</sup>[^common]。

```bash
link_flags=
cmake_options+=(
  "-DCMAKE_BUILD_RPATH:STRING=$zlib_dir/lib"
  "-DCMAKE_INSTALL_RPATH:STRING=$zlib_dir/lib"
  -DBUILD_SHARED_LIBS=ON -DBUILD_STATIC_LIBS=OFF
  -DHDF5_BUILD_CPP_LIB=ON -DHDF5_BUILD_HL_LIB=ON
```

## 配置与消费

- `HDF5_GENERATE_HEADERS=OFF` 关闭上游 Perl 生成源码头的流程。配置头和 `H5build_settings.c` 留在构建目录。交叉配置没有目标运行模拟器时使用上游转换探测的默认值[^entry]。
- zlib 用模块模式查找，SZIP、外部依赖下载、并行库和源码自带的测试均关闭。HDF5 安装包被下游发现时还会查找 zlib。指定同一 zlib 安装前缀后，[检查共享库与压缩接口](../../../../env/dependency/hdf5.md#检查安装与运行)[^entry]<sup>,</sup>[^install-guide]。

## 参考资料

[^entry]: [HDF5 入口的链接选项、RPATH 和生成头开关](../../../../../util/env/dependency/build_hdf5.sh)
[^common]: [公共 zlib 检查与查找路径](../common.sh.md#固定依赖)
[^install-guide]: [HDF5 与 zlib 安装产物和消费方式](../../../../env/dependency/hdf5.md#配置与产物)
