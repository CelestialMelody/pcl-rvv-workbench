# FLANN 构建脚本

- `build_flann.sh` 构建 FLANN C/C++ 共享库。把已验收的 LZ4 前缀传给 `--lz4-dir` 后，[预览和构建 FLANN](../../../../env/dependency/flann.md#首次构建)[^entry]<sup>,</sup>[^common]。
- 在工作台根目录查看入口参数。

```bash
bash util/env/dependency/build_flann.sh --help
```

## 选择 LZ4

- `wb_need_prefix` 检查 `include/lz4.h`、`lib/liblz4.so` 和 `lib/pkgconfig/liblz4.pc`。公共层将该前缀的 pkg-config（包编译及链接参数查询工具）目录传给配置命令。下面两项关闭 CMake 前缀的隐式扩展，并把 CMake 解析出的 LZ4 库固定为指定共享库[^entry]<sup>,</sup>[^common]。

```bash
  -DPKG_CONFIG_USE_CMAKE_PREFIX_PATH=FALSE
  "-Dpkgcfg_lib_LZ4_lz4:FILEPATH=$lz4_dir/lib/liblz4.so"
```

- FLANN 的安装导出可能记录 LZ4 的绝对路径。移动依赖目录后，重新配置并[确认包和运行时依赖来源](../../../../env/dependency/flann.md#检查安装与运行)[^install-guide]。

## 复制与应用补丁

1. `wb_stage_source` 复制源码，排除 `.git`、旧 `build` 和 `src/cpp/flann/config.h`。上游配置会生成 `config.h`，因此 CMake 使用 `<build-dir>/source/`。
2. `run_command patch` 用 `--batch --forward --fuzz=0 -p1` 在副本中应用[半径接口与包配置补丁](patch/flann-radius-search-and-pkgconfig.patch.md)。上下文不符时流程停在这个阶段。
3. `wb_cmake` 构建并安装 C/C++ 共享库、公共头和包配置。保留 C 绑定使 `flann.pc` 中的两个 FLANN 库都能从安装中取得[^entry]<sup>,</sup>[^patch]。

## 参考资料

[^entry]: [FLANN 入口的 LZ4 查找、源码副本与运行顺序](../../../../../util/env/dependency/build_flann.sh)
[^common]: [公共依赖检查与 CMake 调用](../common.sh.md)
[^patch]: [FLANN 补丁的两个修改位置](../../../../../util/env/dependency/patch/flann-radius-search-and-pkgconfig.patch)
[^install-guide]: [FLANN 安装布局和绝对依赖路径](../../../../env/dependency/flann.md#配置与产物)
