// make verify-gaussian TEST_DETAIL=1 对照 PCL 公开入口、寄存器候选和饱和诊断。
// 打印各位置的实参、权重与归一化结果。此处不计时，也不替换 PCL 调用方。
// 文件说明见 doc/mirror/topic/common/rvv-math/exp/test/src/test_gaussian.cpp.md。
#include <exp.hpp>
#include <gtest/gtest.h>
#include <pcl/2d/kernel.h>
#include <pcl/common/impl/rvv_math.hpp>

#include <cmath>
#include <cstdio>
#include <vector>

namespace {
using namespace exponential;

// 保持 PCL 的浮点分母、双精度除法、单精度输入及按行累加顺序。
void compareKernel(int side, float sigma) {
  pcl::kernel<pcl::PointXYZI> generator;
  generator.setKernelSize(side);
  generator.setKernelSigma(sigma);
  generator.setKernelType(pcl::kernel<pcl::PointXYZI>::GAUSSIAN);
  pcl::PointCloud<pcl::PointXYZI> cloud;
  generator.fetchKernel(cloud);
  ASSERT_EQ(cloud.width, static_cast<unsigned>(side));
  ASSERT_EQ(cloud.height, static_cast<unsigned>(side));

  const double denominator = 2 * sigma * sigma;
  std::vector<float> input;
  for (int row = 0; row < side; ++row) {
    for (int col = 0; col < side; ++col) {
      const int dy = row - side / 2;
      const int dx = col - side / 2;
      const int d2 = dy * dy + dx * dx;
      input.push_back(static_cast<float>(-static_cast<double>(d2) / denominator));
    }
  }

  const auto count = input.size();
  std::vector<float> ordinary(count), candidate(count), clipped(count);
  operation(Method::clamp)(input.data(), clipped.data(), count);
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto x = __riscv_vle32_v_f32m2(input.data() + i, vl);
    const auto y = pcl::exp_RVV_f32m2(x, vl);
    __riscv_vse32_v_f32m2(candidate.data() + i, y, vl);
    i += vl;
  }

  float sum = 0.f, candidate_sum = 0.f;
  int changed_raw = 0, changed_normalized = 0, lost_zeros = 0;
  for (std::size_t i = 0; i < count; ++i) {
    ordinary[i] = std::exp(input[i]);
    ASSERT_EQ(bits(candidate[i]), bits(scalar(Method::tail, input[i])));
    ASSERT_EQ(candidate[i] == 0.f, ordinary[i] == 0.f);
    changed_raw += candidate[i] != ordinary[i];
    lost_zeros += ordinary[i] == 0.f && clipped[i] != 0.f;
    sum += ordinary[i];
    candidate_sum += candidate[i];
  }
  std::printf("side=%d sigma=%.6g sum=%.10g candidate_sum=%.10g\n",
              side, sigma, sum, candidate_sum);
  std::puts("index x std_exp candidate_exp PCL_weight candidate_weight");
  for (std::size_t i = 0; i < count; ++i) {
    const float weight = candidate[i] / candidate_sum;
    ASSERT_EQ(bits(ordinary[i] / sum), bits(cloud[i].intensity));
    changed_normalized += weight != cloud[i].intensity;
    std::printf("%zu %.10g %.10g %.10g %.10g %.10g\n", i, input[i],
                ordinary[i], candidate[i], cloud[i].intensity, weight);
  }
  std::printf("changed_raw=%d changed_normalized=%d zeros_lost_by_clamp=%d\n",
              changed_raw, changed_normalized, lost_zeros);
  // 分母、舍入和库版本可能影响差异计数。固定断言只约束诊断反例。
  if (sigma == 0.065f) {
    EXPECT_EQ(lost_zeros, 8);
    EXPECT_EQ(changed_normalized, 0);
  }
}
TEST(ExpGaussian, Normalization) {
  compareKernel(3, 1.f);
  compareKernel(3, 0.065f);
  compareKernel(5, 1.3f);
}
} // namespace
