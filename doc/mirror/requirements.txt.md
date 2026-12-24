# 主机 Python 依赖

## 安装位置

- 在工作台根目录执行安装命令。`pip` 按清单中的 Git 地址和完整提交号安装终端库与绘图库。导入名分别为 `vecorge_console` 和 `vecorge_plot`。Matplotlib 等间接依赖由安装器按包声明解析[^requirements]。

```text
vecorge-console @ git+https://github.com/CelestialMelody/vecorge-console.git@438b31f319a215cf140dffc00986b25abf3cc058
vecorge-plot @ git+https://github.com/CelestialMelody/vecorge-plot.git@3cc43a40efe9b1acb9f57d52c267bf36c35cdabc
```

- 主机需要 Python 3.11 或更新版本和 Git。默认使用工作台的 `.venv`，已有环境时可从根目录直接执行以下命令。用 `PYTHON` 选择其他解释器时，在对应环境安装[^defaults]。

```bash
.venv/bin/python -m pip install -r requirements.txt
```

- 首次使用时按[建环境与验证导入](../topic/console/tutorial.md#工作台安装)操作。再[检查绘图入口](../config/benchmark-plot.md#安装绘图库)。

## 核对安装来源

- 运行下面的检查，比较安装元数据中的 Git 提交号与清单。可编辑安装会显示本机目录，即使版本号相同也可能读取不同代码。

```bash
.venv/bin/python -m pip freeze | grep -Ei 'vecorge[-_](console|plot)'
.venv/bin/python -m pip check
```

- 若从开发副本切回清单后仍为可编辑安装或提交不匹配，重新安装清单中的两个直接依赖。已有环境的间接依赖保持原样。再次核对来源、依赖及绘图导入。

```bash
.venv/bin/python -m pip install --force-reinstall --no-deps -r requirements.txt
```

## 更新绘图库与技能

- 确认新提交已推送，再更新清单及本页的提交引用。工作台随附[绘图技能](../../.agents/skills/vecorge-plot/SKILL.md)及其参考页。安装 Python 包不会更新这些文件。
- 在工作台根把绘图库源码路径填入下列命令。它从清单指定的提交导出完整技能到临时目录，逐文件比较工作台副本。源码仓库须已取得该提交。无差异时 `diff` 不输出内容。

```bash
plot_repo=/path/to/vecorge-plot
revision=$(sed -n 's/^vecorge-plot @ .*@//p' requirements.txt)
stage=$(mktemp -d)
git -C "$plot_repo" archive "$revision" .agents/skills/vecorge-plot | tar -x -C "$stage"
diff -ru .agents/skills/vecorge-plot "$stage/.agents/skills/vecorge-plot"
```

- 有差异时先保留本机改稿，按比较结果同步新增、修改和移除的文件，再运行 `diff` 核对。通用绘图规则随库维护，主题限定和验收入口写在[工作台图配置](../config/benchmark-plot.md)中。
- 在干净环境从清单安装，用同批记录复核受影响的图式和导出格式。绘图库的[示例](https://github.com/CelestialMelody/vecorge-plot/tree/3cc43a40efe9b1acb9f57d52c267bf36c35cdabc/example)和[上游技能](https://github.com/CelestialMelody/vecorge-plot/tree/3cc43a40efe9b1acb9f57d52c267bf36c35cdabc/.agents/skills/vecorge-plot)可按锁定提交查看。

## 终端库源码

- [与依赖锁定一致的源码目录](https://github.com/CelestialMelody/vecorge-console/tree/438b31f319a215cf140dffc00986b25abf3cc058/src)包含 `_text.py` 的控制序列过滤、`console.py` 的输出流和失败详情、`progress.py` 的进度重绘，以及 `report.py` 的报告和表格。

## 参考资料

[^requirements]: [主机 Python 依赖与锁定提交](../../requirements.txt)
[^defaults]: [默认 Python 解释器的选择](config/default.mk.md)
