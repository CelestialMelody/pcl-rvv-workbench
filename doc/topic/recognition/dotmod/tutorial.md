# DOTMOD 怎样读取窗口并计算分数

- 点云处理库 PCL 的 DOTMOD 在图像中移动模板，寻找看起来像模板的小块。输入的**量化图**用一个字节记录每格中出现的方向类别。不同的特征来源（例如颜色梯度和表面法线）各有自己的图，每种来源称为一个**模态**。模板保存每种模态的小块字节。用按位与测试图像和模板在同一格有没有共同方向，命中的格越多，窗口得分越高。
- 本文跟着一组真实用例，算出哪几个窗口和模板会通过阈值。优化用 RISC-V 向量扩展（RVV）同时检查多个格子，并直接从原图读取窗口。每份模板的累计命中数放在数组 `responses` 中，数组供不同窗口反复使用，每到一个新窗口先清零。
- `PCL_SOURCE` 是工作台构建时使用的 PCL 源码目录，下文从该目录摘录源码。[主题命令](../../../../topic/recognition/dotmod/doc/run-command.md) · [单项测试](../../../../topic/recognition/dotmod/doc/test-command.md) · [成果报告](report.md)

## 编译时选择实现

- `recognition/src/dotmod.cpp` 的 `pcl::DOTMOD::detectTemplates()` 把图像来源、评分阈值、检测结果数组和 `bin_size` 传给编译选中的实现。模板的原宽、高各除以 `bin_size`，得到扫描窗口的宽、高格数。

```cpp
#if defined(__RVV10__)
  // The RVV implementation reads the dominant map directly instead of materializing a
  // per-window sub-map, so the two implementations are kept side by side and the public
  // entry point only dispatches. Both produce the same detections in the same order.
  detectTemplatesRVV (modalities, template_response_threshold, detections, bin_size);
#else
  detectTemplatesStandard (modalities, template_response_threshold, detections, bin_size);
#endif
```

- 工作台用 `-U__RVV10__` 构建 `compiler-auto-vec`，进入 `detectTemplatesStandard()`。用 `-D__RVV10__` 构建 `rvv`，进入 `detectTemplatesRVV()`。两种构建使用相同的含 V 指令集选项，普通路径也允许编译器自动向量化[^build]。

## 两幅图与两份模板

- 工作台的 `AppendsDetectionsInWindowAndTemplateOrder` 用两幅 4×4 量化图模拟两种特征来源，记作 A 和 B。每份模板也各有一块 A、B 的 2×2 字节。十进制字节值 `3` 在二进制中为 `00000011`，表示两个方向都出现。后面的匹配只数格子，任何一格有共同方向便贡献一次。坐标用 `(x,y)` 表示列和行。[^example]。

```text
图 A                  图 B
y     x=0  1  2  3    y     x=0  1  2  3
0       3  2  0  0    0       0 16  0  0
1       4  8  2  0    1      32 64 16  0
2       0  4  8  0    2       0 32 64  0
3       0  0  0  0    3       0  0  0  0

模板      A 模态              B 模态
0         [3, 2] [4, 8]       [128, 16] [32, 64]
1         [0, 2] [4, 8]       [  0, 16] [ 0, 64]
```

### 按行保存模板

- `dotmod.cpp` 的 `createAndAddTemplate()` 用模板左上角（锚点）与宽高确定 `actual_template_region`，即要取样的区域。随后让每个模态读取该区域的量化字节。输入掩码指定区域内哪些位置参与生成模板，返回的字节再逐行存入 `features`。

```cpp
  RegionXY actual_template_region;
  actual_template_region.x = static_cast<int> (template_anker_x);
  actual_template_region.y = static_cast<int> (template_anker_y);
  actual_template_region.width = static_cast<int> (template_width_);
  actual_template_region.height = static_cast<int> (template_height_);

  // get template data from available modalities
  const std::size_t nr_modalities = modalities.size();
  dotmod_template.modalities.resize (nr_modalities);
  for (std::size_t modality_index = 0; modality_index < nr_modalities; ++modality_index)
  {
    const MaskMap & mask = *(masks[modality_index]);
    const QuantizedMap & data = modalities[modality_index]->computeInvariantQuantizedMap (mask, actual_template_region);

    const std::size_t width = data.getWidth ();
    const std::size_t height = data.getHeight ();

    dotmod_template.modalities[modality_index].features.resize (width*height);

    for (std::size_t row_index = 0; row_index < height; ++row_index)
    {
      for (std::size_t col_index = 0; col_index < width; ++col_index)
      {
        dotmod_template.modalities[modality_index].features[row_index*width + col_index] = data (col_index, row_index);
      }
    }
  }
```

- 用例两次登记都传入锚点 `(0, 0)`。测试模态直接返回预先填好的 2×2 模板图。`width` 取返回图的宽度 2，模板 0 的 A 模态第二行分别写到 `1 * 2 + 0 = 2` 和 `1 * 2 + 1 = 3`，于是 `features` 为 `[3, 2, 4, 8]`[^example]。
- 同一函数把模板追加到 `templates_`，以新元素的下标作为模板编号。两次登记依次得到 0 和 1，检测时用这个编号读取对应的 `features`。

```cpp
  templates_.push_back(dotmod_template);

  return templates_.size () - 1;
```

### 取得量化图和窗口尺寸

- 普通和 RVV 路径都先调用各模态的 `getDominantQuantizedMap()` 取得待匹配的字节图。对本用例而言，就是把 A、B 两整幅图复制到 `maps`。两种实现都做这次复制，后面每次处理小窗口时的取数方式才有差别。

```cpp
  std::vector<QuantizedMap> maps;
  const std::size_t nr_modalities = modalities.size ();

  for (std::size_t modality_index = 0; modality_index < nr_modalities; ++modality_index)
  {
    QuantizedMap &map = modalities[modality_index]->getDominantQuantizedMap ();
    maps.push_back(map);
  }

  const std::size_t width = maps[0].getWidth ();
  const std::size_t height = maps[0].getHeight ();
  const std::size_t nr_templates = templates_.size ();

  const std::size_t nr_template_horizontal_bins = template_width_ / bin_size;
  const std::size_t nr_template_vertical_bins = template_height_ / bin_size;
```

- 首幅图 `maps[0]` 的大小是 4×4 格。构造函数 `DOTMOD(4, 4)` 的两个 4 指换算前的模板宽、高。检测时传入 `bin_size=2`，所以窗口的宽、高都是 `4 / 2 = 2` 格，对应测试模态在登记时给出的 2×2 字节。[^example]。

## 复用响应存储

- `dotmod.cpp` 的 `detectTemplatesStandard()` 将 `responses` 放在两层窗口循环外。以前每到一窗便新建响应向量。现在每次检测按模板数构造一次，进入每一窗时用 `std::fill()` 清零。`detectTemplatesRVV()` 的这一步相同。

```cpp
  std::vector<float> responses (nr_templates, 0.0f);
  for (std::size_t row_index = 0; row_index < (height - nr_template_vertical_bins); ++row_index)
  {
    for (std::size_t col_index = 0; col_index < (width - nr_template_horizontal_bins); ++col_index)
    {
      std::fill (responses.begin (), responses.end (), 0.0f);
```

- 循环先按行、同行从左向右扫描。行列坐标都必须严格小于 `4 - 2 = 2`，所以刚好贴右边、下边的窗口不在扫描范围内，实际顺序为 `(0,0)`、`(1,0)`、`(0,1)`、`(1,1)`。`responses[0]` 和 `responses[1]` 分别累计当前窗口对模板 0 和 1 的命中数。
- 第一窗得 `[7, 5]`。下一窗进入循环时，同一块存储被重置成 `[0, 0]`，这窗只产生 `[1, 0]`。去掉 `std::fill()` 就会得到 `[8, 5]`，两个分数除以窗面积 4 后都会越过阈值 1，导致该窗多报两条检测。

## 复制和直读窗口

### 普通路径构造子图

- `dotmod.cpp` 的 `detectTemplatesStandard()` 先在模态循环中调用 `getSubMap()`，再比较本模态的各份模板。`image_data` 指向子图，`template_data` 指向登记时保存的模板字节。两块数据都是按行紧凑排列的。

```cpp
      for (std::size_t modality_index = 0; modality_index < nr_modalities; ++modality_index)
      {
        const QuantizedMap map = maps[modality_index].getSubMap (col_index, row_index, nr_template_horizontal_bins, nr_template_vertical_bins);

        const unsigned char * image_data = map.getData ();
        for (std::size_t template_index = 0; template_index < nr_templates; ++template_index)
        {
          const unsigned char * template_data = templates_[template_index].modalities[modality_index].features.data();
          for (std::size_t data_index = 0; data_index < (nr_template_horizontal_bins*nr_template_vertical_bins); ++data_index)
          {
            if ((image_data[data_index] & template_data[data_index]) != 0)
              responses[template_index] += 1.0f;
          }
        }
      }
```

- 进入 `QuantizedMap::getSubMap()` 后，调用处的窗口起点已经作为参数 `(x,y)` 传进来。下面循环中的同名 `col_index`、`row_index` 表示窗口内部的列和行。函数将原图的 `(x + col_index,y + row_index)` 拷到新图的 `(col_index,row_index)`。两张图都按 `y*width_+x` 寻址，行距各用自己的宽度。

```cpp
        QuantizedMap subMap(width, height);

        for (std::size_t row_index = 0; row_index < height; ++row_index)
        {
          for (std::size_t col_index = 0; col_index < width; ++col_index)
          {
            //const std::size_t index = (row_index+y)*width_ + (col_index+x);
            //const unsigned char value = data_[index];
            //subMap.data_[row_index*width + col_index] = value;//data_[(row_index+y)*width_ + (col_index+x)];
            subMap (col_index, row_index) = (*this) (col_index + x, row_index + y);
          }
        }

        return subMap;
```

- 取 A 图的 `(1, 1)` 窗口。原图行距为 4，第二行窗口的行首偏移是 `(1 + 1) * 4 + 1 = 9`。拷贝把两段连续的原图数据写成一段紧凑数据。

```text
窗内行        原图偏移和值            子图偏移和值
0            5→8   6→2              0→8   1→2
1            9→4  10→8              2→4   3→8

子图 image_data       [8, 2, 4, 8]
模板 0 template_data  [3, 2, 4, 8]
逐格按位与             [0, 2, 4, 8]
```

- `data_index` 从 0 遍历到 3，三个非零结果各加 `1.0f`，A 模态为模板 0 累计 3 次命中。回看起点 `(0,0)` 的窗口，左上格做 `3 & 3` 得到两个共同位，代码仍只给这个格加一次 `1.0f`。

### RVV 路径取得原图行地址

- `dotmod.cpp` 的 `detectTemplatesRVV()` 从 `maps[modality_index]` 取起始指针和原图行宽。在模板循环中把当前窗口的坐标、尺寸与模板指针交给 `dotmodScoreWindowDirectRVV()`。返回值是一窗一模态对当前模板的整数命中数，转换为 `float` 后加到相应的 `responses` 元素。

```cpp
      for (std::size_t modality_index = 0; modality_index < nr_modalities; ++modality_index)
      {
        const unsigned char * image_data = maps[modality_index].getData ();
        const std::size_t image_width = maps[modality_index].getWidth ();

        for (std::size_t template_index = 0; template_index < nr_templates; ++template_index)
        {
          const unsigned char * template_data = templates_[template_index].modalities[modality_index].features.data();
          responses[template_index] +=
              static_cast<float>(dotmodScoreWindowDirectRVV(image_data,
                                                            image_width,
                                                            col_index,
                                                            row_index,
                                                            nr_template_horizontal_bins,
                                                            nr_template_vertical_bins,
                                                            template_data));
        }
      }
```

- 仍用 A 图的 `(1, 1)` 窗口和模板 0。窗口起点是 $(x,y)$，窗内行号为 $r$，原图行宽为 $L$，模板宽度为 $W$。原图行首的字节偏移是 $(y+r)L+x$，模板行首是 $rW$。代入 `image_width=4`、`window_x=1`、`window_y=1` 和 `window_width=2`，原图两行从偏移 5、9 开始，模板两行从偏移 0、2 开始。各行内部的两字节可用连续加载读出。

### 按通道统计命中

- `dotmod.cpp` 的 `dotmodScoreWindowDirectRVV()` 每次从整数 `score=0` 开始。每行先找到两侧的起始地址。`vl` 是这一段处理的格数，每个向量位置（通道）装一个格的字节。`vle8` 从图与模板各读一段连续字节，`vand` 逐格按位与，`vmsne` 把非零结果记为通过。`vcpop` 统计通过的格数。

```cpp
  std::size_t score = 0;
  for (std::size_t row_index = 0; row_index < window_height; ++row_index) {
    const unsigned char* image_row =
        image_data + (window_y + row_index) * image_width + window_x;
    const unsigned char* template_row = template_data + row_index * window_width;

    std::size_t col_index = 0;
    while (col_index < window_width) {
      const std::size_t vl = __riscv_vsetvl_e8m8(window_width - col_index);
      const vuint8m8_t image_values = __riscv_vle8_v_u8m8(image_row + col_index, vl);
      const vuint8m8_t template_values =
          __riscv_vle8_v_u8m8(template_row + col_index, vl);
      const vuint8m8_t hits = __riscv_vand_vv_u8m8(image_values, template_values, vl);
      const vbool1_t hit_mask = __riscv_vmsne_vx_u8m8_b1(hits, 0, vl);
      score += __riscv_vcpop_m_b1(hit_mask, vl);
      col_index += vl;
    }
  }
  return score;
```

- 这两行各有 2 个字节，`vl=2` 时每行一次读完。表中的每个方括号按通道 0、1 排列。直接读到的原图字节与普通路径子图的同一行一致。

| 窗内行 | 图像字节 | 模板字节 | 按位与 | 非零掩码 | 命中数 |
| --- | --- | --- | --- | --- | ---: |
| 0 | `[8, 2]` | `[3, 2]` | `[0, 2]` | `[0, 1]` | 1 |
| 1 | `[4, 8]` | `[4, 8]` | `[4, 8]` | `[1, 1]` | 2 |

- 两行合计返回 3。调用处把 3 加到模板 0 的响应上，接着处理 B 模态，它在同一窗也贡献 3 次，最终得到 6。
- `vsetvl_e8m8` 接收这一行剩余的字节数，`col_index += vl` 按实际参与的通道数前进。`e8` 每通道占 8 位，`m8` 分组使用 8 个向量寄存器。以工作台默认的 256 位寄存器为例，一段最多处理 `256 × 8 / 8 = 256` 格。PCL 的 `CountsEveryByteOfWideWindow` 用 600 格宽的全匹配窗口验证多段计数和尾段。少算一段就达不到预期分数 1。[宽窗口单项测试](../../../../topic/recognition/dotmod/doc/test-command.md#窗口地址和宽窗口)
- 对一窗一模态，普通路径复制一次紧凑子图供模板 0 和 1 共用。RVV 路径对每份模板直接加载原图对应行，省去窗口子图的构造和复制。

## 阈值和检测输出

- 设 $C_{m,t}(x,y)$ 是模态 $m$ 在窗口 $(x,y)$ 对模板 $t$ 的命中格数，按位与非零的每格贡献 1。窗口宽和高分别为 $W$ 与 $H$。`responses` 为每个模板留一个数。各模态处理完后，`responses[template_index]` 已是该模板的总命中数。将它除以窗口面积 $WH$，得到分数 $R_t(x,y)$。

$$
R_t(x,y)=\frac{\sum_m C_{m,t}(x,y)}{WH}.
$$

- 本例窗口面积为 4，模板 0 在 `(1,1)` 的两个模态各命中 3 格，分数为 $(3+3)/4=1.5$。因此两个模态的累计分数可以超过 1。

```cpp
      const float scaling_factor = 1.0f / static_cast<float>(nr_template_horizontal_bins * nr_template_vertical_bins);
      for (std::size_t template_index = 0; template_index < nr_templates; ++template_index)
      {
        const float response = responses[template_index] * scaling_factor;

        if (response > template_response_threshold)
        {
          DOTMODDetection detection;
          detection.score = response;
          detection.template_id = template_index;
          detection.bin_x = col_index;
          detection.bin_y = row_index;

          detections.push_back (detection);
        }
```

- 每行的方括号依次对应模板 0 和 1。分数严格大于阈值 1 的检测按源码顺序追加。

| 窗口起点 | 模态 A 命中 | 模态 B 命中 | `responses` | 分数 | 追加模板 |
| --- | --- | --- | --- | --- | --- |
| `(0, 0)` | `[4, 3]` | `[3, 2]` | `[7, 5]` | `[1.75, 1.25]` | 0、1 |
| `(1, 0)` | `[1, 0]` | `[0, 0]` | `[1, 0]` | `[0.25, 0]` | — |
| `(0, 1)` | `[0, 0]` | `[0, 0]` | `[0, 0]` | `[0, 0]` | — |
| `(1, 1)` | `[3, 3]` | `[3, 2]` | `[6, 5]` | `[1.5, 1.25]` | 0、1 |

- `bin_x`、`bin_y` 保存窗口在量化图上的起点。模板循环按 `template_index` 递增，`push_back()` 将每条结果加到容器末尾。
- `test/recognition/test_dotmod.cpp` 的 `RequiresResponseAboveThreshold` 单独检查等分边界。单模态全匹配得到分数 1，以 1 为阈值时，预期结果为空。

```cpp
TEST(DOTMOD, RequiresResponseAboveThreshold)
{
  const auto detections = detect(makeImage(), makeTemplate(), 4, 4, 1.0f);

  EXPECT_TRUE(detections.empty());
}
```

### 用测试锁定条数和顺序

- 工作台 `test_detection_order.cpp` 的 `AppendsDetectionsInWindowAndTemplateOrder` 从本节的输入得到预期列表。`detections` 先放入一条已有记录，`expected` 的五条元组依次给出 `(bin_x, bin_y, template_id, score)`[^example]。

```cpp
  const std::vector<pcl::DOTMODDetection> expected{
      {9, 8, 7, 0.25f}, {0, 0, 0, 1.75f}, {0, 0, 1, 1.25f},
      {1, 1, 0, 1.5f}, {1, 1, 1, 1.25f}};
  std::vector<pcl::DOTMODDetection> detections{{9, 8, 7, 0.25f}};
  detector.detectTemplates(modalities, 1.0f, detections, 2);

  ASSERT_EQ(detections.size(), expected.size());
  for (std::size_t i = 0; i < detections.size(); ++i) {
    SCOPED_TRACE(i);
    EXPECT_EQ(detections[i].bin_x, expected[i].bin_x);
    EXPECT_EQ(detections[i].bin_y, expected[i].bin_y);
    EXPECT_EQ(detections[i].template_id, expected[i].template_id);
    EXPECT_EQ(detections[i].score, expected[i].score);
  }
```

- `ASSERT_EQ` 先核对结果总数为 5。漏掉清零时，中间两窗各多报两条，总数会变成 9，测试在此失败。
- 条数通过后，逐下标比较已有记录和四条新增检测。调换同一窗的模板顺序时，模板编号断言会在首个错位下标失败。窗口面积为 4，示例中的分数均可由 `float` 精确表示，测试因此直接比较分数。

## 输入边界

- [取得量化图和窗口尺寸](#取得量化图和窗口尺寸)中的 `maps[0]` 要求至少有一个有效模态。`bin_size` 和换算出的窗宽高须为正。参与计分的各模态图须覆盖被扫描的窗口，每个模板的量化字节须与窗口格数及布局一致。
- [复用响应存储](#复用响应存储)中的循环使用 `std::size_t` 的尺寸差作为上界。在图像两维都足以容纳窗口时，图与窗等宽或等高会让扫描数为零。图像某一维小于窗口时，对应的尺寸差会下溢，普通路径已观察到越界读。
- [普通路径构造子图](#普通路径构造子图)中的 `+= 1.0f` 每次对 `float` 加 1。[RVV 路径取得原图行地址](#rvv-路径取得原图行地址)中的 `static_cast<float>` 在一窗一模态的整数计数结束后才转换。累计值超过 `2^24` 时，逐次加 1 可能发生舍入，两条实现的分数可能分歧。报告中的 24×16 格窗口和两个模态每模板每窗最多累计 768 次命中。[实测适用范围](report.md#讨论与适用范围)

## 从调用到计时

- 工作台编译候选补丁生成的 `dotmod.cpp`，并与选定 PCL 的两份支撑源码一起链接进测试或性能程序。沿最终程序的调用指令可找到公开入口和实际实现。[候选补丁](../../../../topic/recognition/dotmod/patch/README.md) · [性能程序检查](../../../../topic/recognition/dotmod/doc/run-command.md#检查性能程序)
- 反汇编里的 `vle8.v`、`vand.vv`、`vmsne.vi` 和 `vcpop.m` 分别对应显式路径中的加载、按位与、非零比较和掩码计数。普通侧的子图复制也能看到编译器生成的 `vle8.v` 和 `vse8.v`。
- 工作台 `bench_dotmod_detect_templates.cpp` 的 `Fixture::detect()` 每次先清空输出，再调用同一个公开入口。`clear()` 会保留容器容量，因此计时调用可以沿用首轮检测形成的输出容量[^bench]。

```cpp
  void
  detect()
  {
    detections.clear();
    detector_.detectTemplates(modalities_, threshold, detections, 1);
  }
```

- 同文件的 `measure()` 先构造含合成图和模板的 `Fixture`，执行一次检测并核对结果，然后做预热。前后的 `fixture.check()` 比较完整有序输出。计时器重复运行 `invoke`[^bench]。

```cpp
  Fixture fixture(width, height, tw, th);
  const auto invoke = [&] { fixture.detect(); };
  // 两侧都先检查，并复用首轮形成的输出容量。后续清空和完整检测纳入计时。
  invoke();
  fixture.check();
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  fixture.check();
```

- 工作台 `util/lib/cpp/perf/timer.hpp` 的 `HardwareTimer::elapsed_ns()` 在迭代前后各读一次单调时钟。每次迭代覆盖清空输出和完整检测，包括整图复制、窗口评分、阈值判断及追加。合成图生成、模板登记和输出核对在计时外[^timer]。

```cpp
    const auto start = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < iterations; ++i)
      operation();
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
```

- 两种测量都使用响应存储复用。配对差异对应由普通子图构造及逐格累加切换到 RVV 按行直读及掩码计数后，整次检测调用的耗时变化。[成果报告](report.md)

## 一行需要几批

### 先算有效窗宽

前例中模板宽 4 像素，`bin_size=2` 表示每格边长为 2 像素，评分循环只读两格。一般地，模板的有效宽度是 `template_width_ / bin_size` 的整数商，模板特征图也必须按这个宽度排布。改变图宽会改变扫描起点数和原图的行跨度，但不会直接改变一次评分请求的格数。

每格占一个字节。向量寄存器位宽（VLEN）为 256 位时，一个寄存器最多容纳 32 个字节。向量分组倍数（LMUL）决定了一个操作数可以使用多少个寄存器。例如 m4 使用四个寄存器，一批最多容纳 128 个字节。这个容量上限称为 VLMAX。实际批长 `vl` 由设置向量长度的指令返回，循环只前进 `vl` 格。

| 字节分组 | 每批最多处理的格数 | 比较得到的掩码类型 | 24 格的批数 | 257 格的实测分批 |
| --- | ---: | --- | ---: | --- |
| m1 | 32 | `vbool8_t` | 1 | 8 批 32 格，末批 1 格 |
| m2 | 64 | `vbool4_t` | 1 | 4 批 64 格，末批 1 格 |
| m4 | 128 | `vbool2_t` | 1 | 128 + 128 + 1 |
| m8 | 256 | `vbool1_t` | 1 | 256 + 1 |

宽 48 像素的模板在 `bin_size=2` 时请求 24 格，四种分组都只做一次评分循环。换成 `bin_size=1` 并提供对应的 48 格特征，m1 就要分两批。按照 [RVV 的 vl 约束](https://docs.riscv.org/reference/isa/unpriv/v-st-ext.html)，48 格在 m1 的容量与两倍容量之间，第一批可处理 24 至 32 格。32+16 和 24+24 都合法。上表最后一列来自[这块板上的探针记录](../../../../topic/recognition/dotmod/perf/data/lmul/manifest.json)，不能把具体拆分写死在循环里。

### 从 m8 换到 m1 改了什么

[直接评分的默认实现](#rvv-路径取得原图行地址)使用 m8。[m1 分组增量](../../../../topic/recognition/dotmod/patch/lmul/m1.patch)把同一段计算换成下面的形式。

```cpp
      const std::size_t vl = __riscv_vsetvl_e8m1(window_width - col_index);
      const vuint8m1_t image_values = __riscv_vle8_v_u8m1(image_row + col_index, vl);
      const vuint8m1_t template_values =
          __riscv_vle8_v_u8m1(template_row + col_index, vl);
      const vuint8m1_t hits = __riscv_vand_vv_u8m1(image_values, template_values, vl);
      const vbool8_t hit_mask = __riscv_vmsne_vx_u8m1_b8(hits, 0, vl);
      score += __riscv_vcpop_m_b8(hit_mask, vl);
      col_index += vl;
```

两次载入和按位与都使用 m1。比较指令给每个有效格生成一个真假值，随之改用匹配的 `vbool8_t`。计数指令再把这些真假值累加到同一个 `score`。地址计算、分母和阈值都不变。分组选项只改变这里的实现，Eigen 的默认分组不选择这个循环。

[末格测试](../../../../topic/recognition/dotmod/doc/test-command.md#跨批末格)在 33×2 格窗口的第二行最后一格放入 5 与 5。非零判断只应贡献一次命中，分数为 1/66。若漏掉第二批，阈值取零也没有检测。若把字节 5 中的两个置位分别计分，分数会错误地超过 1/66。

### 257 格怎样累计六次命中

要同时检查图像行跨度、不同分组的跨批累加和非零起点，可以看 [AccumulatesAcrossBatchesAtOffset 用例](../../../../topic/recognition/dotmod/test/src/case/test_detection_order.cpp)。图像宽 259 格、高 4 格，模板宽 257 格、高 2 格。按程序严格小于尺寸差的循环条件，起点的横纵坐标各取 0 或 1。下面只列非零格，列号从零开始。

```text
模板第 0 行列号       0   32   64   128   255
图像第 1 行列号       1   33   65   129   256
两者对应字节          1    2    4     8    16

模板第 1 行列号     256
图像第 2 行列号     257
两者对应字节       0x60
```

起点 (1,1) 把两行的非零格全部对齐。第一行的五个字节各有不同的方向位。第二行的 0x60 同时有两个置位，仍只加一分。其他三个起点没有重合的方向位。总分为 6 乘以单精度倒数 1/514，阈值取零时仅输出模板 0 在 (1,1) 的一条检测。

按上表的 m4 分批，第一行第 0 至 127 列命中 3 次，第 128 至 255 列命中 2 次，末列没有命中。第二行直到最后一批才命中 1 次。m8 首批包下第一行的 5 次命中，第二行末批再加 1。两种分组都要从图像地址偏移 `2 × 259 + 1` 和模板偏移 257 开始读第二行，不能混用两种行跨度。

现在把模板的像素尺寸从 257×2 加倍到 514×4，并把 `bin_size` 从 1 改成 2。测试提供同一份量化数据，有效窗口仍是 257×2，答案必须不变。[按分组复跑该用例](../../../../topic/recognition/dotmod/doc/test-command.md#非零起点与不同格宽)。

### 怎样判断哪组值得采用

正确性用例只检查答案。[性能输入](../../../../topic/recognition/dotmod/perf/src/bench_dotmod_detect_templates.cpp)沿两个方向每 8 格重复。参考程序只合并同余起点，窗口内仍逐格检查。离线复算则按余数计数，另用 33×11 格窗口逐格交叉验证，避免漏掉不足 8 格的边。相同输出有时来自不同窗宽，因此还须核对输入形状、最终 ELF 的分组指令和同一程序在计时区间外的 `--probe` 结果。

24 格时四组的 `vl` 都是 24，测得 m1 最快。257 格时 m4 比 m8 多走一批却更快。实际选择要同时看每批成本和批次数。查[分组报告](report.md#直接评分的寄存器分组)可以区分完整检测时间与单行诊断，查[暂缓记录](deferred/window-selection.md)可以判断何时值得重新选择默认值。

## 参考资料

[^build]: [主题 Makefile 的 PCL 源文件、编译模式与宏开关](../../../../topic/recognition/dotmod/Makefile)

[^example]: [多模态窗口的输入和逐项断言](../../../../topic/recognition/dotmod/test/src/case/test_detection_order.cpp)

[^bench]: [周期图输入、检测校验和计时](../../../../topic/recognition/dotmod/perf/src/bench_dotmod_detect_templates.cpp)

[^timer]: [板卡计时器的区间与环境检查](../../../../util/lib/cpp/perf/timer.hpp)
