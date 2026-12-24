# Make 路径与工具解析

## 路径与可执行文件

- 根 Makefile 载入默认配置和本机覆盖后，包含 `mk/env.mk`。以下两个函数承担路径字段与工具字段的解析[^make-env]<sup>,</sup>[^root-make]。

```makefile
root_path = $(if $(filter /%,$(1)),$(1),$(ROOT)/$(1))
tool_path = $(if $(findstring /,$(1)),$(call root_path,$(1)),$(1))
```

- `QEMU=qemu-riscv64` 将工具名称交给 `PATH` 查找。若设为 `QEMU=tools/qemu-riscv64`，解析结果为工作台根下的 `tools/qemu-riscv64`。普通路径变量如 `PCL_SOURCE` 使用 `root_path`。公共命令通过 `sh_quote` 将单个值作为一个 Shell 参数传递[^make-env]<sup>,</sup>[^build-config]。
- `CXX` 仍是 GNU Make 内置默认值时，选取 `CROSS_PREFIX` 加 `g++`。通过 `command -v` 找到的位置进入编译命令和对象依赖。`check-config` 检查编译器是否可执行[^make-env]<sup>,</sup>[^shared-build]。
- `PCL_OVERLAY_ROOT` 随程序实际构建根计算。主题在性能构建中切换到 `perf/` 后，生成的 PCL 文件也位于相应性能目录。[生成编译副本](pcl-overlay.mk.md)

## 编号与预览

- `REQUESTED_RUN_ID` 在生成默认编号前保存调用方输入，供板卡报告、重绘和定位区分显式编号与最近一次尝试。未指定编号时，本次 Make 解析生成一个 UTC 时间编号，固定在 `RUN_ID`，并据此组成 `TOPIC_LOG_ROOT`[^make-env]<sup>,</sup>[^board-targets]。
- `DRY_RUN` 取 `0` 时执行真实规则，取 `1` 时将 `--dry-run` 传给命令执行器，其他值在解析时出错。可从[配置与预览](../../../README.md#配置与预览)查看执行入口[^make-env]<sup>,</sup>[^command-runner]。
- `PUBLISH_REPORT=1` 在 `plot` 目标执行时传入 `--publish-report`。[发布板卡证据](../../output/perf.md#发布板卡证据)

## 离线命令的版本参数

`REQUESTED_VERSION_KEYS` 在读取主题默认值之前记下调用方设置的版本变量名。主题的 `board_use` 调用 `board_replay`，第一个参数是本题的版本变量名，第二个可选参数列出允许发布的版本。

例如只给出运行号时，`$(call board_replay,COUNT_VERSION,$(COUNT_CURRENT_VERSION) pcl)` 依次把 `COUNT_VERSIONS` 中可配对的版本代入 `board_log_root`，传入各自的 `--version-root`。这些版本可以共用同一目录。显式选择版本时只查该版本的目录。绘图启用发布时，`--publish-versions` 让[离线入口](../util/lib/python/perf/workflow.py.md#核对批次版本)按实际版本判断附件范围。

## 参考资料

[^make-env]: [环境路径、工具及预览变量的解析](../../../mk/env.mk)
[^root-make]: [根 Make 入口的包含顺序](../Makefile.md#选择主题)
[^build-config]: [构建路径字段、工具及默认值](../../config/topic-build.md)
[^shared-build]: [接受已解析工具和路径的共享构建规则](topic.mk.md)
[^board-targets]: [板卡入口取得显式运行编号的方式](../topic/common/rvv-point-kernel/perf/mk/board.mk.md)
[^command-runner]: [命令执行器的预览分支](../util/command/run.py.md#配置校验与预览)
