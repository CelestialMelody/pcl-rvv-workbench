// 检查坐标及法线的实际偏移，覆盖跨步分段与有间隔的逐字段加载。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_field_offsets.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/register_point_struct.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

struct OffsetSource {
  float prefix = 100;
  float x, y, z;
};

struct GappedSource {
  float x;
  float gap = 100;
  float y, z;
};

struct GappedTarget {
  float prefix = 100;
  float x, y;
  float gap = 100;
  float z;
  float normal_x;
  float normal_gap = 100;
  float normal_y, normal_z;
  // 普通迭代器通过 normal[] 访问与注册字段相同的三项值。
  float normal[3];
};

POINT_CLOUD_REGISTER_POINT_STRUCT(OffsetSource, (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(GappedSource, (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(GappedTarget,
                                  (float, x, x)(float, y, y)(float, z, z)
                                  (float, normal_x, normal_x)(float, normal_y, normal_y)
                                  (float, normal_z, normal_z))

namespace {
template <typename Source, typename Target>
void
checkOffsets()
{
  auto [source, target] = lls_test::make_pairs<Source, Target>(129);
  for (auto& point : target) {
    point.normal[0] = point.normal_x;
    point.normal[1] = point.normal_y;
    point.normal[2] = point.normal_z;
  }

  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  pcl::registration::TransformationEstimationPointToPlaneLLS<Source, Target> estimator;
  estimator.estimateRigidTransformation(source, target, matrix);
  ASSERT_TRUE(matrix.allFinite());
  EXPECT_LE((matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff(),
            lls_test::matrix_tolerance);
#if defined(__RVV10__)
  Eigen::Matrix4f direct;
  ASSERT_TRUE(pcl::registration::detail::estimatePointToPlaneLLSFullCloudBlockRVVFusedFormula(
      source, target, direct));
  EXPECT_EQ(matrix, direct);
#endif
}
} // namespace

TEST(PointToPlaneLLS, ReadsRegisteredOffsets)
{
  checkOffsets<OffsetSource, GappedTarget>();
  checkOffsets<GappedSource, pcl::PointNormal>();
}
