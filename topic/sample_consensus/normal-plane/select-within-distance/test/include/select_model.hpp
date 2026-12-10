// 选点用例通过公开入口运行，用派生类型读回模型保存的残差。
// 使用方法见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/include/select_model.hpp.md。
#pragma once

#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_normal_plane.h>

namespace normal_plane_select_test {
#if defined(__RVV10__)
inline constexpr double residual_tolerance = NORMAL_PLANE_SELECT_RESIDUAL_TOLERANCE;
inline constexpr bool direct_threshold = NORMAL_PLANE_SELECT_DIRECT_THRESHOLD != 0;
inline constexpr bool direct_input_formula = NORMAL_PLANE_SELECT_DIRECT_INPUT_FORMULA != 0;
#else
inline constexpr double residual_tolerance = 0.0;
inline constexpr bool direct_threshold = false;
inline constexpr bool direct_input_formula = false;
#endif

template <typename Point = pcl::PointXYZ, typename Normal = pcl::Normal>
struct Model : pcl::SampleConsensusModelNormalPlane<Point, Normal> {
  using Base = pcl::SampleConsensusModelNormalPlane<Point, Normal>;
  using Base::Base;
  using Base::error_sqr_dists_;
};
} // namespace normal_plane_select_test
