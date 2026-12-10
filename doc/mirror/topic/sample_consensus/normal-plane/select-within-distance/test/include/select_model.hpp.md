# 测试读取选点残差

用例创建派生的 `Model` 并调用 PCL 公开选点。`using Base::error_sqr_dists_` 只让用例检查基类保存的残差。`Point` 和 `Normal` 参数支持检查不同布局。

`direct_threshold` 由构建选择，用于区分普通判据和直接向量判据的用例预期。`residual_tolerance` 规定被写回残差的测试误差。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/include/select_model.hpp) · [单项测试](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md)
