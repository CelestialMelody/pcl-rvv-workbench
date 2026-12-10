/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：PointXYZI 的三字段跨步加载逐通道正确。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.StridedThreeFieldLoadReadsEveryLane
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makePoints;
using pcl_rvv_point_test::readVector;

TEST(RVVPointLoadStore, StridedThreeFieldLoadReadsEveryLane)
{
  constexpr std::size_t count = 64;
  auto points = makePoints(count);
  const auto* base = reinterpret_cast<const std::uint8_t*>(points.data());
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    vfloat32m2_t vx, vy, vz;
    pcl::rvv_load::strided_load3_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
        base + i * sizeof(pcl::PointXYZI), vl, vx, vy, vz);

    const auto xs = readVector(vx, vl);
    const auto ys = readVector(vy, vl);
    const auto zs = readVector(vz, vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      EXPECT_FLOAT_EQ(xs[lane], points[i + lane].x);
      EXPECT_FLOAT_EQ(ys[lane], points[i + lane].y);
      EXPECT_FLOAT_EQ(zs[lane], points[i + lane].z);
    }
    i += vl;
  }
}

#endif // __RVV10__
