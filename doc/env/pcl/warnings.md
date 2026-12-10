# PCL 构建告警说明

- 从对应调用的 configure、build 和 install 阶段日志判断构建结果。下面记录已审查的点数据复制告警、OpenMP 指令改名和两项配置提示。运行用例还要根据实际输入检查正确性[^entry]<sup>,</sup>[^install-guide]。

## 保留四条点数据复制告警

- 已审查的 `-Wstringop-overread` 来自 KdTree 最近邻和半径查询。Boundary 与 Label 两种类型各出现两次，通过 `point_representation.h` 的通用点表示按运行时维数复制。

| 类型 | 对象大小 | 默认维数 | 默认复制长度 |
| --- | ---: | ---: | ---: |
| Boundary | 1 字节 | 0 | 0 字节 |
| Label | 4 字节 | 1 | 4 字节 |

- GCC 在“至少复制两个 float”的分支报告可能读取 8 字节或更多。表中的默认维数分别为 0 和 1，默认路径在更短的复制分支。现有核对支持编译器静态范围分析提示的解释。自定义点表示时，实际维数仍须与存储容量匹配，维数过大可能发生真实越界。
- 当前入口保留点数据复制实现。这版 `std::copy` 形式来自上游对较早 `copy_n` 写法的调整。模板批量实例化产生的告警与具体业务实际执行的输入需要分别记录[^copy-change]<sup>,</sup>[^entry]。

## 编译告警设置

- 入口采用编译器默认级别，实际编译选项中未加 `-w`、`-Wno-*`、`-Wall` 或 `-Wextra`。`PCL_WARNINGS_ARE_ERRORS=OFF` 保留告警原有级别。编译错误仍按错误处理[^entry]。
- 第三方依赖以 `-isystem` 进入实际编译命令，按编译器系统头规则处理诊断。`-fno-strict-aliasing` 用于调整别名优化。用所选构建目录的 `compile_commands.json` 核对这次编译[^install-guide]。

## OpenMP 改名已生效

- 入口仅对构建副本应用 RANSAC 指令补丁。原始树使用 `master`，副本和安装的 `ransac.hpp` 使用不带 `filter` 的 `masked`。点数据复制头在三处保持同一内容[^entry]<sup>,</sup>[^patch]。
- OpenMP 5.1 将 `master` 标为已弃用，`masked` 在这个用法下提供对应行为。核对配置中的 `WITH_OPENMP=ON` 与实际命令里的 `-fopenmp`，再检查目标程序的运行库依赖[^openmp]<sup>,</sup>[^install-guide]。

## CMake 的两项提示

- 公共配置传入 `CMAKE_EXPORT_PACKAGE_REGISTRY`，当前 PCL 配置不使用包注册导出功能。
- 公共配置传入 `CMAKE_INSTALL_LIBDIR`，该入口的 PCL 安装目录由 `LIB_INSTALL_DIR=lib` 决定。两项提示在配置日志中保留以供核对[^common]<sup>,</sup>[^entry]。

## 参考资料

[^entry]: [PCL 入口使用的编译、诊断和安装参数](../../../util/env/pcl/build_rvv.sh)
[^install-guide]: [PCL 安装产物与构建验收位置](rvv.md#构建后的验收)
[^copy-change]: [上游对点数据复制写法的变更](https://github.com/PointCloudLibrary/pcl/commit/fa3da0b10198199d913e4231db996e7570209c2a)
[^patch]: [RANSAC 源码副本的单行指令补丁](../../../util/env/pcl/patch/ransac-master-to-masked.patch)
[^openmp]: [OpenMP 5.1 的 masked 指令与 master 弃用说明](https://www.openmp.org/spec-html/5.1/openmpse16.html)
[^common]: [公共 CMake 配置与包注册选项](../../../util/env/common.sh)
