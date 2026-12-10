/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：按 normal_y 标签跨步读写，保留相邻字段。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.NamedNormalFieldStridedLoadAndStoreUseFieldTags
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_normal_field.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makeNormalPoints;
using pcl_rvv_point_test::readVector;

TEST(RVVPointLoadStore, NamedNormalFieldStridedLoadAndStoreUseFieldTags)
{
  constexpr std::size_t count = 37;
  auto points = makeNormalPoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    auto* chunk = base + i * sizeof(pcl::PointXYZINormal);
    const vfloat32m2_t normal_y =
        pcl::rvv_load::strided_load_field_f32m2<pcl::PointXYZINormal,
                                                pcl::fields::normal_y>(chunk, vl);
    pcl::rvv_store::strided_store_field_f32m2<pcl::PointXYZINormal,
                                              pcl::fields::normal_y>(
        chunk, __riscv_vfadd_vf_f32m2(normal_y, 10.0f, vl), vl);

    const auto values = readVector(
        pcl::rvv_load::strided_load_field_f32m2<pcl::PointXYZINormal,
                                                pcl::fields::normal_y>(chunk, vl),
        vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + lane;
      EXPECT_FLOAT_EQ(values[lane], static_cast<float>(point) + 11.2f);
      EXPECT_FLOAT_EQ(points[point].normal_x, static_cast<float>(point) + 1.1f);
      EXPECT_FLOAT_EQ(points[point].curvature, static_cast<float>(point) + 1.4f);
    }
    i += vl;
  }
}

#endif // __RVV10__
