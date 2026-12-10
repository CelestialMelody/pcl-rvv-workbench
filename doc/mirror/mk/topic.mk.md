# 主题多源构建规则

## 选取每个模式的源

- 主题先声明 `PROGRAM_NAME`、`BUILD_MODES`、`PROGRAM_SOURCES`、头目录和所需文件及库，再包含共享规则。下面摘录源集合、对象名及输出目录的定义[^topic-rules]。

```makefile
binary = $(TOPIC_BUILD_ROOT)/$(1)/$(PROGRAM_NAME)
mode_sources = $(if $(filter undefined,$(origin PROGRAM_SOURCES_$(1))),$(PROGRAM_SOURCES),$(PROGRAM_SOURCES_$(1)))
source_key = $(basename $(notdir $(1)))
object = $(TOPIC_BUILD_ROOT)/$(1)/obj/$(call source_key,$(2)).o
```

- 例如点字段主题为 `compiler-auto-vec` 单独声明源集合，所以 `test_strided_load3.cpp` 只在 `rvv` 生成 `obj/test_strided_load3.o`。源文件名去掉目录和扩展名后用作对象键。每个模式各有对象目录，可以在不同模式编译同名的原文件与副本。某个模式的源集合为空或源文件重名时，Make 在解析阶段报错[^topic-rules]<sup>,</sup>[^point-make]。

## 检查与增量构建

- `check-config` 将输入路径、工具和输出目录传给配置检查程序。显式传入 `PCL_SOURCE=""` 时，首先报告该字段为空。`build` 记录每个对象的编译命令，执行时生成对象、头文件依赖 `.o.d` 和对应日志。解析时只有现有 `.o.command` 与当前命令匹配才载入旧的头依赖[^topic-rules]<sup>,</sup>[^input-check]<sup>,</sup>[^command-record]。
- 主题声明候选补丁时，Make 先准备 `pcl-overlay/`。要编译的副本 `.cpp` 是构建产物，配置检查先核对补丁和输入。[生成编译副本](pcl-overlay.mk.md)
- 链接也记录命令，其中保存当次对象集合。筛掉一个源后，链接命令变更并以剩余对象重链。对象、程序及命令记录保存在构建目录，编译和链接日志写入本次运行的日志目录[^topic-rules]<sup>,</sup>[^make-tutorial]。


## 验证程序

- 主题决定要执行的验证顺序和参数。共享 `run_program` 向 QEMU（指令集模拟器）传入目标系统根目录、CPU 参数、`PCL_WORKBENCH_QEMU=1` 和主题声明的运行库搜索路径，子进程输出交给公共日志工具。可选的第 4 个参数取 `log-only` 时，成功运行的完整输出写入日志，失败仍显示摘要[^topic-rules]<sup>,</sup>[^point-make]<sup>,</sup>[^command-runner]。
- 在配置好工具和输入的工作台根目录运行下例。`DRY_RUN=1` 检查输入和目标系统根目录，显示编译、链接和运行命令[^topic-rules]。

```bash
make verify TOPIC=common/rvv-point-kernel DRY_RUN=1
```

- 执行实际验证时，按[产物与定位](../../../README.md#产物与定位)打开本次输出。

## 参考资料

[^topic-rules]: [共享 Make 的对象、链接、配置检查及运行规则](../../../mk/topic.mk)
[^point-make]: [点字段主题声明的模式和验证入口](../topic/common/rvv-point-kernel/Makefile.md)
[^input-check]: [输入路径、工具及输出目录检查](../util/mk/check_inputs.py.md)
[^command-record]: [编译与链接命令记录的比较方式](../util/mk/record_command.py.md)
[^make-tutorial]: [逐文件编译、链接及头依赖的跨文件教程](../../topic/topic-make/tutorial.md)
[^command-runner]: [日志与子进程退出状态的处理](../util/command/run.py.md)
