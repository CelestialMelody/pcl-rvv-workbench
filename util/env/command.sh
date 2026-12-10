#!/usr/bin/env bash
# 用途：把构建阶段交给公共命令工具，统一日志与退出约定。
# 输入：调用方的 package、dry_run；输出：状态和 log/build 下的完整阶段日志。
# 使用：source 后调用 init_command_output，再调用 run_command PHASE COMMAND ARG...。
# 文件说明：doc/mirror/util/env/command.sh.md

command_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
command_python=${PYTHON:-python3}
if [[ -z "${PYTHON:-}" && -x "$command_root/.venv/bin/python" ]]; then
  command_python="$command_root/.venv/bin/python"
fi

command_input_error() {
  "$command_python" -B "$command_root/util/command/status.py" fail input "${package:-build}" --detail "$*" >&2 || true
  exit 2
}

init_command_output() {
  command -v "$command_python" >/dev/null || { printf 'Python 3.11 or newer is required\n' >&2; exit 2; }
  "$command_python" -c 'import sys; sys.exit(sys.version_info < (3, 11))' || {
    printf 'Python 3.11 or newer is required\n' >&2; exit 2;
  }
  # 先区分工具配置错误与真实子命令退出 2，后者仍按构建失败映射为 1。
  "$command_python" -B "$command_root/util/command/run.py" --phase build --label "$package" --check-config || exit 2
  active_pid=
  command_counter=0
  # 这里只计算日志目录；预览和参数检查均不创建目录。
  command_log_root="${WB_BUILD_LOG_ROOT:-$command_root/log/build/$package}/$(date -u +%Y%m%dT%H%M%S)-$$"
  trap 'forward_command_signal 130' INT
  trap 'forward_command_signal 143' TERM
}

forward_command_signal() {
  local code=$1
  trap '' INT TERM
  # Python 是命令组的唯一清理者，Bash 只转发信号并等待它收尾。
  if [[ -n "$active_pid" ]]; then
    if ((code == 130)); then kill -INT "$active_pid" 2>/dev/null || true
    else kill -TERM "$active_pid" 2>/dev/null || true; fi
    wait "$active_pid" 2>/dev/null || true
  else
    "$command_python" -B "$command_root/util/command/status.py" warn build "$package" --detail interrupted
  fi
  exit "$code"
}

run_command() {
  local phase=$1 result log_file
  shift
  local options=(--phase build --label "$package/$phase")
  if ((dry_run)); then
    options+=(--dry-run)
  else
    command_counter=$((command_counter + 1))
    printf -v log_file '%s/%03d-%s.log' "$command_log_root" "$command_counter" "$phase"
    options+=(--log "$log_file")
  fi
  "$command_python" -B "$command_root/util/command/run.py" "${options[@]}" -- "$@" &
  active_pid=$!
  if wait "$active_pid"; then result=0; else result=$?; fi
  active_pid=
  case "$result" in
    0|130|143) return "$result" ;;
    *) return 1 ;;
  esac
}

finish_command_output() {
  if ((!dry_run)); then
    "$command_python" -B "$command_root/util/command/status.py" ok base "$package" --path "$install_dir"
    "$command_python" -B "$command_root/util/command/status.py" info build "$package" --path "$command_log_root"
  fi
}
