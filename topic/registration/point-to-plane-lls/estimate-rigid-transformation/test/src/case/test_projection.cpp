// 用已知刚体变换检查法线投影发生抵消时的平移和旋转。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_projection.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/point_types.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <array>
#include <cmath>

namespace {
using Vector = Eigen::Vector3f;

using Solver = pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ,
                                                                         pcl::PointNormal>;

lls_test::Pairs<>
makeTangentialPairs(std::size_t count, const Vector& normal, float scale)
{
  const std::array<Vector, 6> positions{Vector::UnitY(), -Vector::UnitY(),
                                        Vector::UnitZ(), -Vector::UnitZ(),
                                        Vector::UnitX(), -Vector::UnitX()};
  const std::array<Vector, 3> directions{Vector::UnitZ(), Vector::UnitX(), Vector::UnitY()};
  lls_test::Pairs<> pairs;
  auto& [source, target] = pairs;
  source.resize(count);
  target.resize(count);

  // 前面的约束给出单位旋转和沿 x 平移 -1，末两对的目标点沿切平面移动。
  for (std::size_t i = 0; i < count - 2; ++i) {
    const auto row = i % positions.size();
    source[i].getVector3fMap() = positions[row];
    target[i].getVector3fMap() = positions[row] - Vector::UnitX();
    target[i].getNormalVector3fMap() = directions[row / 2];
  }
  for (std::size_t i = count - 2; i < count; ++i) {
    source[i].getVector3fMap() = Vector::UnitX();
    target[i].getVector3fMap() = Vector(scale, -scale * (normal.x() / normal.y()), 0);
    target[i].getNormalVector3fMap() = normal;
  }

  return pairs;
}

void
checkTangentialDisplacement(std::size_t count, const Vector& normal, float scale)
{
  const auto [source, target] = makeTangentialPairs(count, normal, scale);
  Solver estimator;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimator.estimateRigidTransformation(source, target, matrix);
  ASSERT_TRUE(matrix.allFinite());
  const Vector translation = matrix.topRightCorner<3, 1>();
  const Eigen::Matrix3f rotation = matrix.topLeftCorner<3, 3>();
  EXPECT_LE((translation + Vector::UnitX()).cwiseAbs().maxCoeff(), 1e-6f) << translation;
  EXPECT_LE((rotation - Eigen::Matrix3f::Identity()).cwiseAbs().maxCoeff(), 1e-6f) << rotation;
  EXPECT_EQ(matrix.row(3), Eigen::RowVector4f(0, 0, 0, 1));
}
} // namespace

TEST(PointToPlaneLLSProjection, TangentialMotionPreservesRigidTransform)
{
  const float diagonal = std::sqrt(0.5f);
  checkTangentialDisplacement(68, Vector(diagonal, diagonal, 0), 0x1p25f);
}

TEST(PointToPlaneLLSProjection, NeighboringScalesAndNormals)
{
  // 分量比为带符号的二次幂，切向目标坐标在 float 中能精确表示。
  for (const Vector& normal : {Vector(1, 1, 0), Vector(-1, 1, 1), Vector(1, 2, -1),
                               Vector(2, -1, 0)}) {
    const Vector unit = normal.normalized();
    SCOPED_TRACE(unit.transpose());
    for (const float scale : {0x1p23f, 0x1p24f, 0x1p25f, 0x1p26f}) {
      SCOPED_TRACE(scale);
      for (const std::size_t count : {63u, 64u, 65u, 68u}) {
        SCOPED_TRACE(count);
        checkTangentialDisplacement(count, unit, scale);
      }
    }
  }
}

#if defined(__RVV10__)
TEST(PointToPlaneLLSProjection, MatchesIteratorAtAdjacentCoordinates)
{
  // 用同一构建中的普通迭代器作为兼容性基准，另保留下面相对几何真值的诊断。
  struct IteratorSolver : Solver {
    using Solver::estimateRigidTransformation;
  };
  const Vector normal = Vector(1, 1, 0).normalized();
  for (const float scale : {std::nextafter(0x1p25f, 0.f), std::nextafter(0x1p25f, 0x1p26f)}) {
    SCOPED_TRACE(scale);
    const auto [source, target] = makeTangentialPairs(68, normal, scale);
    pcl::ConstCloudIterator<pcl::PointXYZ> src(source);
    pcl::ConstCloudIterator<pcl::PointNormal> tgt(target);
    Eigen::Matrix4f reference, actual, direct;
    IteratorSolver{}.estimateRigidTransformation(src, tgt, reference);
    Solver{}.estimateRigidTransformation(source, target, actual);
    ASSERT_TRUE(pcl::registration::detail::estimatePointToPlaneLLSFullCloudBlockRVVFusedFormula(
        source, target, direct));
    ASSERT_TRUE(reference.allFinite());
    ASSERT_TRUE(actual.allFinite());
    EXPECT_EQ(actual, direct);
    EXPECT_LE((actual - reference).cwiseAbs().maxCoeff(), 1e-4f);
  }
}

TEST(PointToPlaneLLSWideProjection, AdjacentTangentialCoordinates)
{
  // 2^25 两边的相邻 float 仍严格沿切平面，单精度投影的首项舍入会破坏抵消。
  const Vector normal = Vector(1, 1, 0).normalized();
  for (const float scale : {std::nextafter(0x1p25f, 0.f), std::nextafter(0x1p25f, 0x1p26f)}) {
    SCOPED_TRACE(scale);
    checkTangentialDisplacement(68, normal, scale);
  }
}
#endif
