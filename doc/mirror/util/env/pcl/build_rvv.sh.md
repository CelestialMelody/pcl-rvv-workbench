# PCL RVV 构建脚本

- `build_rvv.sh` 从已有 PCL 源码构建一套无图形界面的 RVV 支撑库。按[依赖构建顺序](../../../../env/dependency/README.md)准备目标库，再[预览 PCL 的首次构建](../../../../env/pcl/rvv.md#首次构建)[^entry]<sup>,</sup>[^install-guide]。
- 在工作台根目录查看 `--dependency-dir` 和公共参数。

```bash
bash util/env/pcl/build_rvv.sh --help
```

## 依赖选择

- `--dependency-dir` 包含 Eigen、Boost、FLANN、LZ4、libpng 和 zlib 六个安装前缀。`wb_need_prefix` 与 `wb_zlib` 在配置前检查指定的头、库和包配置。PCL 的 Eigen、Boost、FLANN 包位置以及 PNG、zlib 的头库位置都来自该总目录[^entry]<sup>,</sup>[^common]。
- FLANN 公共头会包含 LZ4 头。入口另外将 LZ4 的头文件目录写入 `cxx_flags`，让编译器在处理包含关系时也能找到它[^entry]。

## RVV 与 OpenMP

- `wb_init` 提供公共优化、ISA（指令集架构）和 ABI（二进制调用约定）参数。入口补充 PCL 所需的别名、Eigen 和 RVV 编译定义[^entry]<sup>,</sup>[^common]。

```bash
c_flags+=' -fno-strict-aliasing'
cxx_flags="$c_flags -mrvv-vector-bits=zvl -DEIGEN_RISCV64_USE_RVV10 -DEIGEN_RISCV64_DEFAULT_LMUL=2 -D__RVV10__"
cxx_flags+=" -I\"$lz4_dir/include\""
```

- `WITH_OPENMP=ON` 请求开启 OpenMP，`CMAKE_REQUIRE_FIND_PACKAGE_OpenMP=ON` 要求配置时检测成功。构建后可[核对编译命令及告警](../../../../env/pcl/warnings.md#openmp-改名已生效)[^entry]<sup>,</sup>[^warnings]。

## 副本与安装

1. `wb_stage_source` 复制原始源码，排除根目录的 `.git` 和旧 `build`。在 `<build-dir>/source/` 应用[RANSAC 指令补丁](patch/ransac-master-to-masked.patch.md)后，`wb_cmake` 使用该副本配置、构建和安装。
2. 模块选项和功能开关按脚本中的名单设置。`2d`、`geometry` 按头文件接口库验收，其余已启用模块按生成的共享库验收。源版本、安装范围和预实例化设置见构建说明[^entry]<sup>,</sup>[^install-guide]。
3. 修改原始源码或补丁后，[重新创建构建副本](../../../../env/pcl/rvv.md#清理后重新构建)。已有缓存继续读取当前副本。使用本次安装做局部对照时，按[局部测试范围](../../../../env/pcl/rvv.md#局部测试的使用范围)核对两侧实现和符号的来源[^install-guide]。

## 参考资料

[^entry]: [PCL 入口的依赖检查、编译开关与安装步骤](../../../../../util/env/pcl/build_rvv.sh)
[^common]: [公共依赖和 CMake 交叉配置](../common.sh.md)
[^warnings]: [PCL 构建告警和已审查的 OpenMP 变更](../../../../env/pcl/warnings.md)
[^install-guide]: [PCL 安装范围、更新和验收](../../../../env/pcl/rvv.md)
