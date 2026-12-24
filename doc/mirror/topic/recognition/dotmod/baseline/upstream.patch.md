# 普通计分与原生测试起点

从固定上游导出后只应用一次。先在 test/recognition 登记四项公开入口用例，再用窗口外分配、窗口内清零的响应数组准备普通基线。此文件不加入向量评分代码。准备完毕后由 Make 在构建副本中应用直接评分补丁。

[原文件](../../../../../../topic/recognition/dotmod/baseline/upstream.patch) · [运行说明](../../../../../../topic/recognition/dotmod/doc/run-command.md)
