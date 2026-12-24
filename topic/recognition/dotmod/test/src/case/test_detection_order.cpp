// 验证多模态计分、窗口清零和追加顺序，以及宽窗口内的跨批命中。
// 从工作台根运行 make verify TOPIC=recognition/dotmod TEST_FILTER=DOTMOD.AppendsDetectionsInWindowAndTemplateOrder。
#include <pcl/recognition/dotmod.h>
#include <pcl/test/gtest.h>

#include <algorithm>
#include <initializer_list>
#include <vector>

namespace {

class FixedModality final : public pcl::DOTModality {
public:
  explicit FixedModality(std::initializer_list<unsigned char> image) : image_(4, 4), template_(2, 2)
  {
    std::copy(image.begin(), image.end(), image_.getData());
  }

  void
  setTemplate(std::initializer_list<unsigned char> values)
  {
    std::copy(values.begin(), values.end(), template_.getData());
  }

  pcl::QuantizedMap&
  getDominantQuantizedMap() override
  {
    return image_;
  }

  pcl::QuantizedMap
  computeInvariantQuantizedMap(const pcl::MaskMap&, const pcl::RegionXY&) override
  {
    return template_;
  }

private:
  pcl::QuantizedMap image_;
  pcl::QuantizedMap template_;
};

// 模板高两格。图像比模板多出的行列数决定每个轴的待测起点数。
class TwoRowModality final : public pcl::DOTModality {
public:
  TwoRowModality(std::size_t width, std::size_t margin)
  : image(width + margin, 2 + margin), pattern(width, 2)
  {
    std::fill_n(image.getData(), (width + margin) * (2 + margin), 0);
    std::fill_n(pattern.getData(), width * 2, 0);
  }

  pcl::QuantizedMap&
  getDominantQuantizedMap() override
  {
    return image;
  }

  pcl::QuantizedMap
  computeInvariantQuantizedMap(const pcl::MaskMap&, const pcl::RegionXY&) override
  {
    return pattern;
  }

  pcl::QuantizedMap image, pattern;
};

} // namespace

TEST(DOTMOD, AppendsDetectionsInWindowAndTemplateOrder)
{
  FixedModality a({3, 2, 0, 0,
                   4, 8, 2, 0,
                   0, 4, 8, 0,
                   0, 0, 0, 0});
  FixedModality b({0, 16, 0, 0,
                   32, 64, 16, 0,
                   0, 32, 64, 0,
                   0, 0, 0, 0});
  const std::vector<pcl::DOTModality*> modalities{&a, &b};
  pcl::MaskMap mask(4, 4);
  const std::vector<pcl::MaskMap*> masks{&mask, &mask};
  pcl::RegionXY region;
  region.width = region.height = 4;

  pcl::DOTMOD detector(4, 4);
  a.setTemplate({3, 2, 4, 8});
  b.setTemplate({128, 16, 32, 64});
  ASSERT_EQ(detector.createAndAddTemplate(modalities, masks, 0, 0, region), 0u);
  a.setTemplate({0, 2, 4, 8});
  b.setTemplate({0, 16, 0, 64});
  ASSERT_EQ(detector.createAndAddTemplate(modalities, masks, 0, 0, region), 1u);

  // 每个窗有四格。两模态的命中数相加，仍除以四。
  // (0,0) 得到 7/4 和 5/4，中间两窗低于阈值，(1,1) 得到 6/4 和 5/4。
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
}

// 只在第二行末格命中。33 格时 m1 必须继续处理第二批。
TEST(DOTMOD, LastColumnAndStrictThreshold)
{
  for (const auto w : {31u, 32u, 33u, 63u, 64u, 65u, 127u, 128u, 129u, 255u, 256u, 257u}) {
    SCOPED_TRACE(w);
    TwoRowModality tail(w, 1);
    std::fill_n(tail.image.getData(), (w + 1) * 3, 2);
    std::fill_n(tail.pattern.getData(), w * 2, 1);
    tail.image(w - 1, 1) = tail.pattern(w - 1, 1) = 5;
    pcl::DOTMOD detector(w, 2);
    pcl::MaskMap mask(w + 1, 3);
    pcl::RegionXY region{};
    region.width = w;
    region.height = 2;
    ASSERT_EQ(detector.createAndAddTemplate({&tail}, {&mask}, 0, 0, region), 0u);
    const float score = 1.0f / (2 * w);
    std::vector<pcl::DOTMODDetection> out;
    detector.detectTemplates({&tail}, score, out, 1);
    ASSERT_TRUE(out.empty());
    detector.detectTemplates({&tail}, 0.f, out, 1);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_EQ(out[0].bin_x, 0u);
    EXPECT_EQ(out[0].bin_y, 0u);
    EXPECT_EQ(out[0].template_id, 0u);
    EXPECT_EQ(out[0].score, score);
  }
}

// 在同一张非周期量化图上改变像素分辨率，实际评分始终为 257×2 格。
TEST(DOTMOD, AccumulatesAcrossBatchesAtOffset)
{
  constexpr std::size_t width = 257;
  TwoRowModality map(width, 2);
  unsigned char bit = 1;
  for (const auto col : {0u, 32u, 64u, 128u, 255u}) {
    map.image(col + 1, 1) = map.pattern(col, 0) = bit;
    bit <<= 1;
  }
  // 第二行最后一格共享两个方向，仍只加一分。
  map.image(257, 2) = map.pattern(256, 1) = 0x60;
  const float expected_score = 6.f * (1.f / (width * 2));

  for (const auto bin_size : {1u, 2u}) {
    SCOPED_TRACE(bin_size);
    pcl::RegionXY region{};
    region.width = width * bin_size;
    region.height = 2 * bin_size;
    pcl::DOTMOD detector(region.width, region.height);
    pcl::MaskMap mask((width + 2) * bin_size, 4 * bin_size);
    ASSERT_EQ(detector.createAndAddTemplate({&map}, {&mask}, 0, 0, region), 0u);

    std::vector<pcl::DOTMODDetection> out;
    detector.detectTemplates({&map}, 0.f, out, bin_size);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_EQ(out[0].bin_x, 1u);
    EXPECT_EQ(out[0].bin_y, 1u);
    EXPECT_EQ(out[0].template_id, 0u);
    EXPECT_EQ(out[0].score, expected_score);
  }
}
