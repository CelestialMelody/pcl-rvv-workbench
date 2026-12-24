// 仅由 make lmul-check 的性能程序引入。生成点号并在计时区间外逐次检查结果。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/include/lmul.hpp.md。
#pragma once

namespace study {

#if !defined(__RVV10__)
constexpr auto variant = "plain";
#elif defined(SPHERE_M1)
constexpr auto variant = "m1";
#else
constexpr auto variant = "m2";
#endif

void
run(std::string_view name, std::size_t points, std::size_t iterations = 0,
    std::size_t round = 0, std::size_t warmup = 0)
{
  using Order = xyz_bench::IndexOrder;
  Order order;
  if (name == "ascending")
    order = Order::ascending;
  else if (name == "shuffled")
    order = Order::shuffled;
  else if (name == "local_swap")
    order = Order::local_swap;
  else
    throw std::invalid_argument("unknown order");

  static_assert(sizeof(Point) == 16 && offsetof(Point, x) == 0 &&
                offsetof(Point, y) == 4 && offsetof(Point, z) == 8);
  const Input input(points, order);
  auto actual = input.call();
  input.require_count(actual);
  const auto& ids = *input.model.getIndices();
  const auto digest = xyz_bench::index_digest({ids.begin(), ids.end()});
  std::int64_t elapsed = 0;
  if (iterations) {
    const workbench::perf::HardwareTimer timer;
    for (std::size_t i = 0; i < warmup; ++i)
      input.require_count(input.call());
    std::vector<std::size_t> results(iterations);
    std::size_t i = 0;
    elapsed = timer.elapsed_ns(iterations, [&] { results[i++] = input.call(); });
    for (auto count : results)
      input.require_count(count);
    actual = results.back();
    if (elapsed <= 0)
      throw std::runtime_error("expected positive elapsed time");
  }
  std::cout << "{\"benchmark\":\"count\",\"method\":\"" << variant
            << "\",\"order\":\"" << name << "\",\"points\":" << points
            << ",\"round\":" << round << ",\"iterations\":" << iterations
            << ",\"warmup\":" << warmup << ",\"total_ns\":" << elapsed
            << ",\"index_digest\":" << digest << ",\"inliers\":" << actual
            << ",\"expected_inliers\":" << input.expected << "}\n";
}
} // namespace study
