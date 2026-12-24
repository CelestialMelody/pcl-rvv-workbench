// make perf-check 验算公开调用。见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/src/bench_distance.cpp.md
#include "input.hpp"

struct Operation {
  static constexpr auto name = "distance";
  static constexpr bool full = true;
  std::vector<double> distances;

  void call(circle::Model& model, const Eigen::VectorXf& c)
  {
    model.getDistancesToModel(c,distances);
  }

  bool valid(const circle::Model& , const circle::Input& input) const
  {
    return distances==input.distances;
  }
};

int main(int argc, char** argv)
{
  return circle::execute<Operation>(argc,argv);
}
