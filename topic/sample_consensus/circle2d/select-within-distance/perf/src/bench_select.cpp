// make perf-check 验算公开调用。见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/perf/src/bench_select.cpp.md
#include "input.hpp"

struct Operation {
  static constexpr auto name = "select";
  static constexpr bool full = false;
  pcl::Indices ids;

  void call(circle::Model& model, const Eigen::VectorXf& c)
  {
    model.selectWithinDistance(c,.25,ids);
  }

  bool valid(const circle::Model& model, const circle::Input& input) const
  {
    return ids==input.expected && model.error_sqr_dists_==input.residuals;
  }
};

int main(int argc, char** argv)
{
  return circle::execute<Operation>(argc,argv);
}
