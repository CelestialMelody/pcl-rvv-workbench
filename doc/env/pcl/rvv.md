# PCL RVV 构建安装

- `util/env/pcl/build_rvv.sh` 从已有 PCL 源码建立一套 RISC-V Linux 的 RVV（RISC-V 向量扩展）共享支撑安装，供工作台测试和应用使用。输入位置由调用者指定[^pcl-entry]。
- 先按[依赖环境与构建顺序](../dependency/README.md)准备所需库，然后进入[首次构建](#首次构建)。

## 来源、目录与安装范围

1. 入口将选定的 PCL 源码复制到 `build/pcl/rvv/source/`，排除原始树的 `.git` 和根目录旧 `build`。已采纳的 RANSAC 指令补丁只作用于副本[^pcl-entry]<sup>,</sup>[^ransac-patch]。
2. CMake 从副本读取源码，在 `build/pcl/rvv/` 写入缓存、生成配置、编译数据库和目标文件，再写入指定的安装前缀[^pcl-entry]<sup>,</sup>[^common-build]。
3. 主题测试按所需范围选源码头或安装头，读已有生成配置，并链接需要的模块库[^compile-guide]。

| 位置 | 谁写、谁读 |
| --- | --- |
| 选定的 PCL 源码 | 作为只读复制输入 |
| `build/pcl/rvv/source/` | 脚本准备副本，CMake 和编译器读取 |
| `env/dependency/install/{eigen,boost,flann,lz4,libpng,zlib}/` | 各依赖脚本写入，PCL 查找头、库和包配置 |
| `build/pcl/rvv/` | 工作文件、`CMakeCache.txt`、`compile_commands.json` 和对象 |
| `env/pcl/install/rvv/` | 安装头、共享库、CMake 包及 pkg-config 配置 |
| `log/pcl/rvv/build.log` | 调用者可用 `tee -a` 保存的状态摘要 |

**模块和安装文件**

- 本入口按 PCL 1.15 开发源码、C++17、Boost 1.88.0 和工作台依赖布局配置。切换源分支时核对实际实现、参数和依赖[^pcl-entry]。
- 入口显式选择 19 个无图形界面模块。基础和查询是 `common`、`kdtree`、`octree`、`search`、`2d`、`geometry`、`io`。算法和扩展是 `sample_consensus`、`filters`、`features`、`keypoints`、`registration`、`segmentation`、`surface`、`recognition`、`ml`、`tracking`、`stereo`、`outofcore`[^pcl-entry]。
- `2d` 和 `geometry` 提供头文件接口，`io` 另安装 PLY 支撑。安装包含 `include/pcl-1.15/pcl/pcl_config.h`、`lib/` 下的共享库、`share/pcl-1.15/PCLConfig.cmake` 和各模块的 `.pc`[^pcl-entry]。
- 上游测试、示例、应用、工具、visualization、people、simulation、CUDA/GPU 关闭。入口关闭 Qt、VTK、OpenGL、GLEW、USB/pcap、相机 SDK、Qhull、系统 cJSON 和 nanoflann 的发现。outofcore 使用自带 cJSON。surface 保留不依赖 Qhull/VTK 的功能，凸包、凹包、VTK 平滑和 NURBS 子模块随配置关闭[^pcl-entry]。

## 依赖与编译约定

- `--dependency-dir` 指安装总目录。入口逐项检查对应头文件、共享库和包配置。Boost 需要 system、iostreams、filesystem、serialization 四个组件。FLANN 与 LZ4 提供搜索支撑，libpng 与 zlib 提供图像压缩。HDF5 用于文件客户端，GoogleTest（测试框架）用于独立主题用例[^pcl-entry]<sup>,</sup>[^common-build]。

| 前缀 | 代表性输入 |
| --- | --- |
| Eigen | `include/eigen3/Eigen/Core`、`share/eigen3/cmake/Eigen3Config.cmake` |
| Boost | `include/boost/version.hpp`、`lib/cmake/Boost-1.88.0/BoostConfig.cmake` |
| FLANN 与 LZ4 | `lib/cmake/flann/flann-config.cmake`、`lib/libflann_cpp.so`、`include/lz4.h`、`lib/liblz4.so` |
| libpng 与 zlib | `lib/cmake/PNG/PNGConfig.cmake`、`lib/libpng16.so`、`include/zlib.h`、`lib/libz.so` |

**生产宏与消费端参数**

- 默认 ISA（指令集）为 `rv64gcv_zvl256b`，ABI（二进制调用约定）为 `lp64d`。配置使用 C++17、Release、`-O3 -fPIC`，并保留 `-fno-strict-aliasing`。下面摘录入口设置 PCL 和 Eigen 宏的代码[^pcl-entry]<sup>,</sup>[^common-build]。

```bash
c_flags+=' -fno-strict-aliasing'
cxx_flags="$c_flags -mrvv-vector-bits=zvl -DEIGEN_RISCV64_USE_RVV10 -DEIGEN_RISCV64_DEFAULT_LMUL=2 -D__RVV10__"
cxx_flags+=" -I\"$lz4_dir/include\""
```

- `__RVV10__` 选 PCL 的显式向量实现。Eigen 用独立的宏选择 RVV 后端，配合固定向量长度，并将寄存器组倍率设为 2。消费程序显式设置兼容的 ISA、宏、向量位宽和对齐，倍率变化时核对类型布局。`find_package(PCL)` 负责发现包和依赖[^compile-guide]。
- `PCL_SHARED_LIBS=ON` 选择共享库。`PCL_NO_PRECOMPILE=OFF` 保留预实例化，`PCL_ONLY_CORE_POINT_TYPES=ON` 缩小类型集。其他类型可按测试范围用 `PCL_NO_PRECOMPILE` 编入模板定义，或扩大库的预实例化范围[^pcl-entry]<sup>,</sup>[^compile-guide]。
- CMake 搜索限定到已检查的依赖前缀和 sysroot（系统根目录）。入口固定包配置与 PNG/zlib 库路径。LZ4 头目录额外写进编译命令的 `-I`，供通过 FLANN 头间接包含时查找[^pcl-entry]<sup>,</sup>[^common-build]。

**OpenMP 和构建告警**

- 入口显式打开 OpenMP，要求 CMake 成功找到支持，编译器和链接器使用相应条件。RANSAC 副本的 `master → masked` 补丁要求 OpenMP 5.1 或更新版本。编译器使用默认告警级别，保留点数据复制实现。详细证据见告警说明[^pcl-entry]<sup>,</sup>[^ransac-patch]<sup>,</sup>[^warnings]。
- 本地项目对复杂库问题保留说明。使用 Poisson 时暂按已检查范围避开 `degree=1`。

## 首次构建

- 从工作台根在同一个 Bash 会话中设置变量。按实际所选仓库修改 `pcl_source`。工具链若未加入 `PATH`，用实际的交叉前缀。

```bash
workbench="$PWD"
cross_prefix="riscv64-unknown-linux-gnu-"
pcl_source="$workbench/../pcl-repos/pcl"
dependency_dir="$workbench/env/dependency/install"
pcl_build="$workbench/build/pcl/rvv"
pcl_install="$workbench/env/pcl/install/rvv"
```

- 首次使用新的构建和安装位置，两个路径互相分离并与源码树分离。空目录和悬空软链接也视为已有位置。`DESTDIR` 为空时安装到指定前缀。需要 Bash、CMake、GNU Make、tar、patch、realpath、Python 3.11 或更新版本、交叉 gcc/g++/ar/ranlib，保存摘要还需 tee[^pcl-entry]<sup>,</sup>[^common-build]。
- 若 `pcl_install` 是预建且确认空的占位目录，可用 `rmdir` 移除。非空安装目录按[清理后重新构建](#清理后重新构建)处理。

```bash
if [ -d "$pcl_install" ] && [ ! -L "$pcl_install" ]; then
  rmdir -- "$pcl_install"
fi
```

**预览**

- 入口检查前置依赖和工具，查询 sysroot，再打印准备、复制、补丁、配置、构建和安装命令。正式阶段才创建构建与安装产物[^pcl-entry]<sup>,</sup>[^common-build]。

```bash
bash "$workbench/util/env/pcl/build_rvv.sh" \
  --source-dir "$pcl_source" --build-dir "$pcl_build" \
  --install-dir "$pcl_install" --dependency-dir "$dependency_dir" \
  --cross-prefix "$cross_prefix" --jobs 4 --dry-run
```

**构建并安装**

- 核对预览后执行。默认并行数为 4，模板编译内存不足时可减小 `--jobs`。`--march` 与 `--mabi` 选择目标参数，前置库、Eigen 向量后端和调用程序须采用相容的指令集、二进制调用约定与固定向量长度[^pcl-entry]。

```bash
mkdir -p "$workbench/log/pcl/rvv"
set -o pipefail
bash "$workbench/util/env/pcl/build_rvv.sh" \
  --source-dir "$pcl_source" --build-dir "$pcl_build" \
  --install-dir "$pcl_install" --dependency-dir "$dependency_dir" \
  --cross-prefix "$cross_prefix" --jobs 4 2>&1 |
  tee -a "$workbench/log/pcl/rvv/build.log"
```

- 补丁上下文不匹配时入口停止并保留副本。配置、编译或安装失败时，按阶段日志定位。完整日志目录为 `log/build/pcl-riscv/<run_id>/`，终端的 base 结果给出安装位置[^pcl-entry]<sup>,</sup>[^command-wrapper]。

## 增量更新与使用边界

- 复用前确认 `CMAKE_HOME_DIRECTORY` 指向当前构建目录内的 `source/`，且副本、工具链和参数仍符合需要。源、补丁、工具链、模块范围或目录迁移时，重新准备对应副本及配置[^pcl-entry]<sup>,</sup>[^compile-guide]。

**增量构建再安装**

```bash
cmake --build "$pcl_build" --parallel 4 &&
  cmake --install "$pcl_build"
```

**只更新 common 模块**

```bash
cmake --build "$pcl_build" --target pcl_common --parallel 4 &&
  cmake --install "$pcl_build" --component pcl_common
```

- 其他模块按实际目标名选择，例如 `pcl_sample_consensus`。首次完整安装同时准备 `pclconfig` 和所需模块。若依赖模块也有变化，更新对应库和安装。修改公开布局、接口或 Eigen 对齐时，重编所有受影响的库与使用方[^compile-guide]。

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录。两条路径只对应这套 PCL 的构建副本与安装，原始源码、第三方依赖和日志仍可用于复核。

```bash
rm -rf -- "<workbench>/build/pcl/rvv" \
  "<workbench>/env/pcl/install/rvv"
```

- 再按[首次构建](#首次构建)重新预览、复制、应用补丁、构建和安装。

## 局部测试的使用范围

- 这是一套 RVV 共享支撑。局部测试可将被测模板或 cpp 编入两侧测试，再复用同一支撑安装。普通侧 `compiler-auto-vec` 允许编译器自动向量化，编译优化级别、指令集、位宽和 Eigen 配置相同，显式侧额外定义 `__RVV10__`。测量范围按实际编入并核对过的实现确定[^compile-guide]<sup>,</sup>[^test-policy]。
- 使用源码头时，可选择原始仓库或已应用 RANSAC 补丁的构建副本，或直接配套读取安装头。测试 cpp 和库含同名符号时，结合链接及加载来源核对调用[^compile-guide]。

## 构建后的验收

1. 核对模块摘要、`CMakeCache.txt` 和 `compile_commands.json`。检查实际源码副本、工具链、ISA、RVV/Eigen 宏、LZ4 include 和前置依赖[^pcl-entry]。
2. 检查副本及安装的 RANSAC 指令、原始树的指令、三处复制头及 OpenMP 参数。使用 OpenMP 的模块可能依赖目标 libgomp，测试自己编译带 OpenMP 的模板时核对 `-fopenmp`[^warnings]。
3. 检查安装头和生成配置、共享库和包导出。头文件接口模块以头及包配置为验收位置。读取代表库的 ELF（可执行与可链接格式）信息。

```bash
"${cross_prefix}readelf" -h -A "$pcl_install/lib/libpcl_common.so"
```

```bash
"${cross_prefix}readelf" -d "$pcl_install/lib/libpcl_common.so"
```

- 运行最小调用核对实际使用的安装头和目标库。部署或搬移安装前缀时，结合 ELF 的 NEEDED、RPATH/RUNPATH 和目标系统库路径检查。QEMU（仿真器）用于正确性，性能证据在真实目标硬件采集[^compile-guide]<sup>,</sup>[^test-policy]。

## 参考资料

[^pcl-entry]: [PCL 构建脚本的依赖、模块和编译选项](../../../util/env/pcl/build_rvv.sh)
[^ransac-patch]: [只应用于源码副本的 RANSAC 指令补丁](../../../util/env/pcl/patch/ransac-master-to-masked.patch)
[^common-build]: [公共路径检查、源码复制和 CMake 三阶段](../../../util/env/common.sh)
[^compile-guide]: [PCL 测试的模板编译、共享库与符号绑定](compilation.md)
[^warnings]: [PCL 编译告警与 OpenMP 指令核对](warnings.md)
[^command-wrapper]: [终端阶段结果、完整日志与退出状态](../../../util/env/command.sh)
[^test-policy]: [正确性验证和性能采样边界](../../../.agents/skills/pcl-workbench-validation/SKILL.md#性能测量与测试接入)
