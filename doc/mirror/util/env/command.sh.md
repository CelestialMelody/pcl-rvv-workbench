# 构建命令与日志

- 构建入口设置 `package`、`dry_run` 后调用 `init_command_output`。依赖和 PCL 脚本再用 `run_command PHASE COMMAND ARG...` 交给公共命令工具执行各阶段[^wrapper]<sup>,</sup>[^runner]。

## 初始化

- 解释器优先取 `PYTHON`，未指定时优先用工作台的 `.venv/bin/python`，否则用 `python3`。初始化检查 Python 版本至少为 3.11，并用 `--check-config` 检查终端设置[^wrapper]。
- 首次运行前[安装终端库](../../../topic/console/tutorial.md#工作台安装)。初始化计算运行编号和日志路径，真实阶段开始时才创建日志目录[^wrapper]<sup>,</sup>[^runner]。

## 阶段与日志

- 例如 `run_command configure cmake -S source -B build/demo` 在公共工具中使用 `build` 阶段和 `<package>/configure` 对象。`run_command()` 的分支将预览和真实阶段的参数分开[^wrapper]。

```bash
  local options=(--phase build --label "$package/$phase")
  if ((dry_run)); then
    options+=(--dry-run)
  else
    command_counter=$((command_counter + 1))
    printf -v log_file '%s/%03d-%s.log' "$command_log_root" "$command_counter" "$phase"
    options+=(--log "$log_file")
  fi
```

- 真实调用的完整阶段输出默认写到 `log/build/<package>/<run_id>/<NNN>-<phase>.log`。`WB_BUILD_LOG_ROOT` 可替换日志根目录，运行编号仍追加在末尾。`finish_command_output` 在真实构建完成后显示安装位置和完整日志目录[^wrapper]。
- 预览只向终端输出命令。在工作台根目录可用下面的命令检查参数输出[^runner]。

```bash
.venv/bin/python -B util/command/run.py \
  --phase build \
  --label demo/configure \
  --dry-run \
  -- cmake -S source -B build/demo
```

## 退出与中断

- 输入或初始化配置错误返回 `2`。已启动命令的失败映射为 `1`，成功为 `0`，SIGINT 和 SIGTERM 分别为 `130` 和 `143`[^wrapper]。
- Bash 将中断转发给正在运行的公共工具并等待。公共工具负责清理实际命令所在的进程组、记录输出并报告阶段结果[^wrapper]<sup>,</sup>[^runner]。

## 参考资料

[^wrapper]: [Bash 适配层的初始化、阶段参数与退出状态](../../../../util/env/command.sh)
[^runner]: [公共命令工具的预览、日志与进程组处理](../../../../util/command/run.py)
