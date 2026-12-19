// 公开平面内点计数的测试支撑，供 test/src/case 使用。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/include/plane_count_test.hpp.md。
#pragma once
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_plane.h>
#include <gtest/gtest.h>

namespace plane_count_test {

template <typename PointT>
struct Model : pcl::SampleConsensusModelPlane<PointT> {
  using Base = pcl::SampleConsensusModelPlane<PointT>;
  using Base::Base;
  using Base::countWithinDistanceStandard;
#ifdef __RVV10__
  using Base::countWithinDistanceRVV;
#endif
};

template <typename PointT>
void check_count(const Model<PointT>& model, const Eigen::VectorXf& plane,
                 double threshold, std::size_t expected)
{
  EXPECT_EQ(expected, model.countWithinDistanceStandard(plane, threshold));
  const pcl::SampleConsensusModel<PointT>& public_model = model;
  EXPECT_EQ(expected, public_model.countWithinDistance(plane, threshold));
}

} // namespace plane_count_test
