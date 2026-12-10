// 测试和测量共用的生产模板实例。输入为 PCL 头，公开入口接收三段 SPFH 矩阵。
// 通过根目录的 make verify 或 make perf-check TOPIC=features/fpfh 使用。
#pragma once

#include <pcl/features/fpfh.h>
#include <pcl/point_types.h>

namespace fpfh {
using Estimator =
    pcl::FPFHEstimation<pcl::PointNormal, pcl::PointNormal, pcl::FPFHSignature33>;
} // namespace fpfh
