# FPFH 加权的版本补丁

V0 是接入 RVV 前的普通加权。V1 保存从 V0 到现行 33 箱 RVV 实现的逐文件差异，显式模式从构建副本实例化公开入口。[版本命令](../doc/run-command.md#选择构建版本)

- `fpfh.h` 声明普通加权成员，供公开入口分流。[头文件补丁](v1/fpfh.h.patch)
- `impl/fpfh.hpp` 接入 33 箱 RVV 加权，保留既有普通加权公式。[实现头补丁](v1/fpfh.hpp.patch)
