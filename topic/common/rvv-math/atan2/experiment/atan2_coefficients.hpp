// make fit 核对下表，测试与测量直接编译常量。
// 文件说明见
// doc/mirror/topic/common/rvv-math/atan2/experiment/atan2_coefficients.hpp.md。
#pragma once
namespace direction {
// Hastings 六项，来源 https://mazzo.li/posts/vectorized-atan2.html
inline constexpr float hastings[] = {0.99997726f,  -0.33262347f, 0.19354346f,
                                     -0.11643287f, 0.05265332f,  -0.01172120f};
inline constexpr float interpolated[] = {
    1.0000000000000000e+00f, -3.3333323100516077e-01f,
    1.9998681172244759e-01f, -1.4257044925878060e-01f,
    1.0865759084376636e-01f, -8.0096817169607606e-02f,
    4.8914321537624893e-02f, -2.0026747641797547e-02f,
    3.8667389139167732e-03f};
} // namespace direction
