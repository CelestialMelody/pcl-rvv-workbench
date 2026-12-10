// 用实际 PCL 点型核对乱序、跳号、重复索引和不足一段的尾部。
// 从主题 Make 入口筛选 NormalPlaneCount.IndexedXYZTail 或 IndexedXYZITail。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_indexed_tail.cpp.md。
#include "normal_plane_model.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <iostream>

#if defined(__riscv_vector)
#include <riscv_vector.h>
#endif

namespace {

template <typename PointT, typename NormalT>
void
checkIndexedTail()
{
  // e32m2 的一段可用通道数。两种构建模式使用相同的测试规模。
#if defined(__riscv_vector)
  const std::size_t lanes = __riscv_vsetvlmax_e32m2();
#else
  const std::size_t lanes = 16;
#endif
  const Eigen::Vector4f plane(2.0f / 7, -3.0f / 7, 6.0f / 7, -1.0f);
  for (const std::size_t length : {std::size_t{0}, std::size_t{1}, lanes - 1, lanes,
                                    lanes + 1, 2 * lanes + 1, 8 * lanes - 1, 8 * lanes, 8 * lanes + 1}) {
    SCOPED_TRACE(length);
    auto points = pcl::make_shared<pcl::PointCloud<PointT>>();
    auto normals = pcl::make_shared<pcl::PointCloud<NormalT>>();
    points->resize(2 * length + 3);
    normals->resize(points->size());
    for (std::size_t j = 0; j < points->size(); ++j) {
      auto& point = (*points)[j];
      point.x = 0.0f;
      point.y = -1.0f;
      point.z = 2.0f / 3;
      auto& normal = (*normals)[j];
      normal.normal_x = -plane[0];
      normal.normal_y = -plane[1];
      normal.normal_z = -plane[2];
      normal.curvature = 0.0f;
    }

    // 点距约为零的坐标在未选位置是内点。对选中的位置加 7 到 x，
    // 几何距离增加 2。把末个索引的坐标恢复到平面，末段漏计就会少一个。
    pcl::Indices indices;
    for (std::size_t lane = 0; lane < length; ++lane) {
      const auto index = static_cast<pcl::index_t>(2 * (length - lane) + 1);
      indices.push_back(index);
      (*points)[index].x = 7.0f;
    }
    if (!indices.empty())
      (*points)[indices.back()].x = 0.0f;
    if (indices.size() >= 5) {
      (*points)[indices[1]].x = 0.0f;
      (*points)[indices[2]].x = 0.0f;
      // (3, 2, 0) 单位化后与平面正交。权重 0.5 时排除，曲率 1 时只看几何距离。
      const float orthogonal_length = std::sqrt(13.0f);
      for (const auto index : {indices[2], indices.back()}) {
        auto& normal = (*normals)[index];
        normal.normal_x = 3.0f / orthogonal_length;
        normal.normal_y = 2.0f / orthogonal_length;
        normal.normal_z = 0.0f;
      }
      (*normals)[indices.back()].curvature = 1.0f;
      indices[indices.size() - 2] = indices[1];
    }

    normal_plane_test::NormalPlaneModel<PointT, NormalT> model(points);
    model.setInputNormals(normals);
    model.setIndices(indices);
    model.setNormalDistanceWeight(0.5);
    const std::size_t expected = length == 0 ? 0 : (length >= 5 ? 3 : 1);
    const auto standard = model.countWithinDistanceStandard(plane, 0.2);
    const auto dispatched = model.countWithinDistance(plane, 0.2);
    EXPECT_EQ(expected, standard);
    EXPECT_EQ(expected, dispatched);
    std::cout << "point_bytes=" << sizeof(PointT) << " normal_bytes=" << sizeof(NormalT)
              << " vlmax=" << lanes << " indices=" << length << " counts=" << standard
              << '/' << dispatched << '\n';
  }
}

} // namespace

TEST(NormalPlaneCount, IndexedXYZTail)
{
  checkIndexedTail<pcl::PointXYZ, pcl::Normal>();
}

TEST(NormalPlaneCount, IndexedXYZITail)
{
  checkIndexedTail<pcl::PointXYZI, pcl::PointXYZINormal>();
}
