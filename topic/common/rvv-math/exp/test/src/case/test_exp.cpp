// make verify 用普通和显式 RVV 两种构建检查数组结果与写入范围。
// 文件说明见
// doc/mirror/topic/common/rvv-math/exp/test/src/case/test_exp.cpp.md。
#include <algorithm>
#include <cfenv>
#include <cstdio>
#include <cmath>
#include <exp.hpp>
#include <exp_coefficients.hpp>
#include <gtest/gtest.h>
#ifdef WORKBENCH_CHECK_EXP_PATCH
#include <pcl/common/impl/rvv_math.hpp>
#endif
#include <random>
#include <vector>

namespace {
using namespace exponential;
using Values = std::vector<float>;

void compare(const Values &x) {
  ASSERT_EQ(std::fegetround(), FE_TONEAREST);
  for (auto [m, name] : approximations) {
#ifdef __RVV10__
    if (m == Method::compiler_auto_vec)
      continue;
#else
    if (m != Method::compiler_auto_vec)
      continue;
#endif
    SCOPED_TRACE(std::string(name));
    Values out(x.size() + 2, -1.f);
    operation(m)(x.data(), out.data() + 1, x.size());
#ifdef WORKBENCH_CHECK_EXP_PATCH
    // 同一批保留原数组输出，另从补丁头求值，检查混合输入与尾批。
    if (m == Method::tail) {
      Values patched(x.size() + 1, -1.f);
      for (std::size_t i = 0; i < x.size();) {
        const auto vl = __riscv_vsetvl_e32m2(x.size() - i);
        const auto input = __riscv_vle32_v_f32m2(x.data() + i, vl);
        __riscv_vse32_v_f32m2(patched.data() + i, pcl::exp_RVV_f32m2(input, vl), vl);
        i += vl;
      }
      ASSERT_EQ(patched.back(), -1.f);
      for (std::size_t i = 0; i < x.size(); ++i) {
        if (std::isnan(out[i + 1])) {
          ASSERT_TRUE(std::isnan(patched[i]));
        } else {
          ASSERT_EQ(bits(patched[i]), bits(out[i + 1])) << i << " x=" << x[i];
        }
      }
    }
#endif
    ASSERT_EQ(out.front(), -1.f);
    ASSERT_EQ(out.back(), -1.f);
    for (std::size_t i = 0; i < x.size(); ++i) {
      const float y = out[i + 1];
      const float same = scalar(m, x[i]);
      if (std::isnan(same)) {
        ASSERT_TRUE(std::isnan(x[i]) && m != Method::clamp);
        ASSERT_TRUE(std::isnan(y));
        continue;
      }
      ASSERT_EQ(bits(y), bits(same)) << i << " x=" << x[i];
      // 诊断路径用饱和后的输入核对数学误差，不赋予它域外语义。
      float a =
          m == Method::clamp ? std::fmin(88.f, std::fmax(-88.f, x[i])) : x[i];
      if (!(std::abs(a) <= 88.f)) {
        ASSERT_EQ(bits(y), bits(std::exp(a)));
        continue;
      }
      const double t = std::exp(double(a));
      ASSERT_GT(y, 0.f);
      ASSERT_LE(std::abs(double(y) / t - 1), 2.5e-7);
      ASSERT_LE(std::abs(int(bits(y)) - int(bits(float(t)))), 2);
      if (a == 0.f)
        ASSERT_EQ(y, 1.f);
    }
  }
}
void neighbors(Values &x, float v) {
  x.insert(x.end(),
           {std::nextafter(v, -INFINITY), v, std::nextafter(v, INFINITY)});
}
TEST(ExpArray, Reduction) {
  Values x;
  for (int i = -254; i <= 254; ++i)
    neighbors(x, float(i * std::log(2.) / 2));
  for (float a : {-88.f, 88.f, -103.97208f, -87.33655f, 88.72284f})
    neighbors(x, a);
  compare(x);
  EXPECT_EQ(bits(std::ldexp(1.f, -127)), 0x00400000u);
  EXPECT_GT(scalar(Method::clamp, -88.f), 0.f);
  EXPECT_EQ(bits(low), 0xb102e308u);
}
TEST(ExpArray, TailAndFallback) {
  const auto vl = vector_lanes();
  Values x = {-1.f,
              -.5f,
              -0.f,
              0.f,
              INFINITY,
              -INFINITY,
              NAN,
              0x1p-149f,
              -0x1p-149f,
              -104.f,
              89.f,
              -90.f,
              0x1.fffffep127f,
              -0x1.fffffep127f};
  compare({});
  compare(x);
  for (auto n : {vl - 1, vl, vl + 1, 2 * vl + 1}) {
    Values mixed(n, -.5f);
    mixed.front() = NAN;
    mixed.back() = -104.f;
    compare(mixed);
  }
  EXPECT_GT(scalar(Method::clamp, -104.f), 0.f);
  EXPECT_EQ(scalar(Method::tail, -104.f), 0.f);
  EXPECT_TRUE(std::isnan(scalar(Method::tail, NAN)));
}
TEST(ExpArray, Adjacent) {
  // 首对输入在七次 Horner 中逆序。最后加一也要检查其余相邻项。
  Values x;
  const float b = -0x1.ffff74p-3f;
  float a = std::nextafter(b, -INFINITY);
  for (int i = 0; i < 32768; ++i) {
    x.push_back(a);
    a = std::nextafter(a, INFINITY);
  }
  compare(x);
  EXPECT_GT(scalar(Method::clamp, x[0]), scalar(Method::clamp, x[1]));
#ifdef __RVV10__
  Values out(x.size());
  operation(Method::tail)(x.data(), out.data(), x.size());
  EXPECT_TRUE(std::is_sorted(out.begin(), out.end()));
#endif
}
TEST(ExpArray, Holdout) {
  std::mt19937 rng(0x54ea2a);
  Values x;
  for (int i = 0; i < 65539; ++i)
    x.push_back(float(double(rng()) * 0x1p-32 * 176. - 88.));
  compare(x);
}
} // namespace

namespace {
// 独立参考取精确 float 输入，经 120 位十进制精度 exp 再舍入到 binary32。
// 固定相邻值可发现参考和被测路径一起改变时漏掉的回归。
TEST(ExpArray, FrozenValues) {
  const Values x = {-88.f, -0x1.5ffffep+6f, -1.f, -.5f, -0x1.ffff76p-3f,
                    -0x1.ffff74p-3f, 0.f, 1.f, 0x1.5ede42p+6f, 88.f};
  const unsigned ref[] = {0x0041edc4, 0x0041ede5, 0x3ebc5ab2, 0x3f1b4598,
                          0x3f475f8a, 0x3f475f8b, 0x3f800000, 0x402df854,
                          0x7ebb444b, 0x7ef882b7};
  compare(x);
  for (const auto& candidate : approximations) {
    for (std::size_t i = 0; i < x.size(); ++i) {
      const auto actual = bits(scalar(candidate.method, x[i]));
      EXPECT_LE(std::abs(int(actual) - int(ref[i])), 2);
    }
  }
  const unsigned legacy[] = {0x3f800000, 0x3f800000, 0x3f000000, 0x3e2aaaab,
                             0x3d2aaa57, 0x3c0888a5, 0x3ab6ba70, 0x39504fb1};
  const unsigned fitted[] = {0x3f800000, 0x3f800000, 0x3f000000, 0x3e2aaa52,
                             0x3d2aab44, 0x3c0917c0, 0x3ab5b723};
  for (std::size_t i = 0; i < std::size(legacy); ++i)
    EXPECT_EQ(bits(seven[i]), legacy[i]);
  for (std::size_t i = 0; i < std::size(fitted); ++i)
    EXPECT_EQ(bits(six[i]), fitted[i]);
}
} // namespace

#ifdef WORKBENCH_CHECK_EXP_PATCH
// 单独运行每个输入，避免一项的异常掩盖其他项的标志。
TEST(ExpArray, FloatingEnvironment) {
  const auto array = operation(Method::tail);
  float (*volatile standard)(float) = std::exp;
  for (float x : {0x1p-149f, 1e-25f, -89.f, 88.5f, NAN}) {
    float a, v;
    std::fenv_t saved;
    ASSERT_EQ(std::feholdexcept(&saved), 0);
    const float ref = standard(x);
    const int lib = std::fetestexcept(FE_ALL_EXCEPT);
    std::feclearexcept(FE_ALL_EXCEPT);
    array(&x, &a, 1);
    const int experiment = std::fetestexcept(FE_ALL_EXCEPT);
    std::feclearexcept(FE_ALL_EXCEPT);
    const auto input = __riscv_vle32_v_f32m2(&x, 1);
    __riscv_vse32_v_f32m2(&v, pcl::exp_RVV_f32m2(input, 1), 1);
    const int reg = std::fetestexcept(FE_ALL_EXCEPT);
    ASSERT_EQ(std::fesetenv(&saved), 0);
    std::printf("x=%a flags(hex) std=%x array=%x register=%x\n", x, lib, experiment, reg);
    if (std::isnan(x)) {
      EXPECT_TRUE(std::isnan(a));
      EXPECT_TRUE(std::isnan(v));
    } else {
      EXPECT_EQ(bits(a), bits(ref));
      EXPECT_EQ(bits(v), bits(ref));
    }
  }
}
#endif
