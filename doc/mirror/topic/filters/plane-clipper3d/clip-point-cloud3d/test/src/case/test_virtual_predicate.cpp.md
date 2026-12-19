# 派生类逐点谓词

`UsesDerivedPredicateOnOrdinaryPath` 经 `Clipper3D` 引用调用派生对象继承的整云函数。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_virtual_predicate.cpp)

## 可观察的动态分流

```cpp
bool clipPoint3D(const pcl::PointXYZ& point) const override { return point.y > 0; }
```

- 点 3 仅满足平面，点 4 仅满足派生类的 `y > 0`。长显式子集按 `{4, 3, 4}` 重复 43 次，输出前缀之后应追加 86 个点号 4。
- 未检查派生类型时，RVV 整云调用按基类平面保留点 3，子集保留点 4。按派生类判据回退后，整云和子集均保留点 4。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#子集点布局和虚函数)
