# 板卡采样默认值

`board.mk` 在采样前读取默认值，命令行可按任务覆盖。15、16、17 项围绕 256 位板卡上 32 位元素、LMUL 2 的 16 个通道。默认 8 轮，每次样本预热 16 遍、计时 128 遍。将 `BOARD_ROUNDS` 改为 2 会产出每档两轮的短批。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/config/sampling.mk) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [采样字段](../../../../../../../config/topic-build.md#板卡采样参数)
