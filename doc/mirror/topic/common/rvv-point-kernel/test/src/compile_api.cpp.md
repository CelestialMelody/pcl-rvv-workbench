# 字段约束与接口编译检查

**字段检查**

- `compiler-auto-vec`（关闭显式 RVV）和 `rvv`（启用显式 RVV）都编译同一份文件。12 条 `static_assert` 检查已注册的字段、单精度类型及点布局条件。例如 `PointXYZ` 提供 x、y、z，`PointXY` 缺少 z[^source]<sup>,</sup>[^topic-make]。
- 下面三条断言分别检查三种点类型。字段注册或判断条件变化时，编译器会在相应的断言位置报错[^source]。

```cpp
static_assert(pcl::rvv::RVVXYZFloatLayout<pcl::PointXYZ>::value,
              "PointXYZ registers single-float x/y/z");
static_assert(pcl::rvv::kRVVXYZPointCompatible<pcl::PointXYZI>,
              "PointXYZI also registers single-float x/y/z");
static_assert(!pcl::rvv::RVVXYZFloatLayout<pcl::PointXY>::value,
              "PointXY has no z field");
```

**接口检查**

- 启用显式 RVV 时，`instantiate_all_field_tag_apis` 还以具体点类型和字段标签触发单字段跨步、索引读写接口实例化。两个相邻的加载、存储函数检查多字段、连续、掩码等接口的具体调用签名[^source]。
- 在工作台根目录构建。编译检查通过后，可[按行为选择运行用例](../../../../../../../topic/common/rvv-point-kernel/doc/test-command.md#按行为选择)核对实际字段值[^tutorial]。

```bash
make build TOPIC=common/rvv-point-kernel
```

## 参考资料

[^source]: [静态断言和实例化覆盖](../../../../../../../topic/common/rvv-point-kernel/test/src/compile_api.cpp)
[^topic-make]: [两种模式的编译源集合](../../../../../../../topic/common/rvv-point-kernel/Makefile)
[^tutorial]: [运行范围与编译合同](../../../../../../topic/common/rvv-point-kernel/tutorial.md#运行范围与编译合同)
