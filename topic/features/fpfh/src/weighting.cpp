// 从所选 PCL 实现头实例化加权入口。测试和测量链接各自宏设置生成的对象。
// 通过根目录的 make build 或 make perf-build TOPIC=features/fpfh 使用。
#include "estimator.hpp"

#include <pcl/features/impl/fpfh.hpp>

// 隐藏符号绑定到当前对象，noipa 让计时器每次迭代都经过该公开入口。
template __attribute__((visibility("hidden"), noipa)) void
fpfh::Estimator::weightPointSPFHSignature(
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const pcl::Indices&,
    const std::vector<float>&,
    Eigen::VectorXf&);

#if defined(__RVV10__)
template __attribute__((visibility("hidden"))) void
fpfh::Estimator::weightPointSPFHSignatureStandard(
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const pcl::Indices&,
    const std::vector<float>&,
    Eigen::VectorXf&);
#endif
