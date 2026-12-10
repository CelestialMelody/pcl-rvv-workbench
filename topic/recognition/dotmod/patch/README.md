# DOTMOD 直接窗口评分的版本补丁

V0 已有响应缓冲复用。V1 保存直接窗口评分从 V0 到现行 RVV 实现的差异，显式模式编译生成的 `dotmod.cpp`。[版本命令](../doc/run-command.md#选择构建版本)

- `dotmod.h` 声明显式与普通的检测分支。[声明补丁](v1/dotmod.h.patch)
- `dotmod.cpp` 接入直接窗口评分，沿行读取模态与模板字节。[实现补丁](v1/dotmod.cpp.patch)
