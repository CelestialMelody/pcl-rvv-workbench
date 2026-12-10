#pragma once

#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_normal_plane.h>

#include <cstdint>

namespace normal_plane_test {

#if defined(__RVV10__)
inline constexpr bool explicit_rvv = sizeof(pcl::index_t) == sizeof(std::uint32_t);
#else
inline constexpr bool explicit_rvv = false;
#endif

// 用同一个 PCL 模型分别调用公开入口和受保护的普通计数。
template <typename PointT = pcl::PointXYZ, typename PointNT = pcl::Normal>
struct NormalPlaneModel : pcl::SampleConsensusModelNormalPlane<PointT, PointNT> {
  using Base = pcl::SampleConsensusModelNormalPlane<PointT, PointNT>;
  using Base::Base;
  using Base::countWithinDistanceStandard;
};

} // namespace normal_plane_test
