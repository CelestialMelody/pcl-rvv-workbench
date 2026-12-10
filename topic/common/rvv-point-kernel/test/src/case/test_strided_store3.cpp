/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：跨步写入 xyz，保留相邻 intensity。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.StridedThreeFieldStoreWritesEveryLane
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_store3.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makePoints;

TEST(RVVPointLoadStore, StridedThreeFieldStoreWritesEveryLane)
{
  constexpr std::size_t count = 64;
  auto points = makePoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    const vfloat32m2_t vx = __riscv_vfmv_v_f_f32m2(1000.0f, vl);
    const vfloat32m2_t vy = __riscv_vfmv_v_f_f32m2(2000.0f, vl);
    const vfloat32m2_t vz = __riscv_vfmv_v_f_f32m2(3000.0f, vl);

    pcl::rvv_store::strided_store3_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
        base + i * sizeof(pcl::PointXYZI), vl, vx, vy, vz);

    for (std::size_t lane = 0; lane < vl; ++lane) {
      EXPECT_FLOAT_EQ(points[i + lane].x, 1000.0f);
      EXPECT_FLOAT_EQ(points[i + lane].y, 2000.0f);
      EXPECT_FLOAT_EQ(points[i + lane].z, 3000.0f);
      EXPECT_FLOAT_EQ(points[i + lane].intensity, static_cast<float>(i + lane) + 0.75f);
    }
    i += vl;
  }
}

#endif // __RVV10__
