/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：按 intensity 字段标签跨步读写单精度字段。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.NamedFloatFieldRoundTrips
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_intensity_field.cpp.md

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

TEST(RVVPointLoadStore, NamedFloatFieldRoundTrips)
{
  constexpr std::size_t count = 64;
  auto points = makePoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    auto* chunk = base + i * sizeof(pcl::PointXYZI);

    const vfloat32m2_t loaded =
        pcl::rvv_load::strided_load_field_f32m2<pcl::PointXYZI, pcl::fields::intensity>(
            chunk, vl);
    pcl::rvv_store::strided_store_field_f32m2<pcl::PointXYZI, pcl::fields::intensity>(
        chunk, __riscv_vfadd_vf_f32m2(loaded, 1.0f, vl), vl);

    const auto values = readVector(
        pcl::rvv_load::strided_load_field_f32m2<pcl::PointXYZI, pcl::fields::intensity>(
            chunk, vl),
        vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      EXPECT_FLOAT_EQ(values[lane], static_cast<float>(i + lane) + 1.75f);
    }
    i += vl;
  }
}

#endif // __RVV10__
