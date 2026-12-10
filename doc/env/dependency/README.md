# 依赖环境与构建顺序

- 先确定所需的目标架构依赖，再按顺序逐项预览、构建和验收。已有安装通过本次检查时，可以直接提供给下游。
- 通用入口使用工作台相对路径。已有本机命令时，可从同目录的 `<库名>.local.md` 取实际路径。PCL 的本机参数在 `doc/env/pcl/rvv.local.md`。

## 构建顺序

| 顺序 | 构建入口 | 前置安装 | 提供的能力 |
| --- | --- | --- | --- |
| 1 | [LZ4](lz4.md) | 交叉工具链 | FLANN 压缩支撑 |
| 2 | [zlib](zlib.md) | 交叉工具链 | Boost Iostreams、libpng 和 HDF5 的压缩支撑 |
| 3 | [Eigen](eigen.md) | 交叉工具链 | PCL 的矩阵、向量和模板头 |
| 4 | [Boost](boost.md) | zlib | 全量头与 PCL 所需组件 |
| 5 | [HDF5](hdf5.md) | zlib | HDF5 C、C++ 和高层文件接口 |
| 6 | [libpng](libpng.md) | zlib | PCL io 的 PNG 支持 |
| 7 | [FLANN](flann.md) | LZ4 | PCL kdtree 和 search 的查询支撑 |
| 8 | [GoogleTest](gtest.md) | 交叉工具链 | 工作台正确性用例的框架 |

- LZ4、zlib、Eigen、Boost、FLANN 和 libpng 是这套 PCL 安装的必要输入。相应安装就绪后，可[构建 PCL RVV 支撑库](../pcl/rvv.md)。HDF5 用于文件客户端，GoogleTest 用于独立测试[^pcl-build]。

## 文件、工具与目录

| 位置 | 职责 |
| --- | --- |
| `util/env/dependency/` | 各 `build_<name>.sh` 保存自己的构建选项和需要的补丁 |
| `env/dependency/src/<source>/` | 作为只读输入提供原始源码 |
| `build/dependency/<name>/` | 写入缓存、目标文件及需要的源码副本或宿主构建引擎 |
| `env/dependency/install/<name>/` | 提供下游使用的安装头、库和包配置 |
| `log/dependency/<name>/{preview,build}.log` | 调用者可用 `tee` 保存的命令预览和状态摘要 |
| `log/build/<package>/<run_id>/` | 命令包装器保存的完整阶段输出，包括编译告警。目录名取入口的 `package` 值 |

- 宿主准备 Bash、CMake、GNU Make、realpath、Python 3.11 或更新版本和 RISC-V Linux 工具链。按脚本需要提供 gcc、g++、ar、ranlib 及目标系统根目录（sysroot）。保存摘要用 tee，复制源码用 tar，FLANN 还需 pkg-config 和 patch，libpng 需 awk，Boost 引擎需宿主 g++。用 QEMU（仿真器）检查安装后的目标程序[^common-build]<sup>,</sup>[^flann-build]<sup>,</sup>[^png-build]<sup>,</sup>[^boost-build]。
- 正式构建通过公共命令工具显示阶段状态。[安装终端库](../../topic/console/tutorial.md#工作台安装)后可使用所有入口。六项依赖共用 `util/env/common.sh` 的参数和交叉配置。LZ4 与 zlib 使用各自的 CMake 参数，正式阶段同样交给 `util/env/command.sh`[^common-build]<sup>,</sup>[^lz4-build]<sup>,</sup>[^zlib-build]<sup>,</sup>[^command-wrapper]。
- 首次构建和安装使用两个尚未存在的路径，空目录和悬空软链接也视为已存在。两个输出目录彼此分离，也与源码树分离。`DESTDIR` 为空时安装到指定前缀。相对参数以调用时的目录为基准[^common-build]<sup>,</sup>[^lz4-build]<sup>,</sup>[^zlib-build]。
- Boost 的 Jam（构建配置语言）路径拒绝换行、回车、`$`、反引号、双引号和 `@(`。宿主编译器的可执行文件路径须无空白[^boost-build]。

## 输入来源与更新

**预览与依赖搜索**

- 预览检查输入和路径，并展示准备、配置、编译和安装命令。共用交叉配置层查询编译器的 sysroot。LZ4、zlib 则打印自己的 CMake 三阶段命令。需要先安装的依赖若缺少标记文件，预览也会报告缺项[^common-build]<sup>,</sup>[^lz4-build]<sup>,</sup>[^zlib-build]。
- 共用 CMake 层将库、头和包的搜索限定到指定依赖前缀及 sysroot，程序查找使用宿主工具。pkg-config 的搜索目录单独传入。FLANN 还固定 LZ4 库路径[^common-build]<sup>,</sup>[^flann-build]。

**什么时候复用缓存**

- FLANN、libpng 和 PCL 的入口各自准备构建副本。FLANN 的半径接口和包配置补丁作用于副本。libpng 的旧生成头在复制时排除。更新原始源码、补丁或复制选项后，再准备对应副本[^flann-build]<sup>,</sup>[^png-build]<sup>,</sup>[^pcl-build]。
- Eigen、HDF5 和 GoogleTest 按原始源码配置独立构建目录。Boost 复制宿主构建引擎，生成 b2，再用原始 Boost 源码和外置构建目录编译目标库[^eigen-build]<sup>,</sup>[^hdf5-build]<sup>,</sup>[^gtest-build]<sup>,</sup>[^boost-build]。
- 已有有效 CMake 缓存时，可增量编译并同步安装。Boost 可重用同一配置的 b2 install 命令。更换工具链、指令集、二进制调用约定（ABI）或缓存来源不明时，按各页的彻底重建流程处理。构建失败后先通过保留的日志找出出错阶段。

## 清理与重新构建

- 各页的“清理后重新构建”只处理本库的 `build/dependency/<name>/` 和 `env/dependency/install/<name>/`。需要彻底重建时核对这两个路径，再照同页首次构建执行。原始源码、其他依赖和日志供后续复用或排查。
- Boost 的宿主 b2、Jam 配置及缓存位于自己的构建目录，首次入口会重新生成。FLANN、libpng 的工作副本也随构建目录重制。上游版本、ABI 或公开接口变化后，沿表中的依赖关系更新受影响的下游[^boost-build]<sup>,</sup>[^flann-build]<sup>,</sup>[^png-build]。

## 构建后的验收

1. 看配置和阶段日志，核对源码、工具链、指令集、ABI、编译参数、启用项和包搜索来源。
2. 核对安装头、共享库和静态库、CMake 或 pkg-config 导出。对二进制查看 ELF（可执行与可链接格式）的架构和动态依赖。Eigen 按头和消费程序的编译条件检查。
3. 用相应接口链接最小程序，在目标环境或 QEMU 中核对功能、返回值及运行时实际加载的库。

- 当前安装首先供本地交叉构建。FLANN 的导出和部分 `.pc`、运行时搜索路径可能记录本次绝对位置。移动安装树或部署板卡时，核对导出配置、动态依赖和加载路径[^flann-build]<sup>,</sup>[^common-build]。

## 参考资料

[^pcl-build]: [PCL 入口检查的依赖前缀及模块开关](../../../util/env/pcl/build_rvv.sh)
[^common-build]: [公共路径检查、交叉配置和依赖搜索](../../../util/env/common.sh)
[^flann-build]: [FLANN 工作副本、补丁和 LZ4 查找](../../../util/env/dependency/build_flann.sh)
[^png-build]: [libpng 工作副本、awk 与 zlib 配置](../../../util/env/dependency/build_libpng.sh)
[^boost-build]: [宿主 b2、Jam 路径检查及 Boost 组件安装](../../../util/env/dependency/build_boost.sh)
[^lz4-build]: [LZ4 独立 CMake 构建和预览](../../../util/env/dependency/build_lz4.sh)
[^zlib-build]: [zlib 独立 CMake 构建和预览](../../../util/env/dependency/build_zlib.sh)
[^command-wrapper]: [公共命令执行、阶段日志和退出处理](../../../util/env/command.sh)
[^eigen-build]: [Eigen 独立构建与头文件安装](../../../util/env/dependency/build_eigen.sh)
[^hdf5-build]: [HDF5 与目标 zlib 的构建选项](../../../util/env/dependency/build_hdf5.sh)
[^gtest-build]: [GoogleTest 与 GoogleMock 的安装入口](../../../util/env/dependency/build_gtest.sh)
