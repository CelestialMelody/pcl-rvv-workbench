# libpng 构建脚本

- `build_libpng.sh` 使用 `--zlib-dir` 指定的目标 zlib 构建 PNG 共享库。前置安装和预览参数见[libpng 首次构建](../../../../env/dependency/libpng.md#首次构建)[^entry]<sup>,</sup>[^common]。
- 在工作台根目录查看入口参数。

```bash
bash util/env/dependency/build_libpng.sh --help
```

## 生成配置头

- 源码以引号包含 `pnglibconf.h`，预处理器可能先读到源码旁的旧生成头。`wb_stage_source` 创建源码副本并在复制时排除旧生成头、缓存和库文件[^entry]。

```bash
wb_stage_source \
  --exclude=./.git --exclude=./build --exclude=./.libs --exclude=./.deps \
  --exclude=./Makefile --exclude=./config.h --exclude=./pnglibconf.h \
  '--exclude=*.o' '--exclude=*.lo' '--exclude=*.a' '--exclude=*.so*'
selected_source="$build_dir/source"
```

- CMake 用宿主 `awk` 和交叉编译器预处理生成本次配置头，然后编译副本中的源码。更新原始源码或复制规则后，[重新制作构建副本](../../../../env/dependency/libpng.md#清理后重新构建)[^entry]。

## 共享库选项

- 入口设置 `PNG_SHARED=ON`，关闭静态库、测试、工具和上游专用 `PNG_RISCV_RVV` 实现。交叉指令集仍允许编译器自动向量化[^entry]<sup>,</sup>[^common]。
- 安装包含 `libpng16.so`、头和包配置。下游读取 PNG 包配置时仍会查找 zlib，可[核对目标库和依赖](../../../../env/dependency/libpng.md#检查安装与运行)[^install-guide]。

## 参考资料

[^entry]: [libpng 入口的 zlib、源码副本和配置头生成](../../../../../util/env/dependency/build_libpng.sh)
[^common]: [公共依赖检查与编译参数](../common.sh.md)
[^install-guide]: [libpng 头、共享库和包配置](../../../../env/dependency/libpng.md#配置与产物)
