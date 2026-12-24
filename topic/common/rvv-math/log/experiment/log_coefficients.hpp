/*
 * Software License Agreement (BSD License)
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *
 *  Copyright (c) 2026
 *
 *  All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *   * Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *   * Redistributions in binary form must reproduce the above
 *     copyright notice, this list of conditions and the following
 *     disclaimer in the documentation and/or other materials provided
 *     with the distribution.
 *   * Neither the name of the copyright holder(s) nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *  FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *  COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *  INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 *  LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 *  CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *  LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *  ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *  POSSIBILITY OF SUCH DAMAGE.
 */

#pragma once
namespace logarithm {
// 历史七次常量，按降幂排列。来源及可重建范围见教程。
inline constexpr float legacy[] = {
    1.0452683404e-02f,  -5.4002504554e-02f, 1.3301016232e-01f,
    -2.2467442806e-01f, 3.2776673211e-01f,  -4.9937887289e-01f,
    9.9997340558e-01f,  1.8556080581e-07f,
};
// (log1p(u)-u)/u² 的八次插值，降幂。
inline constexpr float center[] = {
    -0x1.fcd036p-4f, 0x1.1990bcp-3f,  -0x1.f75896p-4f,
    0x1.1fdcf0p-3f,  -0x1.557832p-3f, 0x1.99bf86p-3f,
    -0x1.ffffb6p-3f, 0x1.55552cp-2f,  -0x1.000000p-1f};
inline constexpr float hi = 0.6931471824645996f, lo = -1.904654290582768e-09f;
} // namespace logarithm
// 文件说明见 doc/mirror/topic/common/rvv-math/log/experiment/log_coefficients.hpp.md。
