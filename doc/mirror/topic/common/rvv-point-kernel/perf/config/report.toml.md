# 板卡报告的主题文案

**修改与生效**

- `presentation.py` 的 `load_report_text()` 读取上下文字段、表名、列标题和说明。下面摘录 `[context]` 的开头三项，键选择已有数据，值作为左列显示名[^source]<sup>,</sup>[^reader]。

```toml
[context]
run = "run"
source = "source"
board = "board"
```

- 若把 `board` 的显示名改为 `"板卡"`，下一次[按编号重印报告](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)时，这行从同一份记录取值并显示新标签。新采集在连接板卡前读取文案，结束时将这一版本的文案写入报告。可用字段、取值和缺省行为见报告文案主文档[^workflow]<sup>,</sup>[^fields]。

## 参考资料

[^source]: [主题报告文案](../../../../../../../topic/common/rvv-point-kernel/perf/config/report.toml)
[^reader]: [读取文案及创建报告数据行](../util/presentation.py.md)
[^workflow]: [采集与离线重印的文案读取时机](../util/workflow.py.md)
[^fields]: [Context 字段及显示顺序](../../../../../../config/benchmark-report.md#context-字段)
