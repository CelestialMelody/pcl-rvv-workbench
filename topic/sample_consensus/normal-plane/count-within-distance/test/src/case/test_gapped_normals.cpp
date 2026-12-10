// 按注册偏移读取有间隔的法线，运行 NormalPlaneCount.IndexedGappedNormals。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_gapped_normals.cpp.md。
#include "normal_plane_model.hpp"

#include <gtest/gtest.h>

#if defined(__riscv_vector)
#include <riscv_vector.h>
#endif

struct CountNormalWithGap {
  float normal_x, gap, normal_y, normal_z, curvature;
};

POINT_CLOUD_REGISTER_POINT_STRUCT(CountNormalWithGap,
                                  (float, normal_x, normal_x)
                                  (float, normal_y, normal_y)
                                  (float, normal_z, normal_z)
                                  (float, curvature, curvature))

TEST(NormalPlaneCount, IndexedGappedNormals)
{
#if defined(__riscv_vector)
  const std::size_t lanes = __riscv_vsetvlmax_e32m2();
#else
  const std::size_t lanes = 16;
#endif
  // 跨多个向量段，并用最后不足一段的索引检查同一字段布局。
  const std::size_t size = 8 * lanes + 1;
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<CountNormalWithGap>>();
  points->resize(size);
  normals->resize(size);
  pcl::Indices indices;
  for (std::size_t i = 0; i < size; ++i) {
    const auto index = size - 1 - i;
    (*points)[index] = pcl::PointXYZ(0, 0, 0);
    // 把三字段误当连续会得到 (0, 1, 0)，令真正的内点落选。
    (*normals)[index] = CountNormalWithGap{0.0f, 1.0f, 0.0f, 1.0f, 0.0f};
    indices.push_back(static_cast<pcl::index_t>(index));
  }
  normal_plane_test::NormalPlaneModel<pcl::PointXYZ, CountNormalWithGap> model(points);
  model.setIndices(indices);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  EXPECT_EQ(size, model.countWithinDistanceStandard(plane, 0.125));
  EXPECT_EQ(size, model.countWithinDistance(plane, 0.125));
}
