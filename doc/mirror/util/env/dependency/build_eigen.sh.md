# Eigen 安装脚本

- `build_eigen.sh` 读取原始源码，用独立的 CMake 构建目录安装 Eigen 头文件和包配置。先[准备首次安装的参数](../../../../env/dependency/eigen.md#首次构建)[^entry]<sup>,</sup>[^common]。
- 在工作台根目录查看入口参数。

```bash
bash util/env/dependency/build_eigen.sh --help
```

## 包位置

- `wb_init` 检查源码根、`Eigen/Core`、`Eigen/Version` 和 CMake 包模板。入口关闭测试、文档、演示及 BLAS/LAPACK，保留 CMake 和 pkg-config 包。以下为 `cmake_options` 中的包配置[^entry]。

```bash
  -DEIGEN_BUILD_CMAKE_PACKAGE=ON
  -DEIGEN_BUILD_PKGCONFIG=ON
  "-DINCLUDE_INSTALL_DIR:PATH=$install_dir/include/eigen3"
  "-DCMAKEPACKAGE_INSTALL_DIR:PATH=$install_dir/share/eigen3/cmake"
  "-DPKGCONFIG_INSTALL_DIR:PATH=$install_dir/share/pkgconfig"
```

- 三项以带类型的绝对路径传给 CMake，上游再换算为安装前缀下的位置，从而避免缓存将相对路径展开到调用目录。下游用 `Eigen3_DIR` 选择本次包配置，导入目标 `Eigen3::Eigen` 向调用者提供头文件目录[^entry]<sup>,</sup>[^install-guide]。

## 编译生效

- `wb_cmake "$source_dir"` 执行配置、构建和安装。RVV（RISC-V 向量扩展）后端及向量长度设置在 PCL 或应用编译包含 Eigen 头文件的目标时生效。安装后可[核对包路径和消费编译](../../../../env/dependency/eigen.md#检查安装与运行)[^entry]<sup>,</sup>[^pcl-config]。

## 参考资料

[^entry]: [Eigen 安装入口的标记文件、开关和安装目录](../../../../../util/env/dependency/build_eigen.sh)
[^common]: [CMake 公共配置与执行阶段](../common.sh.md)
[^install-guide]: [Eigen 安装后的头文件和包目录](../../../../env/dependency/eigen.md#配置与产物)
[^pcl-config]: [PCL 入口传给 Eigen 的编译定义](../pcl/build_rvv.sh.md#rvv-与-openmp)
