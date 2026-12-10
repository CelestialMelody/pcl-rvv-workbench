// 测量一次公开的法线平面计数调用。固定种子生成输入，采样输出一行 JSON。
// 从根运行 make perf-check 或 make board-benchmark，BENCH 可选连续、隔项、乱序或末项 NaN。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_normal_plane.cpp.md。
#include "bench_normal_plane.hpp"

using normal_plane_bench::PclModel;

// 保留每次公开调用的边界，阻止编译器把计数提前到计时区间外。
extern "C" __attribute__((noipa)) std::size_t
normal_plane_count_call(const PclModel& model, const Eigen::VectorXf& plane, double threshold)
{
  return model.PclModel::countWithinDistance(plane, threshold);
}

namespace {
struct Input : normal_plane_bench::CountInput {
  using CountInput::CountInput;

  std::size_t invoke() const
  {
    return normal_plane_count_call(model, plane, normal_plane_bench::threshold);
  }
};
} // namespace

int main(int argc, char** argv)
{
  if constexpr (normal_plane_bench::contiguous)
    return normal_plane_bench::run<Input>(argc, argv, "count-contiguous");

  constexpr auto benchmark = normal_plane_bench::ordered ? "count-ordered" :
                             normal_plane_bench::nan_tail ? "nan-tail" : "count";
  return normal_plane_bench::run<Input>(argc, argv, benchmark);
}
