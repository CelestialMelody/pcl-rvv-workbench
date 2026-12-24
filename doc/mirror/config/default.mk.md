# 主题构建默认值

## 读取顺序

- 根 Makefile 先读取本文件，再读取可选的 `config/local.mk`。`?=` 在变量尚未定义时赋默认值，允许环境和命令行提供值。本机文件可覆盖环境值。命令行赋值优先[^make-defaults]<sup>,</sup>[^root-make]<sup>,</sup>[^config-fields]。
- 默认值涵盖主题、源码与安装、工具、编译选项和输出位置。随后由 `mk/env.mk` 解析路径和工具，并固定本次运行的 `RUN_ID`[^make-defaults]<sup>,</sup>[^env-make]。

- `export BOARD_GLIBC_ROOT ?=` 将板端库目录传给 Python 采集器，空值沿用系统库。单次覆盖与验证见[板端运行库](../../config/topic-build.md#板端运行库)。

## 调整日志位置

- 当前的三个输出与执行默认值如下。路径随 `mk/env.mk` 从工作台根整理[^make-defaults]<sup>,</sup>[^env-make]。

```makefile
BUILD_ROOT ?= build/topic
LOG_ROOT ?= log/topic
DRY_RUN ?= 0
```

- 在已[配置构建工具与输入](../../../README.md#配置与预览)的工作台根执行下例。命令行覆盖仅对本次 Make 调用生效，实际验证的日志写入 `log/review/<topic>/<run_id>/`。字段含义及可选值见主题构建配置[^config-fields]。

```bash
make verify TOPIC=common/rvv-point-kernel LOG_ROOT=log/review
```

## 参考资料

[^make-defaults]: [构建的公共默认值](../../../config/default.mk)
[^root-make]: [根 Make 入口的配置载入顺序](../Makefile.md#选择主题)
[^env-make]: [路径、工具与运行编号解析](../mk/env.mk.md)
[^config-fields]: [构建配置字段与覆盖优先级](../../config/topic-build.md)
