// 四项 xyz 读写测量共用的检查、计时和 JSON 样本入口。
// 各程序传入测量 ID、数据类型和可用方法。目标硬件使用 --measure，QEMU 使用 --check。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/include/xyz_bench.hpp.md
#pragma once

#include "xyz_data.hpp"
#include <perf/timer.hpp>
#include <charconv>
#include <exception>

namespace xyz_bench {
template <class Data>
struct Method {
  std::string_view name;
  typename Data::Kernel kernel;
};

// 各构建侧都通过同类函数指针调用热函数，保持计时入口一致。
template <class Data>
__attribute__((noipa)) bool
measure(std::string_view benchmark, const Method<Data>& method, std::size_t points,
        std::size_t iterations, std::size_t round, std::size_t warmup,
        std::string_view point_type)
{
  const workbench::perf::HardwareTimer timer;
  Data data(points);
  for (std::size_t i = 0; i < warmup; ++i)
    data.run(method.kernel);
  if (warmup != 0 && !data.correct(method.name))
    return false;
  data.reset_output();
  const auto elapsed = timer.elapsed_ns(iterations, [&] { data.run(method.kernel); });
  if (!data.correct(method.name))
    return false;
  if (elapsed <= 0) {
    std::cerr << "empty timing interval: increase ITERATIONS\n";
    return false;
  }
  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method.name
            << "\",\"round\":" << round << ",\"points\":" << points
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed;
  if constexpr (Data::record_index_context)
    data.write_sample_context(std::cout, point_type);
  std::cout << "}" << std::endl;
  return std::cout.good();
}

inline bool
parse_count(std::string_view text, std::size_t& value)
{
  const auto end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, value);
  return parsed.ec == std::errc{} && parsed.ptr == end;
}

template <class Data, std::size_t NumMethods>
int
run(std::string_view benchmark, int argc, char** argv, const Method<Data> (&methods)[NumMethods],
    std::string_view point_type = {})
try {
  const std::string_view option = argc > 1 ? std::string_view(argv[1]) : std::string_view{};
  if (argc == 2 && option == "--check") {
    for (const auto& method : methods) {
      for (const auto n : {0, 1, 16, 37}) {
        Data data(n);
        data.run(method.kernel);
        if (!data.correct(method.name))
          return 1;
      }
      std::cout << "checked method=" << method.name << " points=0,1,16,37 fields=x,y,z\n";
    }
    return 0;
  }
#if defined(__RVV10__)
  if (argc == 2 && option == "--vlen") {
    std::size_t vlen_bytes;
    // 直接读取实际 CSR，保留编译器固定 VLEN 与硬件读数的区别。
    asm volatile("csrr %0, vlenb" : "=r"(vlen_bytes));
    std::cout << vlen_bytes * 8 << '\n';
    return std::cout.good() ? 0 : 1;
  }
#endif
  if (argc >= 5 && argc <= 7 && option == "--measure") {
    std::size_t points = 0, iterations = 0, round = 1, warmup = 1;
    if (parse_count(argv[3], points) && points > 0 && points <= max_points &&
        parse_count(argv[4], iterations) && iterations > 0 &&
        (argc < 6 || (parse_count(argv[5], round) && round > 0)) &&
        (argc < 7 || parse_count(argv[6], warmup))) {
      for (const auto& method : methods) {
        if (method.name == argv[2])
          return measure(benchmark, method, points, iterations, round, warmup, point_type) ? 0 : 1;
      }
    }
  }

  const bool help = argc == 2 && option == "--help";
  auto& stream = help ? std::cout : std::cerr;
  stream << "Usage: bench_" << benchmark << " --check | --measure METHOD POINTS ITERATIONS [ROUND [WARMUP]]\n";
#if defined(__RVV10__)
  stream << "       bench_" << benchmark << " --vlen\n";
#endif
  stream << "Methods:";
  for (const auto& method : methods)
    stream << ' ' << method.name;
  stream << "\nPOINTS: 1.." << max_points << "\nITERATIONS and ROUND: positive integers (default round: 1)\n"
         << "WARMUP: untimed traversals before each sample, including 0 (default: 1)\n"
         << "Use --check on QEMU. Run --measure on the physical target board.\n";
  return help ? 0 : 2;
}
catch (const std::exception& error) {
  std::cerr << "bench_" << benchmark << ": " << error.what() << '\n';
  return 1;
}
} // namespace xyz_bench
