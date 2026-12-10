/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：四字段跨步分发写入 xyz 与非紧邻的 intensity。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.StridedFourFieldStoreWritesEveryField
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_store4.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makePoints;

TEST(RVVPointLoadStore, StridedFourFieldStoreWritesEveryField)
{
  constexpr std::size_t count = 37;
  auto points = makePoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);
  constexpr std::size_t kI = offsetof(pcl::PointXYZI, intensity);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    pcl::rvv_store::strided_store4_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ, kI>(
        base + i * sizeof(pcl::PointXYZI),
        vl,
        __riscv_vfmv_v_f_f32m2(1000.0f, vl),
        __riscv_vfmv_v_f_f32m2(2000.0f, vl),
        __riscv_vfmv_v_f_f32m2(3000.0f, vl),
        __riscv_vfmv_v_f_f32m2(4000.0f, vl));
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const auto& point = points[i + lane];
      EXPECT_FLOAT_EQ(point.x, 1000.0f);
      EXPECT_FLOAT_EQ(point.y, 2000.0f);
      EXPECT_FLOAT_EQ(point.z, 3000.0f);
      EXPECT_FLOAT_EQ(point.intensity, 4000.0f);
    }
    i += vl;
  }
}

#endif // __RVV10__
