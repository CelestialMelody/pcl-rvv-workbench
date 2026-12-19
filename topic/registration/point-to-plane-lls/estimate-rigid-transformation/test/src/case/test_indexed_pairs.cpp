// 检查三种公开配对重载、原始点号、正规方程和完整回退。
// 文件说明见
// doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_indexed_pairs.cpp.md。
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>
#include <pcl/register_point_struct.h>

#include "lls_fixture.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <numeric>

struct IndexedLLSDoubleSource {
  double x, y, z;
};
struct IndexedLLSDoubleTarget {
  double x, y, z, normal_x, normal_y, normal_z;
  double normal[3];
};
struct IndexedLLSGappedSource {
  float prefix = 100.f;
  float x, y, gap = 100.f, z;
};
struct IndexedLLSGappedTarget {
  float x, gap = 100.f, y, z;
  float normal_x, normal_gap = 100.f, normal_y, normal_z;
  float normal[3];
};
// PCL permits a wrapper whose registered POD has the same size. Mixed access
// control makes the actual wrapper non-standard-layout and exercises the gather gate.
struct IndexedLLSWrapperSourcePod {
  float x, y, z, padding;
};
class IndexedLLSWrapperSource {
public:
  float x, y, z;

private:
  float padding = 0;
};
struct IndexedLLSWrapperTargetPod {
  float x, y, z, normal_x, normal_y, normal_z, normal[3], padding;
};
class IndexedLLSWrapperTarget {
public:
  float x, y, z, normal_x, normal_y, normal_z, normal[3];

private:
  float padding = 0;
};
POINT_CLOUD_REGISTER_POINT_STRUCT(IndexedLLSWrapperSourcePod,
                                  (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_WRAPPER(IndexedLLSWrapperSource, IndexedLLSWrapperSourcePod)
POINT_CLOUD_REGISTER_POINT_STRUCT(
    IndexedLLSWrapperTargetPod,
    (float, x, x)(float, y, y)(float, z, z)(float, normal_x, normal_x)(
        float, normal_y, normal_y)(float, normal_z, normal_z))
POINT_CLOUD_REGISTER_POINT_WRAPPER(IndexedLLSWrapperTarget, IndexedLLSWrapperTargetPod)
POINT_CLOUD_REGISTER_POINT_STRUCT(IndexedLLSDoubleSource,
                                  (double, x, x)(double, y, y)(double, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(
    IndexedLLSDoubleTarget,
    (double, x, x)(double, y, y)(double, z, z)(double, normal_x, normal_x)(
        double, normal_y, normal_y)(double, normal_z, normal_z))
POINT_CLOUD_REGISTER_POINT_STRUCT(IndexedLLSGappedSource,
                                  (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(
    IndexedLLSGappedTarget,
    (float, x, x)(float, y, y)(float, z, z)(float, normal_x, normal_x)(
        float, normal_y, normal_y)(float, normal_z, normal_z))

namespace {

enum class Pairing { Correspondences, SourceIndices, BothIndices };
const char*
pairing_name(Pairing pairing)
{
  switch (pairing) {
  case Pairing::Correspondences:
    return "corrs";
  case Pairing::SourceIndices:
    return "source_indices";
  case Pairing::BothIndices:
    return "both_indices";
  }
  return "unknown";
}

template <typename Source, typename Target>
struct IndexedPairs {
  lls_test::Pairs<Source, Target> logical;
  pcl::PointCloud<Source> source;
  pcl::PointCloud<Target> target;
  pcl::Indices src_indices, tgt_indices;
  pcl::Correspondences corrs;

  IndexedPairs(lls_test::Pairs<Source, Target> input, bool repeats)
  : logical(std::move(input))
  {
    const auto count = logical.source.size();
    source.resize(count + 23);
    target.resize(count + 41);
    pcl::Indices src_order(source.size()), tgt_order(target.size());
    std::iota(src_order.begin(), src_order.end(), 0);
    std::iota(tgt_order.begin(), tgt_order.end(), 0);
    std::mt19937 src_random(137), tgt_random(819);
    std::shuffle(src_order.begin(), src_order.end(), src_random);
    std::shuffle(tgt_order.begin(), tgt_order.end(), tgt_random);
    // 保证点号超过配对条数，同时两云有不同大小和独立的乱序。
    std::iter_swap(src_order.begin(),
                   std::find(src_order.begin(), src_order.end(), source.size() - 1));
    std::iter_swap(tgt_order.begin(),
                   std::find(tgt_order.begin(), tgt_order.end(), target.size() - 1));
    src_indices.assign(src_order.begin(), src_order.begin() + count);
    tgt_indices.assign(tgt_order.begin(), tgt_order.begin() + count);
    if (repeats && count > 10) {
      // 同一源点匹配不同目标记录，同一目标匹配不同源记录，以及完全重复的点对。
      logical.source[5] = logical.source[2];
      logical.target[5] = logical.target[2];
      src_indices[5] = src_indices[2];
      logical.source[6] = logical.source[2];
      logical.target[6] = logical.target[2];
      tgt_indices[6] = tgt_indices[2];
      logical.source[7] = logical.source[2];
      logical.target[7] = logical.target[2];
      src_indices[7] = src_indices[2];
      tgt_indices[7] = tgt_indices[2];
    }
    for (std::size_t i = 0; i < count; ++i) {
      source[src_indices[i]] = logical.source[i];
      target[tgt_indices[i]] = logical.target[i];
      // 距离/权重不参与普通点到平面最小二乘。包含非有限值可检出误用权重。
      const float distance = i % 7 == 0 ? std::numeric_limits<float>::quiet_NaN()
                                        : static_cast<float>(i % 19) * 2.f;
      corrs.emplace_back(src_indices[i], tgt_indices[i], distance);
    }
  }

  const pcl::PointCloud<Target>&
  target_for(Pairing pairing) const
  {
    return pairing == Pairing::SourceIndices ? logical.target : target;
  }

  template <typename Scalar>
  void
  invoke(Pairing pairing, Eigen::Matrix<Scalar, 4, 4>& matrix) const
  {
    pcl::registration::TransformationEstimationPointToPlaneLLS<Source, Target, Scalar>
        estimate;
    switch (pairing) {
    case Pairing::Correspondences:
      estimate.estimateRigidTransformation(source, target, corrs, matrix);
      break;
    case Pairing::SourceIndices:
      estimate.estimateRigidTransformation(source, src_indices, logical.target, matrix);
      break;
    case Pairing::BothIndices:
      estimate.estimateRigidTransformation(
          source, src_indices, target, tgt_indices, matrix);
      break;
    }
  }

  template <typename Scalar>
  Eigen::Matrix<Scalar, 4, 4>
  ordinary() const
  {
    using Estimator = pcl::registration::
        TransformationEstimationPointToPlaneLLS<Source, Target, Scalar>;
    struct IteratorEstimator : Estimator {
      using Estimator::estimateRigidTransformation;
    };
    // 直接遍历未打乱的逻辑配对，独立于被测重载的索引提取。
    pcl::ConstCloudIterator<Source> src(logical.source);
    pcl::ConstCloudIterator<Target> tgt(logical.target);
    Eigen::Matrix<Scalar, 4, 4> reference;
    IteratorEstimator{}.estimateRigidTransformation(src, tgt, reference);
    return reference;
  }
};

template <typename Matrix>
void
expect_same_result(const Matrix& actual, const Matrix& reference, double tolerance)
{
  for (int i = 0; i < 16; ++i) {
    if (std::isfinite(reference(i)))
      EXPECT_NEAR(actual(i), reference(i), tolerance) << i;
    else if (std::isnan(reference(i)))
      EXPECT_TRUE(std::isnan(actual(i))) << i;
    else
      EXPECT_EQ(actual(i), reference(i)) << i;
  }
}

#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
namespace detail = pcl::registration::detail;

template <typename Source, typename Target>
bool
build_equation(const IndexedPairs<Source, Target>& input,
               Pairing pairing,
               detail::PointToPlaneLLSNormalEquation& eq)
{
  if (pairing == Pairing::Correspondences)
    return detail::buildPointToPlaneLLSIndexedBlockRVV<true>(
        input.source, input.target, input.corrs, nullptr, eq);
  if (pairing == Pairing::SourceIndices)
    return detail::buildPointToPlaneLLSIndexedBlockRVV<false>(
        input.source, input.logical.target, input.src_indices, nullptr, eq);
  return detail::buildPointToPlaneLLSIndexedBlockRVV<true>(
      input.source, input.target, input.src_indices, &input.tgt_indices, eq);
}

template <typename Source, typename Target, typename Scalar>
bool
try_indexed(const IndexedPairs<Source, Target>& input,
            Pairing pairing,
            Eigen::Matrix<Scalar, 4, 4>& matrix)
{
  if (pairing == Pairing::Correspondences)
    return detail::estimatePointToPlaneLLSIndexedRVV<true>(
        input.source, input.target, input.corrs, nullptr, matrix);
  if (pairing == Pairing::SourceIndices)
    return detail::estimatePointToPlaneLLSIndexedRVV<false>(
        input.source, input.logical.target, input.src_indices, nullptr, matrix);
  return detail::estimatePointToPlaneLLSIndexedRVV<true>(
      input.source, input.target, input.src_indices, &input.tgt_indices, matrix);
}

// 对每个通道先检查原始点号，再检查取字段形成的实际行，独立于方程求和。
void
check_rows(const IndexedPairs<pcl::PointNormal, pcl::PointXYZINormal>& input,
           Pairing pairing)
{
  using Source = pcl::PointNormal;
  using Target = pcl::PointXYZINormal;
  const auto* src = reinterpret_cast<const std::uint8_t*>(input.source.data());
  const auto* tgt =
      reinterpret_cast<const std::uint8_t*>(input.target_for(pairing).data());
  for (std::size_t i = 0; i < input.src_indices.size();) {
    const auto vl = __riscv_vsetvl_e32m1(input.src_indices.size() - i);
    vuint32m2_t si, ti;
    vfloat32m1_t a, b, c, d, nx, ny, nz;
    vbool32_t keep;
    if (pairing == Pairing::Correspondences) {
      detail::loadPointToPlaneLLSPairIndices<true>(input.corrs, nullptr, i, vl, si, ti);
      detail::loadPointToPlaneLLSIndexedReductionVectors<true, Source, Target>(
          src, tgt, input.corrs, nullptr, i, vl, a, b, c, d, nx, ny, nz, keep);
    }
    else if (pairing == Pairing::SourceIndices) {
      detail::loadPointToPlaneLLSPairIndices<false>(
          input.src_indices, nullptr, i, vl, si, ti);
      detail::loadPointToPlaneLLSIndexedReductionVectors<false, Source, Target>(
          src, tgt, input.src_indices, nullptr, i, vl, a, b, c, d, nx, ny, nz, keep);
    }
    else {
      detail::loadPointToPlaneLLSPairIndices<true>(
          input.src_indices, &input.tgt_indices, i, vl, si, ti);
      detail::loadPointToPlaneLLSIndexedReductionVectors<true, Source, Target>(
          src,
          tgt,
          input.src_indices,
          &input.tgt_indices,
          i,
          vl,
          a,
          b,
          c,
          d,
          nx,
          ny,
          nz,
          keep);
    }
    std::array<std::uint32_t, 64> src_lanes{}, tgt_lanes{};
    __riscv_vse32_v_u32m2(src_lanes.data(), si, vl);
    if (pairing != Pairing::SourceIndices)
      __riscv_vse32_v_u32m2(tgt_lanes.data(), ti, vl);
    std::array<std::array<float, 64>, 7> lanes;
    __riscv_vse32_v_f32m1(lanes[0].data(), a, vl);
    __riscv_vse32_v_f32m1(lanes[1].data(), b, vl);
    __riscv_vse32_v_f32m1(lanes[2].data(), c, vl);
    __riscv_vse32_v_f32m1(lanes[3].data(), nx, vl);
    __riscv_vse32_v_f32m1(lanes[4].data(), ny, vl);
    __riscv_vse32_v_f32m1(lanes[5].data(), nz, vl);
    __riscv_vse32_v_f32m1(lanes[6].data(), d, vl);
    for (std::size_t k = 0; k < vl; ++k) {
      SCOPED_TRACE(i + k);
      EXPECT_EQ(src_lanes[k], input.src_indices[i + k]);
      if (pairing != Pairing::SourceIndices)
        EXPECT_EQ(tgt_lanes[k], input.tgt_indices[i + k]);
      const Eigen::Vector3d p =
          input.logical.source[i + k].getVector3fMap().cast<double>();
      const Eigen::Vector3d q =
          input.logical.target[i + k].getVector3fMap().cast<double>();
      const Eigen::Vector3d n =
          input.logical.target[i + k].getNormalVector3fMap().cast<double>();
      Eigen::Matrix<double, 7, 1> expected = Eigen::Matrix<double, 7, 1>::Zero();
      if (p.allFinite() && q.allFinite() && n.allFinite())
        expected << p.cross(n), n, n.dot(q - p);
      for (int field = 0; field < 7; ++field)
        EXPECT_NEAR(lanes[field][k], expected(field), 3e-5);
    }
    i += vl;
  }
}

void
check_equation(const IndexedPairs<pcl::PointNormal, pcl::PointXYZINormal>& input,
               Pairing pairing)
{
  using Row = Eigen::Matrix<double, 6, 1>;
  detail::PointToPlaneLLSNormalEquation expected, magnitude, actual;
  for (std::size_t i = 0; i < input.logical.source.size(); ++i) {
    const Eigen::Vector3d p = input.logical.source[i].getVector3fMap().cast<double>();
    const Eigen::Vector3d q = input.logical.target[i].getVector3fMap().cast<double>();
    const Eigen::Vector3d n =
        input.logical.target[i].getNormalVector3fMap().cast<double>();
    if (!p.allFinite() || !q.allFinite() || !n.allFinite())
      continue;
    ++expected.accepted_points;
    Row row;
    row << p.cross(n), n;
    const double rhs = n.dot(q - p);
    expected.ata += row * row.transpose();
    expected.atb += row * rhs;
    magnitude.ata += row.cwiseAbs() * row.cwiseAbs().transpose();
    magnitude.atb += row.cwiseAbs() * std::abs(rhs);
  }
  ASSERT_TRUE(build_equation(input, pairing, actual));
  EXPECT_EQ(actual.accepted_points, expected.accepted_points);
  constexpr double tolerance = 80 * std::numeric_limits<float>::epsilon();
  double ata_error = 0, atb_error = 0;
  for (int r = 0; r < 6; ++r) {
    for (int c = 0; c <= r; ++c) {
      const double error = std::abs(actual.ata(r, c) - expected.ata(r, c)) /
                           std::max(1., magnitude.ata(r, c));
      EXPECT_LE(error, tolerance) << r << ',' << c;
      ata_error = std::max(ata_error, error);
    }
    const double error =
        std::abs(actual.atb(r) - expected.atb(r)) / std::max(1., magnitude.atb(r));
    EXPECT_LE(error, tolerance) << r;
    atb_error = std::max(atb_error, error);
  }
  std::cout << "pairing=" << pairing_name(pairing)
            << " points=" << input.src_indices.size()
            << " accepted=" << actual.accepted_points << " AtA_error=" << ata_error
            << " Atb_error=" << atb_error << '\n';
}
#endif

void
check_pairing(Pairing pairing)
{
  SCOPED_TRACE(pairing_name(pairing));
  double max_iterator_error = 0;
  double max_known_error = 0;
  for (std::size_t count : {63u, 64u, 65u, 131u, 8195u}) {
    SCOPED_TRACE(count);
    auto logical = lls_test::make_pairs<pcl::PointNormal, pcl::PointXYZINormal>(count);
    // 各种无效字段分布于不同块，未参与计算的源法线与目标强度可以为 NaN。
    const auto nan = std::numeric_limits<float>::quiet_NaN();
    logical.source[0].x = nan;
    logical.target[8].z = std::numeric_limits<float>::infinity();
    logical.target[31].normal_y = nan;
    logical.source[count - 2].y = -std::numeric_limits<float>::infinity();
    logical.target.back().normal_z = nan;
    logical.source[10].normal_x = nan;
    logical.target[10].intensity = nan;
    logical.target[11].getNormalVector3fMap().setZero();
    IndexedPairs input(std::move(logical), true);
#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
    check_rows(input, pairing);
    if (count >= 64) {
      check_equation(input, pairing);
      // 再让独立参考覆盖非精确乘积、符号抵消及跨块和。
      auto perturbed = input.logical;
      for (std::size_t j = 0; j < count; ++j) {
        perturbed.source[j].z *= 1.013f;
        perturbed.target[j].x *= 0.997f;
        perturbed.target[j].normal_y *= 0.877f;
      }
      check_equation(IndexedPairs(std::move(perturbed), true), pairing);
    }
#endif
    for (bool dense : {false, true}) {
      input.source.is_dense = input.target.is_dense = input.logical.target.is_dense =
          dense;
      Eigen::Matrix4f actual = Eigen::Matrix4f::Constant(-7);
      input.invoke(pairing, actual);
      ASSERT_TRUE(actual.allFinite());
      const Eigen::Matrix4f ordinary = input.ordinary<float>();
      expect_same_result(actual, ordinary, lls_test::matrix_tolerance);
      max_iterator_error =
          std::max(max_iterator_error,
                   static_cast<double>((actual - ordinary).cwiseAbs().maxCoeff()));
      max_known_error =
          std::max(max_known_error,
                   static_cast<double>(
                       (actual - lls_test::expected_matrix()).cwiseAbs().maxCoeff()));
      EXPECT_LE((actual - lls_test::expected_matrix()).cwiseAbs().maxCoeff(),
                lls_test::matrix_tolerance);
      EXPECT_EQ(actual.row(3), Eigen::RowVector4f(0, 0, 0, 1));
#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
      Eigen::Matrix4f trial = Eigen::Matrix4f::Constant(-7);
      EXPECT_EQ(try_indexed(input, pairing, trial), count >= 64);
      if (count >= 64)
        EXPECT_EQ(actual, trial);
      else
        EXPECT_EQ(trial, Eigen::Matrix4f::Constant(-7));
#endif
    }
  }
  std::cout << "pairing=" << pairing_name(pairing)
            << " max_iterator_matrix_error=" << max_iterator_error
            << " max_known_matrix_error=" << max_known_error << '\n';
}

void
check_fallback(Pairing pairing)
{
  SCOPED_TRACE(pairing_name(pairing));
  const auto sentinel = Eigen::Matrix4f::Constant(-7).eval();
  // 空输入保留普通求解器的奇异方程行为，包括非有限矩阵项。
  IndexedPairs empty(lls_test::make_pairs(0), false);
  Eigen::Matrix4f actual = sentinel;
  empty.invoke(pairing, actual);
  expect_same_result(actual, empty.ordinary<float>(), 0.);

  IndexedPairs normal(lls_test::make_pairs(131), false);
  Eigen::Matrix4d double_result;
  normal.invoke(pairing, double_result);
  expect_same_result(double_result, normal.ordinary<double>(), 0.);
  IndexedPairs nonfloat(lls_test::make_pairs<IndexedLLSDoubleSource>(131), false);
  nonfloat.invoke(pairing, actual);
  expect_same_result(actual, nonfloat.ordinary<float>(), 0.);

  auto double_target = lls_test::make_pairs<pcl::PointXYZ, IndexedLLSDoubleTarget>(131);
  for (auto& p : double_target.target) {
    p.normal[0] = p.normal_x;
    p.normal[1] = p.normal_y;
    p.normal[2] = p.normal_z;
  }
  IndexedPairs nonfloat_target(std::move(double_target), false);
  nonfloat_target.invoke(pairing, actual);
  expect_same_result(actual, nonfloat_target.ordinary<float>(), 0.);

  IndexedPairs wrapper_source(lls_test::make_pairs<IndexedLLSWrapperSource>(131),
                              false);
  wrapper_source.invoke(pairing, actual);
  expect_same_result(actual, wrapper_source.ordinary<float>(), 0.);
  auto wrapped_target =
      lls_test::make_pairs<pcl::PointXYZ, IndexedLLSWrapperTarget>(131);
  for (auto& p : wrapped_target.target) {
    p.normal[0] = p.normal_x;
    p.normal[1] = p.normal_y;
    p.normal[2] = p.normal_z;
  }
  IndexedPairs wrapper_target(std::move(wrapped_target), false);
  wrapper_target.invoke(pairing, actual);
  expect_same_result(actual, wrapper_target.ordinary<float>(), 0.);

  auto near = lls_test::make_pairs(131);
  for (std::size_t i = 0; i < near.source.size(); ++i) {
    const float sign = i % 2 == 0 ? 1.f : -1.f;
    const auto group = (i % 6) / 2;
    const std::array<Eigen::Vector3f, 3> positions{
        Eigen::Vector3f(0, 1.f + sign * 0x1p-13f, 0),
        sign * Eigen::Vector3f::UnitZ(),
        sign * Eigen::Vector3f::UnitX()};
    const std::array<Eigen::Vector3f, 3> normals{
        Eigen::Vector3f::UnitZ(), Eigen::Vector3f::UnitX(), Eigen::Vector3f::UnitY()};
    near.source[i].getVector3fMap() = near.target[i].getVector3fMap() =
        positions[group];
    near.target[i].getNormalVector3fMap() = normals[group];
  }
  IndexedPairs nearly_singular(std::move(near), false);
  nearly_singular.invoke(pairing, actual);
  EXPECT_EQ(actual, Eigen::Matrix4f::Identity());
  expect_same_result(actual, nearly_singular.ordinary<float>(), 0.);

  // 近退化、有限且带非零平移的约束跨越两整块和三点尾批。
  // 若回退仅从尾批开始，将无法得到完整的六自由度解。
  auto offset = lls_test::make_pairs(131);
  constexpr float center = 2048.f;
  constexpr float angle = 0x1p-13f;
  for (std::size_t i = 0; i < offset.source.size(); ++i) {
    const float sign = i % 2 == 0 ? 1.f : -1.f;
    const auto group = (i % 6) / 2;
    const std::array<Eigen::Vector3f, 3> positions{Eigen::Vector3f(0, center + sign, 0),
                                                   sign * Eigen::Vector3f::UnitZ(),
                                                   sign * Eigen::Vector3f::UnitX()};
    const std::array<Eigen::Vector3f, 3> normals{
        Eigen::Vector3f::UnitZ(), Eigen::Vector3f::UnitX(), Eigen::Vector3f::UnitY()};
    offset.source[i].getVector3fMap() = positions[group];
    offset.target[i].getVector3fMap() =
        positions[group] + Eigen::Vector3f(0, 0, group == 0 ? sign * angle : 0.f);
    offset.target[i].getNormalVector3fMap() = normals[group];
  }
  // 两个整块和尾批分别含无效项，其余重复项仍按原点对顺序累加。
  offset.source[9].x = std::numeric_limits<float>::quiet_NaN();
  offset.target[70].normal_y = std::numeric_limits<float>::infinity();
  offset.target[129].z = std::numeric_limits<float>::quiet_NaN();
  IndexedPairs offset_fallback(std::move(offset), true);
  offset_fallback.invoke(pairing, actual);
  Eigen::Matrix4f known_offset = Eigen::Matrix4f::Identity();
  known_offset.topLeftCorner<3, 3>() =
      Eigen::AngleAxisf(angle, Eigen::Vector3f::UnitX()).toRotationMatrix();
  known_offset(2, 3) = -center * angle;
  expect_same_result(actual, offset_fallback.ordinary<float>(), 0.);
  expect_same_result(actual, known_offset, 1e-6);

  auto overflow = lls_test::make_pairs(131);
  // 首两块均正常，最后一对有限字段的建行溢出。回退必须从原始配对重算。
  overflow.source.back().z = 0x1p127f;
  overflow.target.back().normal_y = 4.f;
  IndexedPairs nonfinite_row(std::move(overflow), false);
  nonfinite_row.invoke(pairing, actual);
  expect_same_result(actual, nonfinite_row.ordinary<float>(), 0.);

#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
  detail::PointToPlaneLLSNormalEquation eq;
  for (const auto* input : {&empty, &nonfinite_row}) {
    Eigen::Matrix4f trial = sentinel;
    EXPECT_FALSE(try_indexed(*input, pairing, trial));
    EXPECT_EQ(trial, sentinel);
  }
  for (const auto* input : {&nearly_singular, &offset_fallback}) {
    ASSERT_TRUE(build_equation(*input, pairing, eq));
    ASSERT_TRUE(eq.ata.allFinite() && eq.atb.allFinite());
    Eigen::Matrix4f trial = sentinel;
    EXPECT_FALSE(detail::trySolvePointToPlaneLLSNormalEquation(eq, trial));
    EXPECT_EQ(trial, sentinel);
#if defined(LLS_DIRECT_RETRY)
    // 首次求解被拒绝后，从原始索引重建普通方程并写出完整结果。
    ASSERT_TRUE(try_indexed(*input, pairing, trial));
    expect_same_result(trial, input->ordinary<float>(), 0.);
#else
    EXPECT_FALSE(try_indexed(*input, pairing, trial));
    EXPECT_EQ(trial, sentinel);
#endif
  }
  EXPECT_FALSE(build_equation(nonfloat, pairing, eq));
  EXPECT_FALSE(build_equation(nonfloat_target, pairing, eq));
  static_assert(pcl::rvv::XYZFields<IndexedLLSWrapperSource>::podAlignedF32);
  static_assert(pcl::rvv::XYZFields<IndexedLLSWrapperTarget>::podAlignedF32 &&
              pcl::rvv::NormalFields<IndexedLLSWrapperTarget>::podAlignedF32);
  static_assert(!std::is_standard_layout_v<IndexedLLSWrapperSource>);
  static_assert(!std::is_standard_layout_v<IndexedLLSWrapperTarget>);
  EXPECT_FALSE(build_equation(wrapper_source, pairing, eq));
  EXPECT_FALSE(build_equation(wrapper_target, pairing, eq));
  // 调试级别需保留普通估计器的损失日志，因而拒绝索引 RVV。
  const auto verbosity = pcl::console::getVerbosityLevel();
  pcl::console::setVerbosityLevel(pcl::console::L_DEBUG);
  Eigen::Matrix4f debug_trial = sentinel;
  const bool debug_vector = try_indexed(normal, pairing, debug_trial);
  normal.invoke(pairing, actual);
  pcl::console::setVerbosityLevel(verbosity);
  EXPECT_FALSE(debug_vector);
  EXPECT_EQ(debug_trial, sentinel);
  expect_same_result(actual, normal.ordinary<float>(), 0.);
  Eigen::Matrix4d trial_double = Eigen::Matrix4d::Constant(-7);
  EXPECT_FALSE(try_indexed(normal, pairing, trial_double));
  EXPECT_EQ(trial_double, Eigen::Matrix4d::Constant(-7));
  ASSERT_TRUE(build_equation(nonfinite_row, pairing, eq));
  EXPECT_FALSE(eq.ata.allFinite() && eq.atb.allFinite());
#endif
}

void
check_projection(Pairing pairing)
{
  using V = Eigen::Vector3f;
  for (float scale :
       {0x1p25f, std::nextafter(0x1p25f, 0.f), std::nextafter(0x1p25f, 0x1p26f)}) {
    auto logical = lls_test::make_pairs(131);
    const std::array<V, 6> positions{
        V::UnitY(), -V::UnitY(), V::UnitZ(), -V::UnitZ(), V::UnitX(), -V::UnitX()};
    const std::array<V, 3> normals{V::UnitZ(), V::UnitX(), V::UnitY()};
    for (std::size_t i = 0; i < logical.source.size(); ++i) {
      const auto j = i % 6;
      logical.source[i].getVector3fMap() = positions[j];
      logical.target[i].getVector3fMap() = positions[j] - V::UnitX();
      logical.target[i].getNormalVector3fMap() = normals[j / 2];
    }
    for (std::size_t i = logical.source.size() - 2; i < logical.source.size(); ++i) {
      logical.source[i].getVector3fMap() = V::UnitX();
      logical.target[i].getVector3fMap() = V(scale, -scale, 0);
      logical.target[i].getNormalVector3fMap() = V(1, 1, 0).normalized();
    }
    IndexedPairs input(std::move(logical), false);
    Eigen::Matrix4f actual;
    input.invoke(pairing, actual);
    ASSERT_TRUE(actual.allFinite());
    const Eigen::Matrix4f ordinary = input.ordinary<float>();
    expect_same_result(actual, ordinary, 1e-4);
    Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
    expected(0, 3) = -1.f;
    std::cout << "pairing=" << pairing_name(pairing)
              << " projection_scale=" << std::hexfloat << scale << std::defaultfloat
              << " iterator_matrix_error=" << (actual - ordinary).cwiseAbs().maxCoeff()
              << " known_matrix_error=" << (actual - expected).cwiseAbs().maxCoeff()
              << '\n';
    if (scale == 0x1p25f)
      expect_same_result(actual, expected, 1e-6);
#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
    Eigen::Matrix4f trial;
    ASSERT_TRUE(try_indexed(input, pairing, trial));
    EXPECT_EQ(actual, trial);
#endif
  }
}

void
check_layout_and_geometry(Pairing pairing)
{
  auto gapped =
      lls_test::make_pairs<IndexedLLSGappedSource, IndexedLLSGappedTarget>(129);
  for (auto& p : gapped.target) {
    p.normal[0] = p.normal_x;
    p.normal[1] = p.normal_y;
    p.normal[2] = p.normal_z;
  }
  IndexedPairs custom(std::move(gapped), true);
  Eigen::Matrix4f actual;
  custom.invoke(pairing, actual);
  expect_same_result(actual, lls_test::expected_matrix(), lls_test::matrix_tolerance);
#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
  Eigen::Matrix4f trial;
  ASSERT_TRUE(try_indexed(custom, pairing, trial));
  EXPECT_EQ(actual, trial);
#endif
  auto logical = lls_test::make_pairs<>(129);
  for (std::size_t i = 0; i < logical.source.size(); ++i)
    logical.target[i].getVector3fMap() =
        logical.source[i].getVector3fMap() + lls_test::translation;
  IndexedPairs translation(std::move(logical), true);
  translation.invoke(pairing, actual);
  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected.topRightCorner<3, 1>() = lls_test::translation;
  expect_same_result(actual, expected, 1e-5);
  double max_plane_error = 0;
  for (std::size_t i = 0; i < translation.logical.source.size(); ++i) {
    const Eigen::Vector3d p =
        translation.logical.source[i].getVector3fMap().cast<double>();
    const Eigen::Vector3d q =
        translation.logical.target[i].getVector3fMap().cast<double>();
    const Eigen::Vector3d n =
        translation.logical.target[i].getNormalVector3fMap().cast<double>();
    const Eigen::Vector3d moved = actual.topLeftCorner<3, 3>().cast<double>() * p +
                                  actual.topRightCorner<3, 1>().cast<double>();
    max_plane_error = std::max(max_plane_error, std::abs(n.dot(moved - q)));
  }
  std::cout << "pairing=" << pairing_name(pairing)
            << " max_plane_error=" << max_plane_error << '\n';
  EXPECT_LE(max_plane_error, 2e-5);
}
} // namespace

TEST(PointToPlaneLLSIndexed, Correspondences)
{
  check_pairing(Pairing::Correspondences);
  check_layout_and_geometry(Pairing::Correspondences);
  check_projection(Pairing::Correspondences);
  check_fallback(Pairing::Correspondences);
}
TEST(PointToPlaneLLSIndexed, SourceIndices)
{
  check_pairing(Pairing::SourceIndices);
  check_layout_and_geometry(Pairing::SourceIndices);
  check_projection(Pairing::SourceIndices);
  check_fallback(Pairing::SourceIndices);
}
TEST(PointToPlaneLLSIndexed, BothIndices)
{
  check_pairing(Pairing::BothIndices);
  check_layout_and_geometry(Pairing::BothIndices);
  check_projection(Pairing::BothIndices);
  check_fallback(Pairing::BothIndices);
}

#if !defined(LLS_NATIVE_INDEXED_TESTS)
TEST(PointToPlaneLLSIndexed, SizeMismatch)
{
  IndexedPairs input(lls_test::make_pairs(65), false);
  input.src_indices.pop_back();
  for (auto pairing : {Pairing::SourceIndices, Pairing::BothIndices}) {
    Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
    input.invoke(pairing, matrix);
    EXPECT_EQ(matrix, Eigen::Matrix4f::Constant(-7));
  }
}
#endif

#if defined(__RVV10__) && defined(LLS_INDEXED_CANDIDATE)
TEST(PointToPlaneLLSIndexed, OffsetLimitsUseBothOriginalCloudSizes)
{
  using Source = pcl::PointXYZ;
  using Target = pcl::PointNormal;
  constexpr auto src_limit = std::numeric_limits<std::uint32_t>::max() / sizeof(Source);
  constexpr auto tgt_limit = std::numeric_limits<std::uint32_t>::max() / sizeof(Target);
  const auto supported = detail::pointToPlaneLLSIndexedRangeSupported<Source, Target, true>;
  const auto source_only = detail::pointToPlaneLLSIndexedRangeSupported<Source, Target, false>;
  EXPECT_TRUE(source_only(64, tgt_limit + 1, tgt_limit + 1, 8));
  EXPECT_FALSE(source_only(src_limit + 1, 64, 64, 8));
  EXPECT_TRUE(supported(src_limit, tgt_limit, 64, 8));
  EXPECT_FALSE(supported(src_limit + 1, 64, 64, 8));
  EXPECT_FALSE(supported(64, tgt_limit + 1, 64, 8));
  EXPECT_FALSE(supported(64, 64, 63, 8));
  EXPECT_FALSE(supported(64, 64, 64, 65));
}
#endif

#if defined(LLS_DIRECT_RETRY)
TEST(PointToPlaneLLSIndexed, RetriesObliqueNormalsInPairOrder)
{
  // 两个相近的 y 坐标使绕 x 的转动和 z 平移几乎相关。
  // 交替斜法线使单精度投影舍入可见，放宽求解门槛会丢失已知平移。
  using V = Eigen::Vector3f;
  auto pairs = lls_test::make_pairs<pcl::PointXYZI, pcl::PointXYZRGBNormal>(131);
  pcl::Indices order(131);
  std::iota(order.begin(), order.end(), 0);
  std::mt19937 random(142);
  std::shuffle(order.begin(), order.end(), random);
  for (std::size_t i = 0; i < order.size(); ++i) {
    const int j = order[i];
    const float sign = j % 2 == 0 ? 1.f : -1.f;
    const int group = (j % 6) / 2;
    const std::array<V, 3> positions{
        V(0, 64.f + sign / 32.f, 0), sign * V::UnitZ(), sign * V::UnitX()};
    const std::array<V, 3> normals{
        (j / 6) % 2 ? V(0, -0.8f, 0.6f) : V(0, 0.6f, 0.8f), V::UnitX(), V::UnitY()};
    pairs.source[i].getVector3fMap() = positions[group];
    pairs.target[i].getVector3fMap() = positions[group];
    if (group == 0)
      pairs.target[i].z += 1.f / 16;
    pairs.target[i].getNormalVector3fMap() = normals[group];
  }

  const IndexedPairs input(std::move(pairs), false);
  const auto ordinary = input.ordinary<float>();
  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected(2, 3) = 1.f / 16;
  for (auto pairing : {Pairing::Correspondences, Pairing::SourceIndices,
                       Pairing::BothIndices}) {
    SCOPED_TRACE(pairing_name(pairing));
    detail::PointToPlaneLLSNormalEquation eq;
    ASSERT_TRUE(build_equation(input, pairing, eq));
    ASSERT_EQ(eq.accepted_points, 131u);
    ASSERT_TRUE(eq.ata.allFinite() && eq.atb.allFinite());
    Eigen::Matrix4f result = Eigen::Matrix4f::Constant(-7);
    ASSERT_FALSE(detail::trySolvePointToPlaneLLSNormalEquation(eq, result));
    EXPECT_EQ(result, Eigen::Matrix4f::Constant(-7));
    ASSERT_TRUE(try_indexed(input, pairing, result));
    EXPECT_EQ(result, ordinary);
    result.setConstant(-7);
    input.invoke(pairing, result);
    EXPECT_EQ(result, ordinary);
    EXPECT_LE((result - expected).cwiseAbs().maxCoeff(), 1e-4f);
  }
}
#endif
