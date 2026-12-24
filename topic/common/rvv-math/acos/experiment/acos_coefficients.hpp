// 工作台拟合结果的 float32 位型，生成方法见主题教程。
#pragma once

#include <array>

namespace workbench::rvv_math::coefficients {

// 本地 Powell 配方，Q 为四次。
inline constexpr std::array powell_5{
    0x1.6a0a7ep+0f, 0x1.e11fa8p-4f, 0x1.e01ef6p-6f,
    0x1.2b59p-10f, 0x1.1bb086p-7f,
};

// 工作台 Powell 配方，Q 为五次。
inline constexpr std::array powell_6{
    0x1.6a09d4p+0f, 0x1.e306ecp-4f, 0x1.a550e2p-6f,
    0x1.66f79cp-7f, -0x1.355f04p-9f, 0x1.1cde24p-8f,
};

// 本地 Powell 配方，Q 为七次。
inline constexpr std::array powell_8{
    0x1.6a09e6p+0f, 0x1.e2bad2p-4f, 0x1.b1505ap-6f,
    0x1.13778cp-7f, 0x1.e1d0f2p-11f, 0x1.103e6ep-8f,
    -0x1.5128bp-9f, 0x1.6831b6p-10f,
};

// 本地完整角度 LP 配方，Q 为五次。
inline constexpr std::array angle_lp_6{
    0x1.6a096p+0f, 0x1.e390ccp-4f, 0x1.999154p-6f,
    0x1.9b85bcp-7f, -0x1.01ef24p-8f, 0x1.41db96p-8f,
};

// 旧 PCL SIMD 中的 a0, a1, a2, b0, b1, c0, c1, c2。
inline constexpr std::array nelder_mead_8{
    0x1.9759e6p+0f, -0x1.3ca67cp-3f, 0x1.b6ac54p-5f,
    0x1.c92636p-1f, -0x1.c92094p-1f, 0x1.11a78ap-4f,
    -0x1.811e6p-4f, 0x1.bbc99p-6f,
};

} // namespace workbench::rvv_math::coefficients
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/experiment/acos_coefficients.hpp.md。
