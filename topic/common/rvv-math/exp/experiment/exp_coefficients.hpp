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
// 旧 PCL RVV expf_RVV_f32m2 的常量以十六进制冻结。六次由 make fit 重建。
// 文件说明见 doc/mirror/topic/common/rvv-math/exp/experiment/exp_coefficients.hpp.md。
#pragma once
namespace exponential {
inline constexpr float inverse = 0x1.715476p+0f;
inline constexpr float high = 0x1.62e430p-1f;
inline constexpr float low = -0x1.05c610p-29f;
inline constexpr float seven[] = {
    0x1p+0f, 0x1p+0f, 0x1p-1f, 0x1.555556p-3f, 0x1.5554aep-5f,
    0x1.11114ap-7f, 0x1.6d74e0p-10f, 0x1.a09f62p-13f};
inline constexpr float six[] = {
    0x1p+0f, 0x1p+0f, 0x1p-1f, 0x1.5554a4p-3f, 0x1.555688p-5f,
    0x1.122f80p-7f, 0x1.6b6e46p-10f};
} // namespace exponential
