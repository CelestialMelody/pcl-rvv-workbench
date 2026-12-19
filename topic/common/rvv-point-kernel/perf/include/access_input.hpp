// 点字段补充实验共用的输入约定、实际点号和近邻回放文件。
// 说明见 doc/mirror/topic/common/rvv-point-kernel/perf/include/access_input.hpp.md。
#pragma once

#include "xyz_index_input.hpp"

#include <array>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace point_access {
enum class Access { direct, identity, shuffled, stride16, odd, repeated, neighbors };

inline Access parse_access(std::string_view name)
{
  if (name == "direct") return Access::direct;
  if (name == "identity") return Access::identity;
  if (name == "shuffled") return Access::shuffled;
  if (name == "stride16") return Access::stride16;
  if (name == "odd") return Access::odd;
  if (name == "repeated") return Access::repeated;
  if (name == "neighbors") return Access::neighbors;
  throw std::invalid_argument("unknown access order");
}

inline std::string_view access_name(Access access)
{
  switch (access) {
    case Access::direct: return "direct";
    case Access::identity: return "identity";
    case Access::shuffled: return "shuffled";
    case Access::stride16: return "stride16";
    case Access::odd: return "odd";
    case Access::repeated: return "repeated";
    case Access::neighbors: return "neighbors";
  }
  throw std::invalid_argument("unknown access order");
}

inline std::size_t parse_size(std::string_view text)
{
  std::size_t value{};
  const auto result = std::from_chars(text.data(), text.data()+text.size(), value);
  if (text.empty() || result.ec != std::errc{} || result.ptr != text.data()+text.size())
    throw std::invalid_argument("expected an unsigned integer");
  return value;
}

// The controller transports one non-whitespace request using the shared board protocol.
struct Request {
  std::string_view group, workload, method;
  Access access;
  std::size_t cloud_size, count;
};

inline Request parse_request(std::string_view token, std::size_t count)
{
  std::array<std::string_view,5> fields;
  for (std::size_t i=0; i<fields.size()-1; ++i) {
    const auto sep=token.find('/');
    if (sep==token.npos || sep==0)
      throw std::invalid_argument("expected group/workload/access/cloud_size/method");
    fields[i]=token.substr(0,sep);
    token.remove_prefix(sep+1);
  }
  if (token.empty() || token.find('/')!=token.npos)
    throw std::invalid_argument("invalid method token");
  fields.back()=token;
  return {fields[0],fields[1],fields[4],parse_access(fields[2]),parse_size(fields[3]),count};
}

constexpr std::size_t max_points=1u<<22;

inline void check_sizes(std::size_t cloud, std::size_t count, Access access)
{
  if (cloud>max_points || count>max_points || (count && !cloud))
    throw std::invalid_argument("invalid cloud or access count");
  if ((access==Access::identity || access==Access::shuffled || access==Access::direct) && count>cloud)
    throw std::invalid_argument("access count exceeds cloud size");
  if (access==Access::direct && count!=cloud)
    throw std::invalid_argument("direct traversal requires the whole cloud");
  if (count && access==Access::stride16 && (count-1)>(cloud-1)/16)
    throw std::invalid_argument("stride16 outside cloud");
  if (count && access==Access::odd && (cloud<2 || (count-1)>(cloud-2)/2))
    throw std::invalid_argument("odd subset outside cloud");
}

// On disk: magic, N/M/query count/K (little endian uint32), packed XYZ,
// neighbor IDs in returned order and query IDs. The trace generator calls PCL.
struct NeighborTrace {
  std::vector<std::array<float,3>> xyz;
  std::vector<std::uint32_t> indices, queries;
  std::uint32_t k{};
};

inline NeighborTrace read_trace()
{
  static_assert(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__ && sizeof(float)==4);
  const char* file=std::getenv("PCL_POINT_ACCESS_TRACE");
  if (!file) throw std::invalid_argument("set PCL_POINT_ACCESS_TRACE to a captured trace");
  std::ifstream input(file,std::ios::binary);
  std::array<char,8> magic{};
  std::array<std::uint32_t,4> sizes{};
  if (!input.read(magic.data(),magic.size()) || magic!=std::array<char,8>{'X','Y','Z','K','N','N','1','\0'} ||
      !input.read(reinterpret_cast<char*>(sizes.data()),sizeof(sizes)))
    throw std::runtime_error("invalid neighbor trace header");
  const auto [cloud,count,queries,k]=sizes;
  if (!cloud || !count || !queries || !k || cloud>max_points || count>max_points ||
      std::uint64_t(queries)*k!=count)
    throw std::runtime_error("invalid neighbor trace dimensions");
  NeighborTrace trace;
  trace.xyz.resize(cloud);
  trace.indices.resize(count);
  trace.queries.resize(queries);
  trace.k=k;
  if (!input.read(reinterpret_cast<char*>(trace.xyz.data()),cloud*3*sizeof(float)) ||
      !input.read(reinterpret_cast<char*>(trace.indices.data()),count*sizeof(std::uint32_t)) ||
      !input.read(reinterpret_cast<char*>(trace.queries.data()),queries*sizeof(std::uint32_t)) ||
      input.peek()!=std::char_traits<char>::eof())
    throw std::runtime_error("truncated or oversized neighbor trace");
  for (auto id : trace.indices)
    if (id>=cloud) throw std::runtime_error("neighbor ID outside cloud");
  for (auto id : trace.queries)
    if (id>=cloud) throw std::runtime_error("query ID outside cloud");
  return trace;
}

inline std::vector<std::uint32_t> make_ids(Access access,std::size_t cloud,std::size_t count)
{
  check_sizes(cloud,count,access);
  if (access==Access::neighbors) {
    auto trace=read_trace();
    if (trace.xyz.size()!=cloud || trace.indices.size()!=count)
      throw std::invalid_argument("neighbor trace dimensions differ from requested input");
    return trace.indices;
  }
  if (access==Access::shuffled) {
    auto ids=xyz_bench::make_point_indices(cloud,xyz_bench::IndexOrder::shuffled);
    ids.resize(count);
    return ids;
  }
  if (access==Access::identity || access==Access::direct)
    return xyz_bench::make_point_indices(count,xyz_bench::IndexOrder::ascending);
  std::vector<std::uint32_t> ids(count);
  for (std::size_t i=0;i<count;++i) {
    if (access==Access::stride16) ids[i]=16*i;
    else if (access==Access::odd) ids[i]=2*i+1;
    else if (access==Access::repeated) ids[i]=i%5==2 ? cloud-1 : cloud-1-i%cloud;
    else throw std::invalid_argument("unsupported index generation");
  }
  return ids;
}

inline int write_ids(const std::vector<std::uint32_t>& ids)
{
  static_assert(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__);
  if (!ids.empty())
    std::cout.write(reinterpret_cast<const char*>(ids.data()),ids.size()*sizeof(std::uint32_t));
  return std::cout.good()?0:1;
}
} // namespace point_access
