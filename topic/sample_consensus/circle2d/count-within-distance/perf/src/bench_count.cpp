// make perf-check 验算公开调用。见 doc/mirror/topic/sample_consensus/circle2d/count-within-distance/perf/src/bench_count.cpp.md
#include "input.hpp"

struct Operation {
  static constexpr auto name = "count";
  static constexpr bool full = false;
  std::size_t count = 0;

  void call(circle::Model& model, const Eigen::VectorXf& c)
  {
    count = model.countWithinDistance(c,.25);
  }

  bool valid(const circle::Model& , const circle::Input& input) const
  {
    return count==input.expected.size();
  }
};

int main(int argc, char** argv)
{
  return circle::execute<Operation>(argc,argv);
}
