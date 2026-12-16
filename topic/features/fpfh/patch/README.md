# FPFH 加权的版本补丁

普通加权（`TOPIC_VERSION=v0`）提供基线。33 箱 RVV 加权补丁（`TOPIC_VERSION=v1`）按文件保存相对普通加权的差异，显式模式从构建副本实例化公开入口。[版本命令](../doc/run-command.md#选择构建版本)

- `fpfh.h` 声明普通加权成员，供公开入口分流。[头文件补丁](v1/fpfh.h.patch)
- `impl/fpfh.hpp` 接入 33 箱 RVV 加权，保留既有普通加权公式。[实现头补丁](v1/fpfh.hpp.patch)
