# atan2的上游重放输入

[补丁原件](../../../../../../../topic/common/rvv-math/atan2/baseline/upstream.patch) · [固定版本与命令](../../../../../../../topic/common/rvv-math/atan2/patch/README.md#重放起点)

上游没有共享数学文件。当前置补丁应用到临时副本时，`common/CMakeLists.txt` 增加 `rvv_math.hpp` 安装项，`test/common/CMakeLists.txt` 把 `test_rvv_math.cpp` 加入 `test_common`。数学头和用例中的反余弦、锐角、exp 和 log 来自已验证的共存版本，去掉了本题的函数与测试。V1 在此基础上添加atan2。

```makefile
PCL_PATCHES := $(PCL_BASE_PATCHES) $(PCL_PATCHES)
```

只有重放 V1 且两个文件均不存在时才使用此前置补丁。已有文件时仍检查函数级增量。更新前置内容时，应在同一个上游提交上分别从两主题重放，比较生成文件并运行全部十二项数学用例。
