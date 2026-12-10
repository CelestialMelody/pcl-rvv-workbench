// 目标板卡的 C++ 计时器。输入为迭代次数和每轮要执行的操作，返回区间总纳秒数。
// 在预热前构造 HardwareTimer，完成环境检查后调用 elapsed_ns(iterations, operation)。
// 文件说明：doc/mirror/util/lib/cpp/perf/timer.hpp.md
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace workbench::perf {
namespace detail {
inline std::string_view
trim(std::string_view s)
{
  const auto first = s.find_first_not_of(" \t\r");
  return first == s.npos ? std::string_view{} :
                           s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
}

inline void
check_cpu(std::istream& cpuinfo)
{
  bool riscv = false;
  std::string line;
  while (std::getline(cpuinfo, line)) {
    const auto colon = line.find(':');
    if (colon == line.npos)
      continue;
    const std::string_view entry(line);
    const auto key = trim(entry.substr(0, colon));
    const auto value = trim(entry.substr(colon + 1));
    // qemu-riscv64 linux-user 在每个 hart 的 uarch 字段报告 qemu。
    if (key == "uarch" && value == "qemu")
      throw std::runtime_error("QEMU measurement is disabled; use --check");
    if (key == "isa" && (value.rfind("rv64", 0) == 0 || value.rfind("rv32", 0) == 0))
      riscv = true;
  }
  if (!cpuinfo.eof() || !riscv)
    throw std::runtime_error("measurement requires an identifiable RISC-V Linux target CPU");
}
} // namespace detail

class HardwareTimer {
public:
  HardwareTimer()
  {
    if (std::getenv("PCL_WORKBENCH_QEMU"))
      throw std::runtime_error("QEMU measurement is disabled; use --check");
    std::ifstream cpuinfo("/proc/cpuinfo");
    detail::check_cpu(cpuinfo);
    // QEMU virt 系统机通过 Linux 设备树报告板型。linux-user 由 CPU 检查覆盖。
    std::ifstream model("/sys/firmware/devicetree/base/model");
    std::string board;
    if (std::getline(model, board, '\0') &&
        (board.find("qemu") != board.npos || board.find("QEMU") != board.npos))
      throw std::runtime_error("QEMU measurement is disabled; use --check");
  }

  template <typename Operation>
  std::chrono::nanoseconds::rep elapsed_ns(std::size_t iterations, Operation operation) const
  {
    const auto start = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < iterations; ++i)
      operation();
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
  }
};
} // namespace workbench::perf
