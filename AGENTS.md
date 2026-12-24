# PCL RVV 工作台协作入口

## 开始与续接

- 工作范围、授权与交付遵循 [Vecorge 通用协作规则](AGENTS.vecorge.md)。
- 本仓库的公共入口是[首页的工作台命令](README.md#工作台命令)。
- 新建、恢复或交接阶段时使用[阶段与交接技能](.agents/skills/vecorge-stage-handoff/SKILL.md)。
- 使用已有工作副本时，如有 `background.md`，先完整读取工作台背景，再读该副本的 `AGENTS.local.md`（如有）。续接已有任务时，从该副本的 `tmp/README.md` 找到原阶段和上次检查点。新对话的启动说明给出本机入口和本次阶段路径。
- 正式引用、生成目录和本机阶段材料的分工见[正式引用与本机材料](.agents/skills/pcl-workbench-authoring/SKILL.md#正式引用与本机材料)。

## 本项目技能

- 在本工作台执行任务时选对应的项目技能。各技能链接到本任务适用的通用规则，再给出 PCL 的具体约定。
- 新增或修订规则时，先按内容的用途选文档。各类任务都应遵循的协作约定写入 `AGENTS` 文档，执行特定任务时查阅的判断条件、步骤和验收方法写入相应技能。
- 再按适用范围选维护位置。跨库复用的协作约定写入 [AGENTS.vecorge.md](AGENTS.vecorge.md)，跨库复用的任务规则写入 [Vecorge 通用技能](AGENTS.vecorge.md#vecorge-通用技能)。仅在 PCL 工作台适用的协作约定写入本文件，依赖 PCL 接口、构建、目录或验收条件的任务规则写入下列 PCL 技能。需要落实共用规则时，PCL 技能链接它并补充本地条件。
- 筛选 PCL 模块、审定候选或复筛暂缓项时，从[模块筛选与复筛](.agents/skills/pcl-workbench-layout/SKILL.md#模块筛选与复筛)进入通用筛选技能并确定交付位置。
- 为 PCL 建立、迁移或复验主题时，用 [pcl-workbench-layout](.agents/skills/pcl-workbench-layout/SKILL.md) 选择源码、补丁和构建入口。
- 为 PCL 设计、编写或审查向量实现时，用 [pcl-workbench-implementation](.agents/skills/pcl-workbench-implementation/SKILL.md) 核对分发、点型和回退。
- 优化前核对输入约定，以及核对编译宏、选择正确性用例或实板测量、验证构建工具时，用 [pcl-workbench-validation](.agents/skills/pcl-workbench-validation/SKILL.md)。
- 编写或审阅候选补丁、准备接入或提交 PCL 时，核对[写入 PCL 的注释](.agents/skills/pcl-workbench-authoring/SKILL.md#写入-pcl-的注释)。
- 调整工作台命名、注释和交付语言，或确定文档存放位置时，用 [pcl-workbench-authoring](.agents/skills/pcl-workbench-authoring/SKILL.md)。
- 撰写或审阅命令页、教程和报告时，打开对应的[文种参考页](.agents/skills/vecorge-documentation/SKILL.md#按文种阅读)。
- 写 PCL 源码教程时，同时按[代码实现讲解](.agents/skills/pcl-workbench-authoring/SKILL.md#代码实现讲解)核对实际构建和点类型。
- 接入 `vecorge-console` 时使用库提供的[终端接入技能](doc/topic/console/tutorial.md#终端接入技能)，项目的输出与退出码见[终端教程](doc/topic/console/tutorial.md#工作台输出约定)。
- 生成、重绘或审阅测量图时，使用工作台随附的 [vecorge-plot 技能](.agents/skills/vecorge-plot/SKILL.md)，按[工作台图表验收](doc/config/benchmark-plot.md#复核导出)核对论文版和详版。升级绘图库时，从[锁定提交同步整个技能目录](doc/mirror/requirements.txt.md#更新绘图库与技能)。

## 工作副本设置

- Git 从根目录的 `.gitignore` 读取该副本的忽略规则。首次建立时使用[公共模板](.gitignore.example)，更新时保留已有的本机条目。增加私有配置时同步模板和本机规则。换副本时单独保留仍需使用的背景、配置与阶段资料。
- 在根目录核对忽略状态。两条路径都应出现在输出中。[建立本机忽略规则](doc/mirror/.gitignore.example.md#建立本机规则)

```bash
git check-ignore -- AGENTS.local.md config/local.mk
```

- 用[主题配置模板](doc/mirror/config/local.mk.example.md#建立并检查)建立 `config/local.mk`。Make 先读公共默认值，再读本机覆盖，命令行赋值优先。相对路径从工作台根目录解释，保存后在下一次 Make 调用生效。运行 `make check-config` 核对所选主题的输入。[字段与读取顺序](doc/config/topic-build.md)
