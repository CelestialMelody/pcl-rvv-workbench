# 点字段读写：从四项基准到七种点型与完整计数

[四项读写基准](#4-结果) · [七型索引加载](#首轮两种索引顺序) · [七型直接读取图表](#直接顺序的七种点型) · [多字段反转](#同云多字段的反转) · [普通平面与近邻](#普通平面计数与真实近邻) · [复跑入口](#复现)

## 摘要

在 Milk-V Jupiter 上，四项 PointXYZI 基准的 44 个任务与规模组合中，分段读写有 40 组快于逐字段。扩展到七种点型后，直接顺序读取 XYZ 的 105 组配对中位数均支持分段。完全乱序访问 1,048,576 点时，七种点型均由逐字段获益。读法还取决于要取的字段和后续运算。直接读取 65,536 个 PointNormal 的 XYZ 与法线时，两组三字段都用分段反而更慢。普通平面计数按奇数点号取点时，当前 RISC-V 向量扩展（RVV）路径也慢于普通 C++。

## 1. 问题与目标

以下数值来自原始板卡批次。现行复跑程序通过 [Fields 与成员偏移](tutorial.md#从标签到成员)核对点型，逐字段和分段对照仍固定各自的指令。矩阵预生成字节偏移，完整球面和平面计数在调用内换算点号。离线复算沿用归档的输入清单与轮次，不能据此推断接口变更的性能增益。

本实验按选点方式和读写方向定义四项任务。跨步访问以固定的点步长遍历相邻点，索引访问按预先构造的字节偏移选点。加载从点数组提取坐标到三个连续数组，存储把三个数组的坐标写回点数组。每项任务都比较普通 C++ 基线和两种显式 RVV 实现。逐字段实现分别访问 x、y、z，分段实现把同一个点内连续的 x、y、z 作为一段访问。两种实现使用同一组点地址[^implementation]。

四项基准先验证坐标、写入位置和边界，再比较分段读写的收益。索引加载在大规模出现反转后，我们固定单精度双倍寄存器分组（`f32m2`），改变点记录大小、索引顺序和访问规模。最后把加载方式带回球模型、普通平面和法线平面的公开调用，检查取点之后的计算如何影响结果。

主题保留两套可直接选用的辅助函数。`*_fields_*` 分别读写各字段，`*_seg_*` 一次读写相邻字段。跨步和索引加载的通用入口均在三个字段按请求顺序连续时使用分段，其余布局按字段读取。调用方还可以显式选择另一种原语，并在自己的完整函数中比较耗时。[指令选择与适用布局](tutorial.md#按地址关系选指令)

## 2. 实现与验证方法

### 四项基准的读写检查

普通 C++ 循环允许编译器自动向量化。显式方法直接调用 PCL 逐字段或分段帮助函数。跨步任务按点步长计算地址，索引任务从预生成的偏移数组加载每个通道的地址增量。加载的两个显式方法共用三次数组写出，存储的两个显式方法共用三次连续读取。本实验直接调用两个显式入口，通用入口的默认选择不影响两组测量[^implementation]<sup>,</sup>[^load-method]<sup>,</sup>[^store-method]。

读写测试为每个点的每个坐标填入可辨认的值，用来检查取错点或混淆 `x`、`y`、`z`。读取用例逐个核对取出的坐标。按逆序索引写回的用例同时检查坐标写到了指定点，并且该点的强度字段 `intensity` 仍是原值。普通和显式 RVV 各通过 2 项字段位置与布局检查，RVV 再通过 14 项读写测试。其中，单倍寄存器组的三字段跨步读取在 17 行记录上逐通道核对连续、间隔和倒序三种布局。下文的独立读写计时使用双倍寄存器组。四个性能程序在 QEMU 上都用 0、1、16、37 个点核对三种方式，检查输出值、写入范围及其他字段是否保持原值[^verification]<sup>,</sup>[^bench-check]。

对编译后二进制按函数查看反汇编。跨步加载的普通 C++ 函数包含 `vlseg8e32.v` 和 `vse32.v`。显式存储的跨步路径分别包含 `vsse32.v` 和 `vssseg3e32.v`，索引路径分别包含 `vsuxei32.v` 和 `vsuxseg3ei32.v`。反汇编确认所比较的代码形态，计时由板卡程序采集[^bench-build]。

整理点字段特征后，补丁生成的头文件与接入后的 PCL 源码均通过字段和读写测试。以同一配置重建四项性能程序后，两种模式的机器码和只读数据与整理前一致。下文的计时与图来自完整实板采样。[点字段特征](tutorial.md#点字段特征的命名与选用)

### 直接顺序、恒等索引与完全乱序

对于每点 32 字节的 PointXYZI，直接读取 `cloud[i]` 按固定步长前进。恒等点号 `[0,1,2,3]` 对应记录起点 `[0,32,64,96]` 字节，乱序示例 `[3,0,2,1]` 对应 `[96,0,64,32]` 字节。索引原语预先生成偏移，普通 C++ 按偏移除以记录大小恢复点号。显式 RVV 直接读取使用三条 `vlse32.v` 或一条 `vlsseg3e32.v`。两类索引都实际读偏移表，再用三条 `vluxei32.v` 或一条 `vluxseg3ei32.v` 取 XYZ。

原语计时覆盖函数调用、取数与连续输出写入，生成点云、换算偏移、预热及逐元素核对在计时外。完整计数包含公开入口分流、索引识别、地址换算、阈值和计数。实际近邻回放保留搜索返回顺序，搜索耗时单独排除。

四项基准中的索引读写使用互素步长置换。七型实验用递增点号构造恒等输入，完全乱序用 `std::mt19937(12345)` 和 `std::shuffle` 生成全排列。每个索引读取结果都按原始点号逐元素核对，另查输出数组的首尾保护值。两云读取使用同一组点号，按各自记录大小分别计算地址。

## 3. 实验条件与指标

实板为 Milk-V(M1) Jupiter，使用第 4 号核心，Linux 为 6.6.63，实测向量寄存器位宽 256 位。采样前后读取的调频策略均为 `performance`。GCC 16.1.1 交叉构建共用 `-O3 -march=rv64gcv_zvl256b -mabi=lp64d -mrvv-vector-bits=zvl`。基线侧取消定义 `__RVV10__`，显式侧设置该宏[^bench-build]。

四项基准使用程序生成的 `PointXYZI` 数据和预分配输出，规模从 1,024 点逐倍增加到 1,048,576 点。每档六轮，每轮三种方法各执行一次并轮换首位。每条样本预热一次，计时 128 次完整遍历。每项得到 198 条样本，四项合计 792 条。计时覆盖热函数调用、访存和写出。索引任务的偏移读取在计时区间内，输入生成、分配、预热、输出重置和检查发生在计时区间外[^sampling]<sup>,</sup>[^timer]。

每条样本的每点耗时为 `total_ns / (points × iterations)`。对同一任务、同一规模和同一轮，分别用普通 C++ 基线耗时除以逐字段和分段候选的耗时。表 1 和图 1–4 的点值取六轮比值的中位数，图上误差棒端点为六轮比值的最小值和最大值，水平虚线标出 1 倍[^statistics]<sup>,</sup>[^plot-settings]。

直接比较两种显式实现时，以同轮逐字段耗时除以分段耗时，再取六轮比值的中位数。中位数大于 1 表示该档分段耗时较短[^statistics]。

七型实验分两批完成。首轮覆盖七种点型、两种索引顺序和 15 档规模，共 210 组，另有 99 组补测和 6 组球模型复验，合计 6,498 条。随后加入 105 组直接顺序，三种场景共 315 组基础输入。为比较不同场景的耗时，另选九个交叉点，在直接读取的同一轮重测两种索引顺序。直接、恒等与乱序三种 XYZ 读法的跨场景对照只用这九组同轮样本。

| 后续测量 | 样本数 | 比较范围 |
|---|---:|---|
| 直接顺序 | 1,890 | 七型各 15 档，每组 6 轮、3 种方法 |
| 交叉点索引重测 | 324 | 三型各 3 档，每轮另测恒等、完全乱序各 3 种方法 |
| 多字段 | 648 | 四类字段组合、两档规模、三种访问顺序 |
| 原云大小、近邻、完整平面 | 198 | 加载 54 条、实际近邻 18 条、平面 126 条 |
| 合计 | 3,060 | 独立复测的 903 条另列 |

七型实验的耗时图显示各轮每点纳秒数的中位数。比值图先逐轮用分子耗时除以分母耗时，再取中位数，大于 1 表示分母方法更快。折线图和柱状图的误差棒覆盖各轮最小至最大观测值，热图标注中位数。主测每组 6 轮，球模型复验每组 9 轮。补测的轮数、预热和计时遍数见[逐档统计表](../../../../topic/common/rvv-point-kernel/perf/report/access-study/README.md)。

## 4. 结果

### 四项 PointXYZI 读写基准

表 1 将每项任务的 11 档中位数汇总为范围，同时列出未舍入中位数大于 1 的规模数。图 1 至图 4 各对应一个任务，每张图分别给出逐字段和分段相对于该任务普通 C++ 基线的加速比。跨步加载另附每 1,024 点耗时图。

**表 1。** 四项任务的配对加速比中位数范围，单位为倍。较快档数按未舍入的中位数统计。

| 任务 | 逐字段范围 | 逐字段 > 1 | 分段范围 | 分段 > 1 |
| --- | ---: | ---: | ---: | ---: |
| 跨步加载 | 0.915–1.443 | 5/11 | 1.154–1.892 | 11/11 |
| 索引加载 | 0.989–1.321 | 10/11 | 1.010–1.388 | 11/11 |
| 跨步存储 | 0.912–0.998 | 0/11 | 0.991–1.333 | 10/11 |
| 索引存储 | 0.847–1.209 | 4/11 | 0.973–1.436 | 10/11 |

#### 加载

图 1 中，跨步分段加载在 1,024 点的配对中位数为 1.840 倍，六轮观测范围为 1.754 至 1.897 倍。最大规模时中位数为 1.167 倍。图 2 中，索引分段加载在同样两个规模的中位数依次为 1.294 和 1.181 倍。同一最大规模下，索引逐字段加载的配对中位数为 1.233 倍，高于该档的分段中位数。[跨步加载每 1,024 点耗时图](img/common/rvv-point-kernel/strided-xyz-load-per-1024.svg)

![图 1。跨步加载的配对加速比](img/common/rvv-point-kernel/strided-xyz-load-speedup.svg)

**图 1。** 跨步加载（`strided_xyz_load`）读取连续排列的点。点为六轮配对比值的中位数，误差棒为观测范围。

![图 2。索引加载的配对加速比](img/common/rvv-point-kernel/indexed-xyz-load-speedup.svg)

**图 2。** 索引加载（`indexed_xyz_load`）读取偏移指定的点。点和误差棒使用与图 1 相同的统计口径。

#### 存储

图 3 和图 4 表明，分段存储在小规模和最大规模的收益不同。1,024 点时，跨步路径的配对中位数为 1.333 倍，误差棒为 1.225 至 1.357 倍。索引路径的中位数为 1.365 倍，范围为 1.360 至 1.564 倍。到 1,048,576 点时，两个中位数分别为 1.022 和 1.041 倍。

![图 3。跨步存储的配对加速比](img/common/rvv-point-kernel/strided-xyz-store-speedup.svg)

**图 3。** 跨步存储（`strided_xyz_store`）从三个数组读取坐标，按点步长写回。误差棒覆盖该规模六轮的配对比值。

![图 4。索引存储的配对加速比](img/common/rvv-point-kernel/indexed-xyz-store-speedup.svg)

**图 4。** 索引存储（`indexed_xyz_store`）按字节偏移把三字段写到各目标点。误差棒覆盖该规模六轮的配对比值。

四项基准的 44 个组合中，分段有 42 组快于普通 C++，40 组快于逐字段。逐字段占优的四组都出现在 131,072 至 1,048,576 点的索引加载。最大规模的逐字段/分段中位比为 0.953，六轮范围为 0.949 至 0.963。为判断反转是否与互素步长置换有关，下面把同一批点改按恒等或完全乱序的点号读取。

### 首轮两种索引顺序

![首轮恒等索引](img/access-study/prior-record-size-ascending.svg)

![首轮完全乱序](img/access-study/prior-record-size-shuffled.svg)

**首轮图 1–2。** 选取 PointXYZ、PointXYZI 和 PointXYZRGBNormal 代表 16、32、48 字节记录。横轴为 16 至 4,096 点，纵轴为同轮逐字段/分段耗时比，虚线为 1 倍。首轮完全乱序在 524,288 与 1,048,576 点两档的 84 轮均为逐字段更快。[七型主测](../../../../topic/common/rvv-point-kernel/perf/report/access-study/prior-indexed.tsv) · [首轮补测](../../../../topic/common/rvv-point-kernel/perf/report/access-study/prior-supplement.tsv)

### 球模型完整计数

用相同点号、球模型自身的坐标夹具复验公开计数。在 1,048,576 项时，PointXYZ 的逐字段/分段配对中位比从恒等的 1.163 变为完全乱序的 0.964，PointXYZRGBNormal 从 1.805 变为 0.957。各自 9 轮的方向一致。65,536 项 PointXYZ 乱序则为 0.993，范围 0.987–1.008，接近持平。[六组完整计数的毫秒数与比值](../../../../topic/common/rvv-point-kernel/perf/report/access-study/prior-sphere.tsv)

### 直接顺序的七种点型

**直接读取图 1–14。** 每型左图为普通 C++、逐字段和分段的耗时（ns/点），右图为同轮逐字段/分段比值。横轴为 16 至 4,096 点的九个实测档位，各点和误差棒使用六轮中位数与观测范围。

| 点型 | 字节/点 | 耗时图 | 比值图 |
|---|---:|---|---|
| PointXYZ | 16 | [ns/点](img/access-study/PointXYZ-latency.svg) | [逐字段/分段](img/access-study/PointXYZ-ratio.svg) |
| PointXYZI | 32 | [ns/点](img/access-study/PointXYZI-latency.svg) | [逐字段/分段](img/access-study/PointXYZI-ratio.svg) |
| PointXYZRGB | 32 | [ns/点](img/access-study/PointXYZRGB-latency.svg) | [逐字段/分段](img/access-study/PointXYZRGB-ratio.svg) |
| PointXYZRGBA | 32 | [ns/点](img/access-study/PointXYZRGBA-latency.svg) | [逐字段/分段](img/access-study/PointXYZRGBA-ratio.svg) |
| PointNormal | 48 | [ns/点](img/access-study/PointNormal-latency.svg) | [逐字段/分段](img/access-study/PointNormal-ratio.svg) |
| PointXYZRGBNormal | 48 | [ns/点](img/access-study/PointXYZRGBNormal-latency.svg) | [逐字段/分段](img/access-study/PointXYZRGBNormal-ratio.svg) |
| PointXYZINormal | 48 | [ns/点](img/access-study/PointXYZINormal-latency.svg) | [逐字段/分段](img/access-study/PointXYZINormal-ratio.svg) |

![PointXYZ 直接访问的配对比值](img/access-study/PointXYZ-ratio.svg)

PointXYZ 在 4,096 点时的逐字段/分段中位比为 1.696，六轮范围为 1.653–1.703。下面将规模扩大至 32,768–1,048,576 点。

![大规模直接加载](img/access-study/direct-large-ratios.svg)

**直接读取图 15。** 热图每行对应一个点型，每列为 32,768 至 1,048,576 点的实测规模，数值为逐字段/分段配对中位比。九档主曲线的 376/378 轮、六档大规模的 243/252 轮由分段获益。[直接顺序全部 15 档](../../../../topic/common/rvv-point-kernel/perf/report/access-study/direct.tsv)

### 访问同样多的点会有多大差距

![分段读取的同轮交叉比较](img/access-study/cross-segment.svg)

**交叉图。** 左列为恒等分段/直接分段，右列为乱序分段/直接分段。每个代表点型实测 4,096、65,536、1,048,576 点。分子和分母来自同轮重采，直接侧只计一次。表内记录了实际分子和分母。图的方向若与表相反，应先对每轮比值取倒数再取中位数。[交叉点的两种索引读法](../../../../topic/common/rvv-point-kernel/perf/report/access-study/cross-index.tsv) · [各方法跨场景配对](../../../../topic/common/rvv-point-kernel/perf/report/access-study/cross-paired.tsv)

![固定访问次数的五组 PointXYZI 读取](img/access-study/nm-load.svg)

**固定访问数图。** 原云有 N 个点，访问数 M 固定为 65,536。各列为普通、逐字段、分段的耗时（ns/点）。大云恒等前缀的分段耗时为 14.87 ns/点，无放回乱序为 280.45 ns/点，步长 16 的递增子集为 32.04 ns/点。实际地址跨度和访问顺序都值得保留。[固定 M 的五组统计](../../../../topic/common/rvv-point-kernel/perf/report/access-study/nm-all.tsv)

### 同云多字段的反转

![多字段主测](img/access-study/multi-ratios.svg)

**多字段图。** 左列为 PointXYZI 的 XYZ 逐字段/分段耗时比，强度 I 单独读取。其余三列为 XYZ 和法线都逐字段/都分段的耗时比，分别表示同云、同云再加曲率 C 和独立两云加曲率。每行标出访问数和顺序。记录内的 XYZ 第四分量及法线后的间隔须跳过，曲率单独读取。

直接读取 65,536 项 PointNormal 时，XYZ 与法线的主测比值为 0.579，加曲率后为 0.546。相应的 12 轮复测分别得到 0.484 和 0.613。前者以 XYZ 逐字段、法线分段的中位耗时最低，后者以全逐字段最低。65,536 项两云乱序的复测值为 1.005，观测区间跨过 1。[多字段主测及四种组合](../../../../topic/common/rvv-point-kernel/perf/report/access-study/multi.tsv)

### 普通平面计数与真实近邻

![普通平面完整计数](img/access-study/plane-public.svg)

**普通平面图。** 各列为普通 C++、当前 RVV 和仅改非恒等索引读法的逐字段候选，每格为毫秒/次公开调用。奇数点号从 2M 个点中取 `[1,3,…,2M−1]`。1,048,576 项的普通/当前配对中位比为 0.635，复测为 0.632，12 轮均由普通入口更快。仅改用逐字段进一步增加了耗时。[平面主测](../../../../topic/common/rvv-point-kernel/perf/report/access-study/plane.tsv)

![实际近邻列表的加载回放](img/access-study/neighbor-replay.svg)

**近邻回放图。** 对 PCL 的 `milk.pcd` 做 2,048 次 32 近邻查询。回放原云 13,704 点中的 65,536 项访问，共 13,695 个不同点号。柱高为六轮每点耗时中位数（ns/点），误差棒为最小至最大值。逐字段/分段主测为 1.011，复测为 1.022，两批范围均跨过 1。[近邻回放](../../../../topic/common/rvv-point-kernel/perf/report/access-study/real.tsv)

### 独立复测

903 条复测中，矩阵 795 条、完整平面 108 条。各条件分别采 9 或 12 轮，后续分析保留各自的遍历次数和范围。[复测方法对照](../../../../topic/common/rvv-point-kernel/perf/report/access-study/repeat.tsv) · [复测跨场景对照](../../../../topic/common/rvv-point-kernel/perf/report/access-study/repeat-cross.tsv)

### 在法线平面调用中复核

前面的多字段测试将读取结果写到连续数组。下面这组独立的完整调用对照保留距离、角度与输出处理，只改变法线读法。

法线平面模型同时读两份结构体数组。一份提供 XYZ，另一份提供点法线和曲率。对 `pcl::Normal`，`normal_x`、`normal_y`、`normal_z` 是三个连续的 `float`，可以用一条索引分段指令读取。曲率留在单字段加载中。这个布局条件表示可以用分段指令，耗时选择还取决于后面的计算[^normal-select]<sup>,</sup>[^normal-count]。

为隔离加载方式的影响，在计数和选点中只切换法线三个分量的读取指令。两侧的 XYZ 加载、曲率、输入、计算公式及输出处理相同。板卡为 Milk-V Jupiter，绑定 CPU 4，向量寄存器宽 256 位。每档轮流执行两种方法，计 8 个配对轮，各样本预热 16 次，计数计时 32 次、选点计时 64 次。选点覆盖递增索引的混合内点、同一输入的乱序和递增索引的全内点。计数覆盖有缺口的递增索引及乱序索引。下表比值是每轮逐字段耗时除以分段耗时，再取中位数，大于 1 表示分段耗时较短。

| 完整调用 | 17 项 | 128 项 | 4,096 项 | 65,536 项 |
| --- | ---: | ---: | ---: | ---: |
| 选点，递增、混合内点 | 1.183× | 1.022× | 1.118× | 1.109× |
| 选点，乱序、混合内点 | 1.177× | 1.021× | 1.065× | 1.008× |
| 选点，递增、全内点 | 1.044× | 1.024× | 1.102× | 1.110× |
| 计数，递增奇数索引 | 0.638× | 0.961× | 0.948× | 1.143× |
| 计数，乱序奇数索引 | 0.645× | 0.958× | 1.119× | 0.982× |

选点在 4,096 项的三组输入中，8 轮均由分段路径更快。乱序达到 65,536 项时，收益收窄到约 0.8%。选点在编译时检查法线字段是否相邻，相邻时使用分段指令，有间隔时按字段读。单独切换计数的加载方式时，17 和 128 项在两种顺序下均为逐字段更快，最大档乱序也是逐字段 8 轮均更快。

反汇编确认，两种完整调用都把法线的三条 `vluxei32.v` 换成一条 `vluxseg3ei32.v`。计数中单独替换加载指令时，循环内多了三次将向量寄存器组保存到栈、三次从栈读回的操作。选点的对应栈存取次数没有增加。完整函数中其他中间值占用的寄存器会改变分段加载的实际开销。现行计数还用向量乘标量求角，减少寄存器占用。相邻法线字段用分段加载，有间隔时逐字段读取[^normal-select]<sup>,</sup>[^normal-count]。

### 五处调用改用公共入口后的复核

法线平面计数和选点各有两处三字段索引加载，分别读取 XYZ 和法线。球模型计数另有一处读取 XYZ。三种算法把字段偏移交给[公共加载助手](tutorial.md#索引加载的字节偏移)，保留各自的点型检查和索引范围检查。

用同一编译配置分别构建原有分支和公共入口版本。三项 RVV 性能程序各自的 `.text` 段与改动前逐字节相同，覆盖了加载指令、寄存器分配和栈访问。另用偏移 4、8、12 的记录检查公共入口，得到一条 `vluxseg3ei32.v`。偏移 4、12、16 和倒序的 12、8、4 均得到三条 `vluxei32.v`。

在 Jupiter 第 4 核上轮换两个 RVV 版本，按完整调用核对结果。每档 6 个配对轮，每条预热 4 次、计时 16 次。表中为同轮原有分支耗时除以公共入口耗时的中位数。

| 公开调用 | 17 项 | 4,096 项 | 65,536 项 | 262,144 项 |
| --- | ---: | ---: | ---: | ---: |
| [法线平面计数](../../sample_consensus/normal-plane/count-within-distance/tutorial.md) | 0.993 | 1.174 | 1.000 | 0.999 |
| [法线平面选点](../../sample_consensus/normal-plane/select-within-distance/tutorial.md) | 0.977 | 0.996 | 1.007 | 0.998 |
| [球模型计数](../../sample_consensus/sphere/count-within-distance/tutorial.md) | 1.037 | 1.000 | 1.033 | 1.000 |

法线平面计数的 4,096 项比值在 0.955 至 1.585 之间波动。将每条样本改为预热 16 次、计时 128 次，独立复测 12 轮，中位数为 0.984，范围为 0.658 至 1.357。两份程序生成的机器码相同，这些波动不能证明提取公共入口带来加速。

## 5. 讨论与结论

四项基准在 PointXYZI 上测得跨步加载和两种存储各有 11/11 档分段更快，索引加载为 7/11 档。七种点型的直接顺序测量进一步支持优先试跨步分段。对于完全乱序的大云，逐字段候选值得带回实际算法同轮复验。

同时需要 XYZ 和法线时，应分别比较两组三字段的读法。PointNormal 的同云结果表明，即使两组字段各自连续，全部分段也可能退化。普通平面会识别恒等索引并逐批检查，加载原语的恒等列表则始终执行索引读取。选择候选时要把识别、地址换算和后续计算计入完整调用。缓存、地址转换和硬件调度各自对这些变化的影响仍需独立验证。

## 复现

- [四项读写基准](../../../../topic/common/rvv-point-kernel/doc/run-command.md#板卡测量报告与图)使用 `BENCH` 选择任务，`make report` 和 `make plot` 按运行编号读取单批记录。默认版本从候选补丁生成读写头。四个性能程序曾在 1,024、16,384、262,144 点各复验两轮，图 1–4 使用完整的 11 档六轮采样。
- [七型读取、多字段和公开计数](../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)使用 `TOPIC_VERSION=pcl`。按准备清单执行[完整联合复算](../../../../topic/common/rvv-point-kernel/doc/run-command.md#完整联合复算)，或单独[核对首轮归档](../../../../topic/common/rvv-point-kernel/doc/run-command.md#首轮归档核对)。
- [具名用例](../../../../topic/common/rvv-point-kernel/doc/test-command.md)用于核对字段、边界、采样协议和统计完整性。

图 1–4 与以下公开简报来自对应任务的同一批采样。[跨步加载](../../../../topic/common/rvv-point-kernel/perf/report/strided_xyz_load/summary.txt) · [索引加载](../../../../topic/common/rvv-point-kernel/perf/report/indexed_xyz_load/summary.txt) · [跨步存储](../../../../topic/common/rvv-point-kernel/perf/report/strided_xyz_store/summary.txt) · [索引存储](../../../../topic/common/rvv-point-kernel/perf/report/indexed_xyz_store/summary.txt)

## 参考资料

[^implementation]: [当前 PCL 帮助函数、数据流及四项程序](tutorial.md)
[^load-method]: [索引加载的字节偏移与显式路径](../../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_load.cpp)
[^store-method]: [索引存储的连续读取和离散写回](../../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_store.cpp)
[^verification]: [构建模式、具名用例和验证分组](../../../../topic/common/rvv-point-kernel/Makefile)
[^bench-check]: [三个方法的非计时检查和采样入口](../../../../topic/common/rvv-point-kernel/perf/include/xyz_bench.hpp)
[^bench-build]: [两套构建模式和逐符号反汇编入口](../../../../topic/common/rvv-point-kernel/perf/mk/bench.mk)
[^sampling]: [按规模和轮次采样、轮换执行顺序](../../../../util/lib/python/perf/board.py)
[^timer]: [单样本的预热、计时和输出检查](../../../../topic/common/rvv-point-kernel/perf/include/xyz_bench.hpp)
[^statistics]: [原始样本与同轮配对统计](../../../output/perf.md#配对与汇总)
[^plot-settings]: [点值、误差棒和图表单位](../../../config/benchmark-plot.md#图版与统计)
[^normal-select]: [法线平面选点如何选择加载方式](../../sample_consensus/normal-plane/select-within-distance/tutorial.md#用一次索引加载取齐字段)
[^normal-count]: [计数中的字段加载对照](../../sample_consensus/normal-plane/count-within-distance/report.md#字段读取方式的选择)
