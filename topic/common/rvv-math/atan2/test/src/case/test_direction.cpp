// make verify 比较标准库、同次序标量与批量路径。最大误差只约束测试集。
// 文件说明见
// doc/mirror/topic/common/rvv-math/atan2/test/src/case/test_direction.cpp.md。
#include "atan2.hpp"
#include "atan2_coefficients.hpp"
#include <algorithm>
#include <cfenv>
#include <cstdio>
#include <cmath>
#include <gtest/gtest.h>
#include <random>
#include <vector>
#ifdef WORKBENCH_CHECK_ATAN2_PATCH
#include <pcl/common/impl/rvv_math.hpp>
#endif
using namespace direction;
#ifdef WORKBENCH_CHECK_ATAN2_PATCH
// 保留调用边界，便于从最终 ELF 单独核对寄存器实现。
extern "C" __attribute__((noinline)) void
check_patch_batch(Input in, float *out, size_t n) {
  for (size_t i = 0, vl; i < n; i += vl) {
    vl = __riscv_vsetvl_e32m2(n - i);
    auto y = __riscv_vle32_v_f32m2(in.y + i, vl);
    auto x = __riscv_vle32_v_f32m2(in.x + i, vl);
    auto angle = pcl::atan2_RVV_f32m2(y, x, vl);
    __riscv_vse32_v_f32m2(out + i, angle, vl);
  }
}
#endif
namespace {
void check(const std::vector<float> &y, const std::vector<float> &x,
           bool stats = false) {
  for (auto c : approximations) {
#ifndef __RVV10__
    if (c.method != Method::compiler_auto_vec)
      continue;
#endif
    std::vector<float> out(y.size() + 1, 99.f);
    operation(c.method)({y.data(), x.data()}, out.data(), y.size());
    ASSERT_EQ(out.back(), 99.f);
#ifdef WORKBENCH_CHECK_ATAN2_PATCH
    if (c.method == Method::split) {
      std::vector<float> patched(y.size() + 1, 98.f);
      check_patch_batch({y.data(), x.data()}, patched.data(), y.size());
      ASSERT_EQ(patched.back(), 98.f);
      for (size_t j = 0; j < y.size(); ++j) {
        if (std::isnan(out[j])) {
          ASSERT_TRUE(std::isnan(patched[j])) << j;
        } else {
          ASSERT_EQ(bits(patched[j]), bits(out[j])) << j << " " << y[j] << " " << x[j];
        }
      }
    }
#endif
    std::vector<double> errs;
    double rel = 0;
    unsigned ulp = 0;
    size_t worst = 0;
    for (size_t i = 0; i < y.size(); ++i) {
      float direct = std::atan2(y[i], x[i]), s = scalar(c.method, y[i], x[i]),
            v = out[i];
      if (std::isnan(s)) {
        ASSERT_TRUE(std::isnan(v));
      } else
        ASSERT_EQ(bits(s), bits(v)) << c.name << " " << i;
      if (c.method == Method::clamp && !stats)
        continue;
      if (!std::isfinite(y[i]) || !std::isfinite(x[i]) || y[i] == 0 ||
          x[i] == 0) {
        if (std::isnan(direct)) {
          ASSERT_TRUE(std::isnan(v));
        } else
          ASSERT_EQ(bits(direct), bits(v)) << c.name << " " << i;
        continue;
      }
      double ref = std::atan2(double(y[i]), double(x[i]));
      double e = std::abs(ref - v);
      ASSERT_LE(e, c.limit) << c.name << " " << i << " " << y[i] << " " << x[i];
      if (stats && (errs.empty() || e > errs[worst]))
        worst = i;
      errs.push_back(e);
      if (std::abs(ref) >= 0x1p-126)
        rel = std::max(rel, e / std::abs(ref));
      unsigned a = bits(v), b = bits(float(ref));
      ulp = std::max(ulp, std::max(a, b) - std::min(a, b));
    }
    if (stats) {
      std::sort(errs.begin(), errs.end());
      printf("%s count=%zu median=%g p99=%g max=%.12g worst=(%a,%a) rel=%g "
             "ulp=%u\n",
             c.name.data(), errs.size(), errs[errs.size() / 2],
             errs[errs.size() * 99 / 100], errs.back(), y[worst], x[worst], rel,
             ulp);
    }
  }
}
TEST(Direction, Branch) {
  // 教程的四个象限，以及需要区分相邻角度的输入。
  check({2.f, 2.f, -2.f, -2.f, 0.41421357f}, {1.f, -1.f, -1.f, 1.f, 1.f});
  std::vector<float> y = {1, 1e-30f, -1, -0.f, 0, 0, -0.f, -0.f, 1, -1},
                     x = {1, 1e-30f, 0, -1, 0, -0.f, 0, -0.f, 0, -0.f};
  for (auto a : {0.f, -0.f, 1.f, -1.f, INFINITY, -INFINITY, NAN})
    for (auto b : {0.f, -0.f, 1.f, -1.f, INFINITY, -INFINITY, NAN}) {
      y.push_back(a);
      x.push_back(b);
    }
  check(y, x);
#ifdef __RVV10__
  float r[10];
  operation(Method::clamp)({y.data(), x.data()}, r, 10);
  EXPECT_LT(r[1], 1e-9f);
  EXPECT_GT(r[2], 1.5f);
  EXPECT_GT(r[3], 3.f);
  for (auto m : {Method::safe, Method::horner, Method::split}) {
    operation(m)({y.data(), x.data()}, r, 10);
    EXPECT_EQ(bits(r[0]), bits(r[1]));
    EXPECT_LT(r[2], -1.5f);
    EXPECT_LT(r[3], -3.f);
  }
#endif
}
TEST(Direction, Range) {
  std::vector<float> y, x;
  for (int i = -149; i <= 127; ++i) {
    float t = std::ldexp(1.f, i);
    for (float a : {std::nextafter(t, 0.f), t, std::nextafter(t, INFINITY),
                    0x1p-149f, 0x1.fffffep127f})
      for (float u : {a, -a})
        for (float v : {t, -t}) {
          y.push_back(u);
          x.push_back(v);
        }
  }
  check(y, x);
}
TEST(Direction, Tails) {
  size_t l = vector_lanes();
  for (size_t n : {size_t(0), size_t(1), l - 1, l, l + 1, 2 * l + 3}) {
    std::vector<float> y(n, 1.f), x(n, 1.f);
    if (n > l)
      y[l] = NAN;
    check(y, x);
  }
}
TEST(Direction, Grid) {
  std::vector<float> y, x;
  std::mt19937 gen(761);
  for (int i = 1; i <= 65536; i++) {
    float t = i / 65536.f;
    for (float u : {t, -t})
      for (float v : {1.f, -1.f}) {
        y.push_back(u);
        x.push_back(v);
        y.push_back(v);
        x.push_back(u);
      }
    y.push_back(float(gen() | 1u));
    x.push_back(-float(gen() | 1u));
  }
  check(y, x, true);
  for (auto c : hastings)
    printf("%08x ", bits(c));
  for (auto c : interpolated)
    printf("%08x ", bits(c));
  puts("");
}
} // namespace

#ifdef WORKBENCH_CHECK_ATAN2_PATCH
// 分别观察标志。只断言返回语义，不把现有多置的标志冻结成接口要求。
TEST(Direction, FloatingEnvironment) {
  const auto array = operation(Method::split);
  float (*volatile standard)(float, float) = std::atan2;
  for (float y : {0x1p-60f, 0x1p-149f, INFINITY, NAN}) {
    const float x = 1.f;
    float a, v;
    std::fenv_t saved;
    ASSERT_EQ(std::feholdexcept(&saved), 0);
    const float ref = standard(y, x);
    const int lib = std::fetestexcept(FE_ALL_EXCEPT);
    std::feclearexcept(FE_ALL_EXCEPT);
    array({&y, &x}, &a, 1);
    const int experiment = std::fetestexcept(FE_ALL_EXCEPT);
    std::feclearexcept(FE_ALL_EXCEPT);
    check_patch_batch({&y, &x}, &v, 1);
    const int reg = std::fetestexcept(FE_ALL_EXCEPT);
    ASSERT_EQ(std::fesetenv(&saved), 0);
    std::printf("y=%a x=1 flags(hex) std=%x array=%x register=%x\n", y, lib, experiment, reg);
    if (std::isnan(y)) {
      EXPECT_TRUE(std::isnan(a));
      EXPECT_TRUE(std::isnan(v));
    } else {
      EXPECT_EQ(bits(a), bits(ref));
      EXPECT_EQ(bits(v), bits(ref));
    }
  }
}
#endif
