# 主机 Python 依赖

## 安装位置

- `pip` 读取根目录的 `requirements.txt`。下面这行直接指定终端库的 Git 提交，安装后以 `vecorge_console` 导入。固定提交让不同工作副本使用同一实现[^requirements]。

```text
vecorge-console @ git+https://github.com/CelestialMelody/vecorge-console.git@438b31f319a215cf140dffc00986b25abf3cc058
```

- 主机需要 Python 3.11 或更新版本和 Git。默认使用工作台的 `.venv`，已有环境时可从根目录直接执行以下命令。用 `PYTHON` 选择其他解释器时，在对应环境安装[^defaults]。

```bash
.venv/bin/python -m pip install -r requirements.txt
```

- 首次使用时按[建环境与验证导入](../topic/console/tutorial.md#工作台安装)操作。需要绘图时[从独立源码安装绘图库](../config/benchmark-plot.md#安装绘图库)。

## 终端库源码

- [与依赖锁定一致的源码目录](https://github.com/CelestialMelody/vecorge-console/tree/438b31f319a215cf140dffc00986b25abf3cc058/src)包含 `_text.py` 的控制序列过滤、`console.py` 的输出流和失败详情、`progress.py` 的进度重绘，以及 `report.py` 的报告和表格。

## 参考资料

[^requirements]: [主机 Python 依赖及终端库的固定版本](../../requirements.txt)
[^defaults]: [默认 Python 解释器的选择](config/default.mk.md)
