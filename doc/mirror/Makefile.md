# 工作台 Make 入口

## 选择主题

- 从工作台根目录运行。入口先确定工作台根路径，按以下顺序包含默认配置、本机覆盖和环境解析规则。`-include` 允许本机配置缺失[^root-make]。

```makefile
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
include $(ROOT)/config/default.mk
-include $(ROOT)/config/local.mk
include $(ROOT)/mk/env.mk
```

- 根入口从实际存在的 `topic/*/*/Makefile` 和 `topic/*/*/*/Makefile` 得到候选。`TOPIC` 取相对于 `topic/` 的主题目录，校验通过后载入其 Makefile。空值、多个名称和未知名称在载入主题前报错，并列出候选[^root-make]<sup>,</sup>[^topic-make]。

## 查看操作

- 默认目标是 `help`。下面显示所选主题、公共目标和主题补充的 `TOPIC_HELP`。查看帮助只需要 GNU Make 和 Bash[^root-make]<sup>,</sup>[^topic-make]。

```bash
make help TOPIC=common/rvv-point-kernel
```

- 主题组织 `list-tests` 和 `verify`，共享规则提供 `check-config` 和 `build`。按[配置与预览](../../README.md#配置与预览)准备工具和输入，按[产物与定位](../../README.md#产物与定位)查找构建与验证结果[^shared-rules]<sup>,</sup>[^topic-config]。
- 根入口使用 Bash 执行配方，开启失败即停和管道失败检测，并以 `.NOTPARALLEL` 串行调度。配方失败且目标文件发生变化时，`.DELETE_ON_ERROR` 让 Make 删除该目标[^root-make]。

## 参考资料

[^root-make]: [工作台根 Makefile 的配置、主题校验与帮助](../../Makefile)
[^topic-make]: [点字段主题的测试入口与帮助](topic/common/rvv-point-kernel/Makefile.md)
[^shared-rules]: [共享构建规则与产物](mk/topic.mk.md)
[^topic-config]: [主题配置的读取顺序与字段](../config/topic-build.md)
