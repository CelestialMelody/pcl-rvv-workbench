// 用公开整云矩阵入口核对旋转抵消后的平移与有限性。
// 从 make verify 用 TEST_FILTER=TransformNumericOrder.* 运行。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/case/test_numeric_order.cpp.md。
#include "transform_cloud.hpp"

#include <cmath>

namespace {

void
expect_canceling_rotation(float position, float translation)
{
  using Cloud = pcl::PointCloud<pcl::PointXYZ>;
  const float coefficient = std::sqrt(0.5f);
  const auto sum = static_cast<float>(2.0 * coefficient * position);

  for (Eigen::Index canceling_axis = 0; canceling_axis < 3; ++canceling_axis) {
    SCOPED_TRACE(canceling_axis);
    const Eigen::Index sum_axis = (canceling_axis + 1) % 3;
    const Eigen::Index unchanged_axis = (canceling_axis + 2) % 3;
    // 绕 z 轴旋转 45°，循环移动矩阵的三行以检查每个输出分量。
    Eigen::Matrix4f transform = Eigen::Matrix4f::Zero();
    transform(canceling_axis, 0) = coefficient;
    transform(canceling_axis, 1) = -coefficient;
    transform(canceling_axis, 3) = translation;
    transform(sum_axis, 0) = coefficient;
    transform(sum_axis, 1) = coefficient;
    transform(unchanged_axis, 2) = 1.0f;
    transform(3, 3) = 1.0f;

    for (const auto size : {15u, 16u, 17u}) {
      SCOPED_TRACE(size);
      Cloud input(size, 1);
      for (std::size_t i = 0; i < input.size(); ++i)
        input[i] = pcl::PointXYZ(position, position, static_cast<float>(i));

      const auto expect_cloud = [&](const Cloud& result, const char* operation) {
        SCOPED_TRACE(operation);
        transform_test::expect_metadata(input, result);
        ASSERT_EQ(result.size(), input.size());
        for (std::size_t i = 0; i < result.size(); ++i) {
          SCOPED_TRACE(i);
          EXPECT_EQ(result[i].data[canceling_axis], translation);
          EXPECT_EQ(result[i].data[sum_axis], sum);
          EXPECT_EQ(result[i].data[unchanged_axis], input[i].z);
        }
      };

      for (const bool copy_all_fields : {false, true}) {
        SCOPED_TRACE(copy_all_fields);
        Cloud output;
        pcl::transformPointCloud(input, output, transform, copy_all_fields);
        expect_cloud(output, "out of place");

        auto in_place = input;
        pcl::transformPointCloud(in_place, in_place, transform, copy_all_fields);
        expect_cloud(in_place, "in place");
      }
    }
  }
}

} // namespace

TEST(TransformNumericOrder, PreservesTranslationAfterCancellation)
{
  // 旋转乘积的量级超过单精度保留 1 所需的间距，抵消后应得到平移 1。
  expect_canceling_rotation(0x1p26f, 1.0f);
}

TEST(TransformNumericOrder, AvoidsOverflowBeforeCancellation)
{
  // 提前相加的同号旋转项和平移会超出 float 上限，抵消后平移仍可表示。
  expect_canceling_rotation(0x1p127f, 0x1.8p127f);
}
