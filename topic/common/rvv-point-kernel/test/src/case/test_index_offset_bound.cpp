/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：32 位字节偏移的元素上界及点步长关系。
// 运行：make verify TEST_FILTER=RVVPointTraits.BoundsTheIndexedOffsetRepresentation
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_index_offset_bound.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <pcl/point_types.h>
#include <pcl/rvv_point_traits.h>

TEST(RVVPointTraits, BoundsTheIndexedOffsetRepresentation)
{
  // 由点步长推得 32 位字节偏移可表示的元素上界。
  constexpr std::size_t limit =
      std::numeric_limits<std::uint32_t>::max() / sizeof(pcl::PointXYZ);
  EXPECT_TRUE(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(0));
  EXPECT_TRUE(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(limit));
  EXPECT_FALSE(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(limit + 1));
  EXPECT_FALSE(pcl::rvv::offsetsFitU32<pcl::PointNormal>(limit));
}
