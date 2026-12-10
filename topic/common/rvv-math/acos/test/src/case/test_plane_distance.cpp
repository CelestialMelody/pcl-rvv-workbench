// make verify TOPIC=common/rvv-math/acos TEST_FILTER=PlaneDistance.FixedWeightAndThreshold
// 用一个固定点距和一对法线检查加权误差与阈值比较。
#include <precision.hpp>

#if defined(__RVV10__)
#include <riscv_vector.h>
#endif

namespace workbench::rvv_math {
namespace {

TEST(PlaneDistance, FixedWeightAndThreshold)
{
  constexpr float weight = 0.5f, euclidean = 0.125f;
  const Pair normals{{0.5f, std::sqrt(0.75f), 0.0f}, {1, 0, 0}};
  const Pairs batch({normals});
  const long double angle_ref = geometric_angle(normals);
  const long double exact_ref = weight * angle_ref + (1 - weight) * euclidean;
  const float reference = static_cast<float>(exact_ref);
  const float lo = std::nextafter(reference, 0.0f), hi = std::nextafter(reference, 1.0f);

  for (const auto& candidate : approximations) {
    float angle = scalar_acos(candidate.method, dot(normals));
    if (const auto run = checked_operation(candidate.method, true))
      run(batch.view(), &angle, 1);
    const long double exact_by_angle = weight * static_cast<long double>(angle) + (1 - weight) * euclidean;
    const float dist = std::fma(1 - weight, euclidean, weight * angle);
    EXPECT_LE(std::abs(exact_by_angle - exact_ref), weight * std::abs(angle - angle_ref) + 1e-18L);
    EXPECT_EQ(bits(dist), bits(static_cast<float>(exact_by_angle)));
    std::printf("plane method=%.*s angle=%.9g distance=%.9g error=%.21Lg ref=%.21Lg\n",
                static_cast<int>(candidate.name.size()), candidate.name.data(), angle, dist,
                static_cast<long double>(dist) - exact_ref, exact_ref);
    for (const float threshold : {lo, reference, hi, dist}) {
      const bool gold_inside = reference < threshold;
      bool inside = dist < threshold;
#if defined(__RVV10__)
      constexpr std::size_t vl = 1;
      const auto term = __riscv_vfmul_vf_f32m2(__riscv_vfmv_v_f_f32m2(angle, vl), weight, vl);
      const auto actual = __riscv_vfmacc_vf_f32m2(
          term, 1 - weight, __riscv_vfmv_v_f_f32m2(euclidean, vl), vl);
      EXPECT_EQ(bits(__riscv_vfmv_f_s_f32m2_f32(actual)), bits(dist));
      inside = __riscv_vcpop_m_b16(__riscv_vmflt_vf_f32m2_b16(actual, threshold, vl), vl) == 1;
#endif
      EXPECT_EQ(inside, dist < threshold);
      if (threshold == dist)
        EXPECT_FALSE(inside);
      if (threshold == reference)
        EXPECT_FALSE(gold_inside);
      std::printf("plane_threshold method=%.*s threshold_bits=%08x reference_inlier=%d "
                  "actual_inlier=%d math_inlier=%d\n",
                  static_cast<int>(candidate.name.size()), candidate.name.data(), bits(threshold),
                  gold_inside, inside, exact_ref < threshold);
    }
  }
}

} // namespace
} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/test/src/case/test_plane_distance.cpp.md。
