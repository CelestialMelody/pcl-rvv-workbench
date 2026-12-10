// 用两份量化图与两份模板验证计分、窗口间清零及追加顺序。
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
