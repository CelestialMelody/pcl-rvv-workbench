# LZ4 构建脚本

- `build_lz4.sh` 检查 `build/cmake/CMakeLists.txt` 和 `lib/lz4.h`，用 LZ4 自带的 `build/cmake` 入口配置。首次使用请[准备新构建和安装目录](../../../../env/dependency/lz4.md#首次构建使用脚本创建新目录)[^entry]。
- 在工作台根目录查看入口参数。

```bash
bash util/env/dependency/build_lz4.sh --help
```

## 安装前缀

- 脚本检查 `DESTDIR`、工具和目录关系，保留带空格路径的参数边界。`configure` 数组给 CMake 传入最终安装前缀及 `lib` 目录，包配置在首次配置时取得同一前缀。以下是数组末尾的安装和目标选项[^entry]。

```bash
  "-DCMAKE_INSTALL_PREFIX=$install_dir" -DCMAKE_INSTALL_LIBDIR=lib
  -DBUILD_SHARED_LIBS=ON -DBUILD_STATIC_LIBS=ON -DLZ4_BUILD_CLI=OFF)
```

- 库同时生成共享和静态版本。安装后的 FLANN 发现流程使用 `lib/pkgconfig/liblz4.pc` 和 `lib/liblz4.so`[^entry]<sup>,</sup>[^install-guide]<sup>,</sup>[^flann]。

## 预览与构建

- `--dry-run` 检查输入后直接打印配置、构建和安装三条命令。真实执行调用[公共命令适配](../command.sh.md)，依次运行三阶段。完整阶段输出位于 `log/build/lz4/<run_id>/`[^entry]<sup>,</sup>[^command]。
- 已有有效构建目录时，[使用原生 CMake 增量更新](../../../../env/dependency/lz4.md#后续构建直接使用已有-cmake-目录)[^install-guide]。

## 参考资料

[^entry]: [LZ4 入口的校验、CMake 参数与预览分支](../../../../../util/env/dependency/build_lz4.sh)
[^command]: [构建日志和阶段退出状态](../command.sh.md)
[^install-guide]: [LZ4 首次构建、更新和产物验收](../../../../env/dependency/lz4.md)
[^flann]: [FLANN 对 LZ4 的输入检查](build_flann.sh.md#选择-lz4)
