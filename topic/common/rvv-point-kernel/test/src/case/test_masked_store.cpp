/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：带掩码跨步写入只改变选中通道的 x。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.MaskedStridedStorePreservesUnselectedLanes
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_masked_store.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makePoints;

TEST(RVVPointLoadStore, MaskedStridedStorePreservesUnselectedLanes)
{
  constexpr std::size_t count = 37;
  auto points = makePoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    const vuint32m2_t lane_ids = __riscv_vid_v_u32m2(vl);
    const vbool16_t odd_lanes =
        __riscv_vmsne_vx_u32m2_b16(__riscv_vand_vx_u32m2(lane_ids, 1u, vl), 0u, vl);
    pcl::rvv_store::masked_strided_store_f32m2<sizeof(pcl::PointXYZI)>(
        odd_lanes,
        reinterpret_cast<float*>(base + i * sizeof(pcl::PointXYZI) + kX),
        __riscv_vfmv_v_f_f32m2(9000.0f, vl),
        vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const auto& point = points[i + lane];
      EXPECT_FLOAT_EQ(point.x, lane % 2 == 1 ? 9000.0f : static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(point.y, static_cast<float>(i + lane) + 0.25f);
      EXPECT_FLOAT_EQ(point.z, static_cast<float>(i + lane) + 0.5f);
      EXPECT_FLOAT_EQ(point.intensity, static_cast<float>(i + lane) + 0.75f);
    }
    i += vl;
  }
}

#endif // __RVV10__
