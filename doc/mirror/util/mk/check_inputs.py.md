# 主题输入检查

## 读取检查项

- `mk/topic.mk` 的 `check-config` 和 `check-qemu` 把字段名和值成对传给检查程序。`--directory` 和 `--file` 分别要求现有目录和文件，`--tool` 用 `shutil.which()` 检查可执行程序。`--make-path` 校验供 Make 使用的路径字符，`--name` 校验运行编号等短标识[^check-tool]<sup>,</sup>[^shared-build]。
- 路径为空、包含空白或 Make 特殊字符、输入不存在或工具不可执行时，程序显示首个失败字段以及 `config/local.mk` 提示，返回 2。全部通过时打印 `[OK]`，返回 0[^check-tool]<sup>,</sup>[^build-config]。

## 保持输入与输出分离

- `main()` 解析输出路径和每个输入目录的真实位置，拒绝同一路径以及任一方向的包含关系。以下是检查输出目录的分支[^check-tool]。

```python
        for output_label, output in args.output:
            destination = Path(output).resolve()
            for _, source in args.directory:
                origin = Path(source).resolve()
                if destination == origin or destination in origin.parents or origin in destination.parents:
                    raise ValueError(f'{output_label}: output overlaps input directory: {source}')
```

- 在已[安装终端库](../../../topic/console/tutorial.md#工作台安装)的工作台根运行下例，`util/build` 属于输入目录 `util`，即使输出目录尚未创建，结果也会指出 `BUILD_ROOT` 与输入目录重叠。检查仅查询文件系统和终端配置[^check-tool]。

```bash
.venv/bin/python util/mk/check_inputs.py --label path-demo \
  --directory INPUT util --output BUILD_ROOT util/build
```

- 项目的输入和工具以所选主题配置为准，按[配置与预览](../../../../README.md#配置与预览)运行日常检查。

## 参考资料

[^check-tool]: [检查输入目录、工具、名称和路径重叠的实现](../../../../util/mk/check_inputs.py)
[^shared-build]: [共享构建规则提供的检查项](../../mk/topic.mk.md#检查与增量构建)
[^build-config]: [主题构建的路径字段与限制](../../../config/topic-build.md)
