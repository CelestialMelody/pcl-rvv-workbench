// 用六条可手算的独立约束验证点数、方程与公开求解。由主题 make verify 运行。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_six_constraints.cpp.md。
#include <pcl/point_types.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <array>
#include <limits>

TEST(PointToPlaneLLS, SolvesSixIndependentConstraints)
{
  using Vector = Eigen::Vector3f;
  const std::array<Vector, 6> positions = {
      Vector::UnitY(), -Vector::UnitY(), Vector::UnitZ(), -Vector::UnitZ(),
      Vector::UnitX(), -Vector::UnitX()};
  const std::array<Vector, 3> normals = {Vector::UnitZ(), Vector::UnitX(), Vector::UnitY()};
  const Vector shift(0, 0, 0.25f);
  constexpr std::size_t repetitions = 11;
  constexpr std::size_t accepted = 6 * repetitions;
  pcl::PointCloud<pcl::PointXYZ> source(accepted + 1, 1);
  pcl::PointCloud<pcl::PointNormal> target(accepted + 1, 1);

  // 每组六行都给系数矩阵增加 2I，给右端的最后一项增加 0.5。
  // 重复到超过 64 对，再在第一对后插入一条含 NaN 的配对。
  for (std::size_t i = 0; i < accepted; ++i) {
    const std::size_t index = i == 0 ? 0 : i + 1;
    const std::size_t row = i % positions.size();
    source[index].getVector3fMap() = positions[row];
    target[index].getVector3fMap() = positions[row] + shift;
    target[index].getNormalVector3fMap() = normals[row / 2];
  }
  source[1] = source[0];
  target[1] = target[0];
  source[1].y = std::numeric_limits<float>::quiet_NaN();
  source.is_dense = false;

#if defined(__RVV10__)
  pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
  ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
      source, target, equation));
  EXPECT_EQ(equation.accepted_points, accepted);
  const Eigen::Matrix<double, 6, 6> coefficients =
      22 * Eigen::Matrix<double, 6, 6>::Identity();
  Eigen::Matrix<double, 6, 1> rhs = Eigen::Matrix<double, 6, 1>::Zero();
  rhs(5) = 5.5;
  EXPECT_EQ(equation.ata, coefficients);
  EXPECT_EQ(equation.atb, rhs);

  Eigen::Matrix4f vector_matrix;
  EXPECT_TRUE(
      pcl::registration::detail::estimatePointToPlaneLLSFullCloudBlockRVVFusedFormula(
          source, target, vector_matrix));
#endif

  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected.topRightCorner<3, 1>() = shift;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  estimate.estimateRigidTransformation(source, target, matrix);
  EXPECT_EQ(matrix, expected);
}
