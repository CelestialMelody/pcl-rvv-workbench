// 从根运行 make perf-check 或 make board-benchmark TOPIC=common/rvv-math/exp
// BENCH=exp。 输入为固定种子的 float32 列。输出为校验信息或一条按轮硬件计时
// JSON。
#include <exp.hpp>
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
using namespace exponential;

#ifdef MATH_REGISTER
// 两种向量入口共用同序标量参考，测量标识单独保留。
constexpr std::array<Approximation, 3> entries{{
    {Method::compiler_auto_vec, "compiler-auto-vec"},
    {Method::tail, "rvv-tail"},
    {Method::tail, "rvv-register"}}};
#ifdef MATH_MIXED
constexpr std::string_view benchmark = "exp-mixed";
#else
constexpr std::string_view benchmark = "exp-register";
#endif
#ifdef __RVV10__
extern "C" __attribute__((noinline)) void
exp_register(const float *in, float *out, size_t n) {
  for (size_t i = 0, vl; i < n; i += vl) {
    vl = __riscv_vsetvl_e32m2(n - i);
    const auto x = __riscv_vle32_v_f32m2(in + i, vl);
    __riscv_vse32_v_f32m2(out + i, pcl::exp_RVV_f32m2(x, vl), vl);
  }
}
#endif
#else
constexpr auto &entries = approximations;
constexpr std::string_view benchmark = "exp";
#endif

Operation select_operation(const Approximation &candidate) {
#if defined(MATH_REGISTER) && defined(__RVV10__)
  if (candidate.name == "rvv-register")
    return exp_register;
#endif
  return operation(candidate.method);
}
constexpr std::uint64_t initial_hash = 14695981039346656037ull;

std::uint64_t hash_float(std::uint64_t hash, float value) {
  return (hash ^ bits(value)) * 1099511628211ull;
}

class Fixture {
public:
  explicit Fixture(std::size_t count)
      : storage_(2 * count + 2064), count_(count) {
    // 同一块存储，输入页对齐，输出向后错开 64 B，所有进程布局固定。
    const auto address = reinterpret_cast<std::uintptr_t>(storage_.data());
    input_ = storage_.data() + ((4096 - address % 4096) % 4096) / 4;
    out_ = input_ + ((count + 1023) / 1024) * 1024 + 16;
    std::mt19937 random(0x261223u);
    for (std::size_t i = 0; i < count; ++i) {
      input_[i] = float(int(random() % 720897) - 360448) / 4096.f;
#ifdef MATH_MIXED
      // 超出保护域，但 exp(88.5) 仍能用有限 float 表示。
      if (i % 16 == 0)
        input_[i] = 88.5f;
#endif
      ref_.push_back(std::exp(double(input_[i])));
    }
  }

  void invoke(Operation run) { run(input_, out_, count_); }

  struct Check {
    double error;
    std::uint64_t output_hash;
  };

  Check check(const Approximation &candidate) const {
    Check result{0.0, initial_hash};
    for (std::size_t i = 0; i < count_; ++i) {
      const auto actual = out_[i];
      const auto error =
          std::abs(static_cast<double>(actual) - ref_[i]) / ref_[i];
      const float fma = scalar(candidate.method, input_[i]);
      if (!std::isfinite(actual) || error > 2.5e-7 ||
          std::abs(int(bits(actual)) - int(bits(float(ref_[i])))) > 2 ||
          bits(actual) != bits(fma))
        throw std::runtime_error(
            "output check failed for " + std::string(candidate.name) +
            " at index " + std::to_string(i) + " x_bits " +
            std::to_string(bits(input_[i])) + " actual_bits " +
            std::to_string(bits(actual)) + " expected_bits " +
            std::to_string(bits(fma)));
      result.error = std::max(result.error, error);
      result.output_hash = hash_float(result.output_hash, actual);
    }
    return result;
  }

  std::uint64_t input_hash() const {
    std::uint64_t hash = initial_hash;
    for (std::size_t i = 0; i < count_; ++i)
      hash = hash_float(hash, input_[i]);
    return hash;
  }

private:
  std::vector<float> storage_;
  std::size_t count_;
  float *input_, *out_;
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
            << ",\"total_ns\":" << elapsed << ",\"max_relative\":" << error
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
                  << " n=" << n << " max_relative=" << error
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
// doc/mirror/topic/common/rvv-math/exp/perf/src/bench_math.cpp.md。
