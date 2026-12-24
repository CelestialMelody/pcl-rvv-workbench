# PCL RVV Workbench

这是 PCL（点云库）RVV（RISC-V 向量扩展）优化的配套工作台。PCL 源码由独立仓库提供，工作台负责交叉构建、核对正确性、在目标板卡上测量，并把报告中的数值追溯到原始样本。

**两个常用入口**

- **运行一个测试。** 在工作台根目录[运行三字段跨步加载用例](topic/common/rvv-point-kernel/doc/run-command.md#运行单项测试)，用 QEMU（指令集模拟器）检查读出的 x、y、z 是否对应同一个输入点[^strided-load-test]。
- **回看一次板卡测量。** 主机已有采集记录时，[按编号查看报告](topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)，用 `RUN_ID` 定位该批的样本、摘要和完整报告。重画时要换单位或样式，可查绘图配置[^plot-config]。

**首次使用**

先查看[工作台工具与运行库版本](doc/env/tool-version.md)，核对交叉工具链、QEMU 和实板各自使用的库。

1. 准备 GNU Make 和 RISC-V 交叉工具链，在主机[安装终端库和绘图库](doc/topic/console/tutorial.md#工作台安装)。[依赖清单](requirements.txt)分别固定 `vecorge-console` 和 `vecorge-plot` 的上游 Git 提交。
2. [按顺序构建八项依赖](doc/env/dependency/README.md)，再[构建 PCL 支撑安装](doc/env/pcl/rvv.md)，逐项查看日志和安装产物。依赖脚本在 `util/env/dependency/`，PCL 脚本在 `util/env/pcl/`[^pcl-compilation]。
3. [填写主题配置并预览](#配置与预览)，检查源码、头文件、库和工具位置。

## 工作台命令

- 在工作台根目录运行。根 Makefile 从 `topic/<TOPIC>/Makefile` 选择入口，`make help` 的第一行显示当前主题，随后列出支持的操作。`TOPIC` 可取 `模块/主题` 或 `模块/主题组/主题`[^root-make]。

```bash
make help
```

- [从 Make 命令到板卡报告和图表](doc/topic/topic-make/tutorial.md)以法线平面内点计数为例，依次讲解[构建](doc/topic/topic-make/build.md)、[实板采集](doc/topic/topic-make/board-benchmark.md)、[报告复算](doc/topic/topic-make/report.md)和[离线绘图](doc/topic/topic-make/plot.md)。

### 主题命令

- 点字段主题比较 AoS 点记录的跨步和索引读写，封装逐字段与分段辅助函数供调用方选择。[主题命令](topic/common/rvv-point-kernel/doc/run-command.md) · [单项测试](topic/common/rvv-point-kernel/doc/test-command.md) · [实现说明](doc/topic/common/rvv-point-kernel/tutorial.md) · [读写基准与七型实验报告](doc/topic/common/rvv-point-kernel/report.md) · [复跑矩阵](topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
- 整云坐标变换使用 `TOPIC=common/transforms/transform-point-cloud`，验证矩阵重载的字段复制、原地写回和短输入回退。[主题命令](topic/common/transforms/transform-point-cloud/doc/run-command.md) · [单项测试](topic/common/transforms/transform-point-cloud/doc/test-command.md) · [实现教程](doc/topic/common/transforms/transform-point-cloud/tutorial.md) · [成果报告](doc/topic/common/transforms/transform-point-cloud/report.md)
- FPFH 的 SPFH 直方图加权合成使用 `TOPIC=features/fpfh`。[主题命令](topic/features/fpfh/doc/run-command.md) · [单项测试](topic/features/fpfh/doc/test-command.md) · [实现教程](doc/topic/features/fpfh/tutorial.md) · [成果报告](doc/topic/features/fpfh/report.md)
- 平面点云裁剪使用 `TOPIC=filters/plane-clipper3d/clip-point-cloud3d`，验证整云和显式索引子集的保序追加、平面边界及派生类回退。[主题命令](topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md) · [单项测试](topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md) · [实现教程](doc/topic/filters/plane-clipper3d/clip-point-cloud3d/tutorial.md) · [成果报告](doc/topic/filters/plane-clipper3d/clip-point-cloud3d/report.md)
- DOTMOD 的点积模板匹配使用 `TOPIC=recognition/dotmod`。[主题命令](topic/recognition/dotmod/doc/run-command.md) · [单项测试](topic/recognition/dotmod/doc/test-command.md) · [实现教程](doc/topic/recognition/dotmod/tutorial.md) · [成果报告](doc/topic/recognition/dotmod/report.md)
- 整云与索引配对的点到平面最小二乘使用 `TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation`，核对有效点对、正规方程、刚体变换矩阵和方程溢出后的回退。[主题命令](topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md) · [单项测试](topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md) · [实现教程](doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md) · [成果报告](doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/report.md)
- RVV 反余弦主题使用 `TOPIC=common/rvv-math/acos`，覆盖单列反余弦和三维锐角。[主题命令](topic/common/rvv-math/acos/doc/run-command.md) · [单项测试](topic/common/rvv-math/acos/doc/test-command.md) · [实现教程](doc/topic/common/rvv-math/acos/tutorial.md) · [成果报告](doc/topic/common/rvv-math/acos/report.md) · [镜像说明文件](doc/mirror/topic/common/rvv-math/acos/README.md)
- 法线平面内点计数使用 `TOPIC=sample_consensus/normal-plane/count-within-distance`。[主题命令](topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md) · [单项测试](topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md) · [实现教程](doc/topic/sample_consensus/normal-plane/count-within-distance/tutorial.md) · [成果报告](doc/topic/sample_consensus/normal-plane/count-within-distance/report.md)
- 法线平面选点使用 `TOPIC=sample_consensus/normal-plane/select-within-distance`，核对内点顺序及残差。[主题命令](topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [单项测试](topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md) · [实现教程](doc/topic/sample_consensus/normal-plane/select-within-distance/tutorial.md) · [成果报告](doc/topic/sample_consensus/normal-plane/select-within-distance/report.md)
- 球模型内点计数使用 `TOPIC=sample_consensus/sphere/count-within-distance`，核对索引取点和球壳边界。[主题命令](topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [单项测试](topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [实现教程](doc/topic/sample_consensus/sphere/count-within-distance/tutorial.md) · [成果报告](doc/topic/sample_consensus/sphere/count-within-distance/report.md)
- 普通平面内点计数使用 `TOPIC=sample_consensus/plane/count-within-distance`，核对严格 double 阈值、融合点积次序以及跨步和索引读取。[主题命令](topic/sample_consensus/plane/count-within-distance/doc/run-command.md) · [单项测试](topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](doc/topic/sample_consensus/plane/count-within-distance/tutorial.md) · [成果报告](doc/topic/sample_consensus/plane/count-within-distance/report.md)

### 配置与预览

- 主机需 Python 3.11 或更新版本。正确性验证还使用 RISC-V 工具链、QEMU、选定的 PCL 源码和支撑安装，以及 Eigen、Boost、GoogleTest（当前支撑版本为 1.18）。完成首次安装后，由 `config/default.mk` 提供默认值。在根目录用模板建立本机配置并按需填写。[构建配置字段](doc/config/topic-build.md)

```bash
test -f config/local.mk || cp config/local.mk.example config/local.mk
```

- 检查所选主题的源码、头文件、库与工具。

```bash
make check-config
```

- 预览会检查输入、查询工具链系统根并打印编译、链接和运行命令，实际执行时才写入构建目录和日志[^shared-build]。

```bash
make verify DRY_RUN=1
```

### 构建与验证

- 验证工作台候选、复验已接入的 PCL 或继续试验改动时，按[补丁与源码来源流程](.agents/skills/pcl-workbench-layout/references/pcl-patch.md)选择基线和构建入口。
- 改动点云循环时，按[点云读写方式](.agents/skills/pcl-workbench-implementation/references/point-access.md)核对索引、字段布局和实际调用耗时。
- 接入 PCL 前，[逐项核对](.agents/skills/pcl-workbench-layout/references/pcl-patch.md#接入前逐项核对)构建、安装和测试范围。
- 优化可能影响浮点计算或点的去留时，按[数值差异处理流程](.agents/skills/pcl-workbench-validation/references/numerical.md)检查边界、定位原因和验证修法。
- 修改已有优化时，按[源库代码组织与排版](.agents/skills/pcl-workbench-implementation/SKILL.md)处理入口分流、提前退出和代码段落。
- 同步 PCL 上游、拆分提交或发布优化分支时，查 [Git 分支与提交](.agents/skills/pcl-workbench-authoring/references/git.md)。

- 列出所选主题的测试源文件。

```bash
make list-tests
```

- 只构建测试驱动。

```bash
make build
```

- 构建并运行正确性检查。用例筛选和预期结果见各主题的命令页。

```bash
make verify
```

### 产物与定位

- 构建和日志分别写入 `build/topic/<topic>/` 和 `log/topic/<topic>/<run_id>/`。版本化构建在这两个位置各加一层版本目录。对象和链接产物旁的 `.command` 记录实际调用，命令结束时显示日志位置[^shared-build]。

## 当前内容

**测试、采集与图表**

- 点字段主题 `common/rvv-point-kernel` 验证字段读写。`make list-tests` 列出用例文件，`make verify` 运行完整验证。只跑一个用例时可查[单项测试清单](topic/common/rvv-point-kernel/doc/test-command.md)。
- 点字段性能程序测量 PointXYZI 的跨步或索引 xyz 读写，以 `BENCH` 选择任务[^xyz-benchmarks]。
- [在真实板卡上采集样本](topic/common/rvv-point-kernel/doc/run-command.md#新建实板采集)。主题的 `perf/config/sampling.mk` 设置规模、轮数、计时和预热遍数。板端计时库在 `util/lib/cpp/perf/`，主机统计库在 `util/lib/python/perf/`[^sampling-options]<sup>,</sup>[^sample-format]。
- 用 `make plot PUBLISH_REPORT=0` [在批次目录离线重绘](topic/common/rvv-point-kernel/doc/run-command.md#离线重绘)，导出整次遍历耗时、每 1,024 点耗时和配对加速比三类图，每类都有论文版和详版。省略 `PUBLISH_REPORT=0` 时，默认还会按主题和版本更新[报告附件](doc/output/perf.md#发布板卡证据)[^plot-output]。

**构建与维护**

- 依赖库与 PCL 的构建脚本通过 `util/env/command.sh` 运行，阶段日志在 `log/build/`。主题构建由 `mk/` 和 `util/mk/` 组织，日志在 `log/topic/`。两条流程共用 `util/command/run.py` 显示状态与失败详情[^console-guide]<sup>,</sup>[^workbench-design]。
- PCL 的 RANSAC OpenMP 指令改名和 FLANN 补丁作用于构建副本，点数据复制沿用原有实现[^pcl-build-notes]<sup>,</sup>[^flann-build-notes]。
- 排查问题时可查[PCL 构建告警](doc/env/pcl/warnings.md)。早期研究的来源与适用条件见研究资料索引[^research-index]。
- 主题测试与工作台工具各有验收要求。命名、注释和交付语言由撰写约定维护[^testing-policy]<sup>,</sup>[^tool-validation]<sup>,</sup>[^authoring-policy]。
- 配置、Makefile、脚本或源码有单独说明时，可在 `doc/mirror/` 下按原文件相对路径查找。
- 终端显示由公共规范维护，采样进度和报告文案由主题配置提供[^console-policy]<sup>,</sup>[^progress-config]<sup>,</sup>[^report-config]。

**本地文件**

- 建立本机规则和主题配置的方法见[工作副本设置](AGENTS.md#工作副本设置)。本机材料、环境依赖、临时文件与生成物按忽略规则保存。
- 初次建立本机忽略规则时，在工作台根目录执行以下命令。已有本机规则时，可自行与模板对照。[忽略规则模板](.gitignore.example)

```bash
test -e .gitignore || cp .gitignore.example .gitignore
```

## 完善方式

- 每次推进一项可检查的能力。说明目的、涉及的文件、复现方法和结果，经使用者检查后再安排下一步。
- 在本项目开展工作时，读[工作台协作入口](AGENTS.md)。要将目录布局、验证和文档规则带到另一个库，按 [Vecorge 接入说明](AGENTS.vecorge.md#接入其他工作台)复制通用文件，再从目标项目自己的入口引用。

## 参考资料

[^root-make]: [从主题 Makefile 选择入口与帮助](Makefile)
[^shared-build]: [命令预览、对象复用和日志生成规则](mk/topic.mk)
[^strided-load-test]: [三字段跨步加载测试的源码与断言](doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp.md)
[^plot-config]: [绘图配置入口](doc/mirror/topic/common/rvv-point-kernel/perf/config/plot.toml.md)
[^pcl-compilation]: [PCL 编译的源码、构建与安装关系](doc/env/pcl/compilation.md)
[^xyz-benchmarks]: [四种 xyz 性能程序的输入、输出和实现](doc/topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
[^sampling-options]: [规模、轮数、计时和预热参数](doc/config/topic-build.md#板卡采样参数)
[^sample-format]: [性能样本与配对汇总字段](doc/output/perf.md)
[^plot-output]: [科研图输出规范](doc/config/benchmark-plot.md#图版与统计)
[^console-guide]: [公共终端与命令执行教程](doc/topic/console/tutorial.md)
[^workbench-design]: [工作台构建与主题设计](.agents/skills/pcl-workbench-layout/SKILL.md)
[^pcl-build-notes]: [PCL 构建约定中的 RANSAC 补丁和点数据复制](doc/env/pcl/rvv.md#依赖与编译约定)
[^flann-build-notes]: [FLANN 工作副本和补丁的应用位置](doc/env/dependency/flann.md#配置与产物)
[^research-index]: [研究资料索引](doc/reference/README.md)
[^testing-policy]: [主题验证规则](.agents/skills/pcl-workbench-validation/SKILL.md)
[^tool-validation]: [工具验收规则](.agents/skills/pcl-workbench-validation/SKILL.md#工具验收)
[^authoring-policy]: [命名、注释与文档约定](.agents/skills/pcl-workbench-authoring/SKILL.md)
[^console-policy]: [终端输出规范](doc/topic/console/tutorial.md#工作台输出约定)
[^progress-config]: [板卡采样进度文案](doc/config/benchmark-progress.md)
[^report-config]: [板卡报告文案](doc/config/benchmark-report.md)
