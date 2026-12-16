/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用带前缀的记录核对 m1 三字段加载。覆盖同序连续、带间隔和倒序偏移。
// 运行 make verify TOPIC=common/rvv-point-kernel TEST_FILTER=RVVPointLoadStore.StridedThreeFieldLoadM1
// 说明见 doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3_m1.cpp.md

#include <gtest/gtest.h>
#include <pcl/rvv_point_load.h>

#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
namespace {

template <std::size_t X, std::size_t Y, std::size_t Z>
void
checkStridedTriple()
{
  // 第 0 列为前缀。把行号和列号编码到可精确表示的整数，区分错行和错列。
  constexpr std::size_t count = 17;
  float rows[count][5];
  for (std::size_t i = 0; i < count; ++i)
    for (std::size_t j = 0; j < 5; ++j)
      rows[i][j] = static_cast<float>(10 * i + j);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m1(count - i);
    vfloat32m1_t vx, vy, vz;
    pcl::rvv_load::strided_load3_f32m1<sizeof(rows[0]),
                                       X * sizeof(float),
                                       Y * sizeof(float),
                                       Z * sizeof(float)>(
        reinterpret_cast<const std::uint8_t*>(&rows[i]), vl, vx, vy, vz);
    float xs[count], ys[count], zs[count];
    __riscv_vse32_v_f32m1(xs, vx, vl);
    __riscv_vse32_v_f32m1(ys, vy, vl);
    __riscv_vse32_v_f32m1(zs, vz, vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      EXPECT_EQ(xs[lane], rows[i + lane][X]);
      EXPECT_EQ(ys[lane], rows[i + lane][Y]);
      EXPECT_EQ(zs[lane], rows[i + lane][Z]);
    }
    i += vl;
  }
}

TEST(RVVPointLoadStore, StridedThreeFieldLoadM1)
{
  checkStridedTriple<1, 2, 3>();
  checkStridedTriple<1, 3, 4>();
  checkStridedTriple<3, 2, 1>();
}

} // namespace
#endif // __RVV10__
