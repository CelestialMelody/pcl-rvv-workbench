# DOTMOD 直接窗口评分的版本补丁

普通评分（`TOPIC_VERSION=v0`）已复用响应缓冲。直接窗口评分补丁（`TOPIC_VERSION=v1`）保存相对普通评分的差异，显式模式编译生成的 `dotmod.cpp`。[版本命令](../doc/run-command.md#选择构建版本)

- `dotmod.h` 声明显式与普通的检测分支。[声明补丁](v1/dotmod.h.patch)
- `dotmod.cpp` 接入直接窗口评分，沿行读取模态与模板字节。[实现补丁](v1/dotmod.cpp.patch)

## 从官方上游恢复普通评分

固定起点为 [PointCloudLibrary/pcl 的 c4cd7d4b8223559a8a33199184ed091ff8d4e3ed](https://github.com/PointCloudLibrary/pcl/commit/c4cd7d4b8223559a8a33199184ed091ff8d4e3ed)。在空目录导出后，先用[前置增量](../baseline/upstream.patch)恢复四项检测用例及构建登记，并将响应数组移出窗口循环，在每个窗口开始时清零。这样普通和显式评分共用同一项缓冲区改进。上游原件缺少这些用例，不直接作为本文的计时对照。

- 从这个起点执行 `TOPIC_VERSION=v0`，使用刚准备的普通源码。`TOPIC_VERSION=v1` 由构建工具在独立副本中应用上述声明与实现补丁。
- 在已经接入直接评分的匹配源码上，`TOPIC_VERSION=pcl` 直接验证当前代码。`v1` 可以先在副本中撤下已接入的直接评分补丁，再按选定分组恢复。不要在该源码上再次应用前置增量。
- 其他版本若补丁上下文或用例不符，用[固定起点重放步骤](../doc/run-command.md#从同一基线复验)取得独立源码，保留原工作树。

## 同一算法的分组参数

v1 的两个补丁先恢复直接评分。m8 保持原样。选择 [m1](lmul/m1.patch)、[m2](lmul/m2.patch) 或 [m4](lmul/m4.patch) 时再应用对应的一个 cpp 补丁。只改评分向量、掩码和取得 vl 的内建函数。不要叠加多个分组。
