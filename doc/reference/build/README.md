# 构建与环境参考

## 当前工作台

1. 已有 RISC-V 交叉工具链时，[按顺序构建依赖](../../env/dependency/README.md#构建顺序)，再[预览并安装 PCL](../../env/pcl/rvv.md#首次构建)。
2. 安装后[核对工具与文件位置](../../../README.md#配置与预览)，再[运行单项测试](../../../topic/common/rvv-point-kernel/doc/run-command.md#运行单项测试)。
3. 编译出错时先[查看当前构建的已知告警](../../env/pcl/warnings.md)。遇到共享库符号错误时，[核对编译输入与加载来源](../../env/pcl/compilation.md#编译与加载来源检查)。

## 研究记录

- 缺少工具链或模拟器时，查[GNU Toolchain、QEMU、Spike 的历史搭建方式](RISCV%20Environment%20Setup.zh.md)及最小 RVV 程序。
- 追查库版本、安装前缀与 CMake 参数，查[PCL 及八项依赖的原交叉编译流程](RISC-V%20PCL%20Cross-Compilation%20Guide.zh.md)。
- 看到 Eigen 关于 `cross3()`、`jacobiSvd()` 或 `eulerAngles()` 的告警，按[三个 Eigen 案例](PCL-Build-Warnings.zh.md)对照具体调用和修复。
- 看到 `pcl::console::Logger` 的未定义引用，按[头文件与安装库错配案例](PCL-print-Logger-header-so-mismatch.zh.md)追踪 include、宏展开和动态库。

## 复现路径

- 工具链与模拟器命令用 `<toolchain-prefix>`、`<qemu-prefix>` 和 `<spike-prefix>` 表示安装前缀。诸如 `/usr/local` 和 `~/.bashrc` 的通用路径按所用系统解释。
