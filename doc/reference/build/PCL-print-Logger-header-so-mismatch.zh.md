# Logger 头文件与共享库错配

- 更新或变基 PCL 源码后，如果程序链接时报 `pcl::console::Logger` 未定义，先[核对编译输入与加载来源](../../env/pcl/compilation.md#编译与加载来源检查)。确认源码头文件声明的接口由实际链接的 `libpcl_common.so` 提供。
- 以下用一个二维卷积程序说明间接包含头文件也可能触发链接错误。

## 错误与调用链

```text
undefined reference to `pcl::console::Logger::getInstance()'
undefined reference to `pcl::console::Logger::print(pcl::console::LogRecord const&)'
```

- 源码的 `common/include` 排在安装头文件目录前时，编译器优先采用源码树里的 `pcl/console/print.h`。用对象对应的依赖文件确认实际包含路径。
- 二维卷积代码可经 `pcl/2d/convolution.h`、`pcl/filters/filter.h` 和 `pcl/common/io.h` 引入 `pcl/common/impl/io.hpp`。其中的 `PCL_ERROR` 等宏按新头文件展开为 `Logger` 调用。
- 新的重定向日志接口同时改变了 `common/include/pcl/console/print.h` 和 `common/src/print.cpp`。使用新头文件编译、链接到仍由旧源码生成的 `libpcl_common.so` 时，库无法解析新符号。头文件与库应使用同一次构建或相同的接口约定[^pcl-logger-commit]<sup>,</sup>[^pcl-logger-pr]。

## 恢复与验证

1. 从与头文件一致的源码[更新或重装 `pcl_common`](../../env/pcl/compilation.md#更新-pcl-模块库)，让安装前缀与消费者所用路径一致。
2. 重新编译并链接原先失败的程序，核对对象记录的头文件路径和链接命令中的库路径。工作台的编译命令和依赖文件位置见[构建产物](../../../topic/common/rvv-point-kernel/doc/run-command.md#产物与定位)。
3. 链接成功后，确认运行时加载的是同一安装中的共享库。[编译与加载来源检查](../../env/pcl/compilation.md#编译与加载来源检查)

## 参考资料

[^pcl-logger-commit]: [历史分支的 Logger 接口变更 da4c408](https://github.com/CelestialMelody/pcl/commit/da4c40873dfbc9f4d27c477cbf63d42cb18b249a)
[^pcl-logger-pr]: [PCL 上游变更 #6244](https://github.com/PointCloudLibrary/pcl/pull/6244)
