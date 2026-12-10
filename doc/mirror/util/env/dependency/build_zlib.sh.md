# zlib 构建脚本

- `build_zlib.sh` 检查源码根的 `CMakeLists.txt`、`zlib.h` 和 `zconf.h`，用该目录作为 CMake 入口。[预览或首次构建 zlib](../../../../env/dependency/zlib.md#首次构建)时提供独立的新输出目录[^entry]。
- 在工作台根目录查看入口参数。

```bash
bash util/env/dependency/build_zlib.sh --help
```

## 库和符号

- `configure` 数组指定共享库、静态库和安装规则。`ZLIB_PREFIX=OFF` 保留标准 zlib 符号，配置头和 `zlib.pc` 位于构建目录。下面是数组末尾的安装和库选项[^entry]。

```bash
  "-DCMAKE_INSTALL_PREFIX=$install_dir" -DCMAKE_INSTALL_LIBDIR=lib
  -DZLIB_BUILD_SHARED=ON -DZLIB_BUILD_STATIC=ON
  -DZLIB_BUILD_TESTING=OFF -DZLIB_INSTALL=ON -DZLIB_PREFIX=OFF)
```

- Boost、libpng、HDF5 和 PCL 用 `wb_zlib` 检查指定安装中的头、共享库与 pkg-config 文件。先[检查 zlib 安装与运行](../../../../env/dependency/zlib.md#检查安装与运行)，再把前缀交给消费者[^common]<sup>,</sup>[^install-guide]。

## 预览与构建

- `--dry-run` 检查目录、工具和源码标记后，直接打印配置、构建和安装三条命令。真实执行通过[公共命令适配](../command.sh.md)保存各阶段日志[^entry]<sup>,</sup>[^command]。
- 现有构建目录可[增量更新并重新安装](../../../../env/dependency/zlib.md#后续更新)。更换工具链或源码布局后，按安装页重新配置[^install-guide]。

## 参考资料

[^entry]: [zlib 入口的源码检查、CMake 选项和预览分支](../../../../../util/env/dependency/build_zlib.sh)
[^common]: [消费者的 zlib 安装检查](../common.sh.md#固定依赖)
[^command]: [阶段日志与退出处理](../command.sh.md)
[^install-guide]: [zlib 安装产物和更新流程](../../../../env/dependency/zlib.md)
