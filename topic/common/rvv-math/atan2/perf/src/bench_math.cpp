// 从根运行 make perf-check 或 make board-benchmark TOPIC=common/rvv-math/atan2
// BENCH=atan2。 输入为固定种子的 float32 列。输出为校验信息或一条按轮硬件计时
// JSON。
#include <atan2.hpp>
#include <perf/timer.hpp>

#include <algorithm>
#include <cfenv>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#if defined(MATH_REGISTER) && defined(__RVV10__)
#include <pcl/common/impl/rvv_math.hpp>
#endif

namespace {
using namespace direction;

#ifdef MATH_REGISTER
// 两种向量入口共用同序标量参考，测量标识单独保留。
constexpr std::array<Approximation, 3> entries{{
    {Method::compiler_auto_vec, "compiler-auto-vec", 5e-7},
    {Method::split, "rvv-split", 5e-7},
    {Method::split, "rvv-register", 5e-7}}};
#ifdef MATH_MIXED
constexpr std::string_view benchmark = "atan2-mixed";
#else
constexpr std::string_view benchmark = "atan2-register";
#endif
#ifdef __RVV10__
extern "C" __attribute__((noinline)) void
atan2_register(Input in, float *out, size_t n) {
  for (size_t i = 0, vl; i < n; i += vl) {
    vl = __riscv_vsetvl_e32m2(n - i);
    const auto y = __riscv_vle32_v_f32m2(in.y + i, vl);
    const auto x = __riscv_vle32_v_f32m2(in.x + i, vl);
    __riscv_vse32_v_f32m2(out + i, pcl::atan2_RVV_f32m2(y, x, vl), vl);
  }
}
#endif
#else
constexpr auto &entries = approximations;
constexpr std::string_view benchmark = "atan2";
#endif

Operation select_operation(const Approximation &candidate) {
#if defined(MATH_REGISTER) && defined(__RVV10__)
  if (candidate.name == "rvv-register")
    return atan2_register;
#endif
  return operation(candidate.method);
}
constexpr std::uint64_t initial_hash = 14695981039346656037ull;

std::uint64_t hash_float(std::uint64_t hash, float value) {
  return (hash ^ bits(value)) * 1099511628211ull;
}

class Fixture {
public:
  explicit Fixture(std::size_t count) : out_(count) {
    std::mt19937 random(0x261126u);
    // 对称整数网格避开零轴，钳位对照仅在此分布上计时。
    for (auto &column : columns_) {
      column.resize(count);
      for (auto &v : column)
        v = float(int(random() % 2048) * 2 - 2047);
    }
#ifdef MATH_MIXED
    // 每 16 对的第一对令 y 为正无穷，参考角仍为有限数。
    for (size_t i = 0; i < count; i += 16)
      columns_[0][i] = std::numeric_limits<float>::infinity();
#endif
    input_ = {columns_[0].data(), columns_[1].data()};
    for (size_t i = 0; i < count; i++)
      ref_.push_back(std::atan2(double(input_.y[i]), double(input_.x[i])));
  }

  void invoke(Operation run) { run(input_, out_.data(), out_.size()); }

  struct Check {
    double error;
    std::uint64_t output_hash;
  };

  Check check(const Approximation &candidate) const {
    Check result{0.0, initial_hash};
    for (std::size_t i = 0; i < out_.size(); ++i) {
      const auto actual = out_[i];
      const auto error = std::abs(static_cast<double>(actual) - ref_[i]);
      const float fma = scalar(candidate.method, input_.y[i], input_.x[i]);
      if (!std::isfinite(actual) || error > candidate.limit ||
          bits(actual) != bits(fma))
        throw std::runtime_error(
            "output check failed for " + std::string(candidate.name) +
            " at index " + std::to_string(i) + " x_bits " +
            std::to_string(bits(input_.x[i])) + " actual_bits " +
            std::to_string(bits(actual)) + " expected_bits " +
            std::to_string(bits(fma)));
      result.error = std::max(result.error, error);
      result.output_hash = hash_float(result.output_hash, actual);
    }
    return result;
  }

  std::uint64_t input_hash() const {
    std::uint64_t hash = initial_hash;
    for (const auto &column : columns_)
      for (float value : column)
        hash = hash_float(hash, value);
    return hash;
  }

private:
  std::array<std::vector<float>, 2> columns_;
  Input input_;
  std::vector<float> out_;
  std::vector<double> ref_;
};

std::size_t unsigned_count(std::string_view text) {
  std::size_t value = 0;
  const auto end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, value);
  if (parsed.ec != std::errc{} || parsed.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return value;
}

bool compiled_for(const Approximation &candidate) {
#if defined(__RVV10__)
  return candidate.method != Method::compiler_auto_vec;
#else
  return candidate.method == Method::compiler_auto_vec;
#endif
}

void measure(const Approximation &candidate, std::size_t n,
             std::size_t iterations, std::size_t round, std::size_t warmup) {
  const workbench::perf::HardwareTimer timer;
  vector_lanes();
  if (n < 1 || n > (1u << 22u) || iterations == 0 || round == 0)
    throw std::invalid_argument(
        "expected 1..4194304 elements, positive iterations and round");
  Fixture fixture(n);
  const auto run = select_operation(candidate);
  const auto invoke = [&] { fixture.invoke(run); };
  invoke();
  fixture.check(candidate);
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  const auto [error, checksum] = fixture.check(candidate);
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  std::cout << std::setprecision(std::numeric_limits<double>::max_digits10)
            << "{\"benchmark\":\"" << benchmark << "\",\"method\":\""
            << candidate.name << "\",\"points\":" << n << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"max_abs_rad\":" << error
            << ",\"input_checksum\":" << fixture.input_hash()
            << ",\"checksum\":" << checksum << "}\n";
}

} // namespace

int main(int argc, char **argv) try {
  if (std::fegetround() != FE_TONEAREST)
    throw std::runtime_error("benchmark requires FE_TONEAREST");
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--vlen") {
    std::cout << vector_lanes() * sizeof(float) * 4 << '\n';
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 2 && option == "--check") {
    const auto lanes = vector_lanes();
    for (const auto n : {lanes - 1, lanes, lanes + 1, std::size_t{4099}}) {
      Fixture fixture(n);
      for (const auto &candidate : entries) {
        if (!compiled_for(candidate))
          continue;
        fixture.invoke(select_operation(candidate));
        const auto [error, checksum] = fixture.check(candidate);
        std::cout << "benchmark=" << benchmark << " method=" << candidate.name
                  << " n=" << n << " max_abs_rad=" << error
                  << " input_checksum=" << fixture.input_hash()
                  << " checksum=" << checksum << '\n';
      }
    }
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 7 && option == "--measure") {
    const auto method = std::find_if(
        entries.begin(), entries.end(),
        [&](const auto &candidate) {
          return compiled_for(candidate) && candidate.name == argv[2];
        });
    if (method == entries.end())
      throw std::invalid_argument("unknown method for this executable");
    measure(*method, unsigned_count(argv[3]), unsigned_count(argv[4]),
            unsigned_count(argv[5]), unsigned_count(argv[6]));
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument(
      "expected --check, --vlen or --measure METHOD N ITERATIONS ROUND WARMUP");
} catch (const std::exception &error) {
  std::cerr << benchmark << ": " << error.what() << '\n';
  return 1;
}
// 文件说明见
// doc/mirror/topic/common/rvv-math/atan2/perf/src/bench_math.cpp.md。
