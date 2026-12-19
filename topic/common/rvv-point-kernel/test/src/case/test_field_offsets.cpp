/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：PointXYZ 的注册偏移与实际成员位置一致。
// 运行：make verify TEST_FILTER=RVVPointTraits.ReportsFieldOffsetsOfTheQueriedPointType
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_field_offsets.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <pcl/point_types.h>
#include <pcl/rvv_point_traits.h>

namespace {
namespace fields = pcl::fields;

static_assert(pcl::rvv::Fields<pcl::PointXYZI, fields::z, fields::intensity>::alignedF32);
static_assert(pcl::rvv::Fields<
              pcl::Normal, fields::normal_x, fields::normal_y, fields::normal_z, fields::curvature>::alignedF32);
static_assert(!pcl::rvv::Fields<pcl::PointXY, fields::x, fields::y, fields::z>::alignedF32);
static_assert(!pcl::rvv::Fields<pcl::PointXYZL, fields::x, fields::label>::alignedF32);
} // namespace

using XYZ = pcl::rvv::XYZFields<pcl::PointXYZI>;
static_assert(std::is_same_v<XYZ, pcl::rvv::Fields<pcl::PointXYZI, fields::x, fields::y, fields::z>>);
static_assert(XYZ::consecutiveF32);
static_assert(!pcl::rvv::Fields<pcl::PointXYZI, fields::y, fields::x, fields::z>::consecutiveF32);
static_assert(!pcl::rvv::Fields<pcl::PointXYZI, fields::x, fields::y, fields::z,
                               fields::intensity>::consecutiveF32);

TEST(RVVPointTraits, ReportsFieldOffsetsOfTheQueriedPointType)
{
  // 偏移属于当前 PointT，源点与目标点分别按各自类型取偏移。
  EXPECT_EQ(pcl::rvv::XYZFields<pcl::PointXYZ>::offsets[0],
            offsetof(pcl::PointXYZ, x));
  EXPECT_EQ(pcl::rvv::XYZFields<pcl::PointXYZ>::offsets[1],
            offsetof(pcl::PointXYZ, y));
  EXPECT_EQ(pcl::rvv::XYZFields<pcl::PointXYZ>::offsets[2],
            offsetof(pcl::PointXYZ, z));
}
