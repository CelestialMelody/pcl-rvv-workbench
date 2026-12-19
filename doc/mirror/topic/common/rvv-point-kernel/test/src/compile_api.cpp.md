# 字段约束与接口编译检查

**字段检查**

- `compiler-auto-vec`（关闭显式 RVV）和 `rvv`（启用显式 RVV）都编译同一份文件[^topic-make]。
- 19 条 `static_assert` 检查字段注册、单精度类型及点布局条件[^source]。
- `PackedKernelPoint` 的 XYZ 均为注册的单精度数，但首坐标偏移为 1 字节。

```cpp
static_assert(pcl::rvv::XYZFields<PackedKernelPoint>::allF32);
static_assert(pcl::rvv::XYZFields<PackedKernelPoint>::consecutiveF32);
static_assert(!pcl::rvv::XYZFields<PackedKernelPoint>::alignedF32);
static_assert(!pcl::rvv::XYZMembers<PackedKernelPoint>::alignedF32);
```

- 下列断言分别检查 `PointXYZ` 的注册字段、`PointXYZI` 的直接成员和 `PointXY` 缺少的 z 字段[^source]。

```cpp
static_assert(pcl::rvv::XYZFields<pcl::PointXYZ>::allF32,
              "PointXYZ registers single-float x/y/z");
static_assert(pcl::rvv::XYZMembers<pcl::PointXYZI>::alignedF32,
              "PointXYZI has standard layout and float x/y/z members");
static_assert(!pcl::rvv::XYZFields<pcl::PointXY>::allF32,
              "PointXY has no z field");
```

**接口检查**

- 启用显式 RVV 时，`instantiate_all_field_tag_apis` 还以具体点类型和字段标签触发单字段跨步、索引读写接口实例化。两个相邻的加载、存储函数检查多字段、连续、掩码等接口的具体调用签名[^source]。
- `instantiate_all_load_apis` 分别实例化三字段跨步加载的 `m1` 和 `m2` 接口。传给前者的批长由 `__riscv_vsetvl_e32m1` 取得。
- 在工作台根目录构建。编译检查通过后，可[按行为选择运行用例](../../../../../../../topic/common/rvv-point-kernel/doc/test-command.md#按行为选择)核对实际字段值[^tutorial]。

```bash
make build TOPIC=common/rvv-point-kernel
```

## 参考资料

[^source]: [静态断言和实例化覆盖](../../../../../../../topic/common/rvv-point-kernel/test/src/compile_api.cpp)
[^topic-make]: [两种模式的编译源集合](../../../../../../../topic/common/rvv-point-kernel/Makefile)
[^tutorial]: [运行范围与编译合同](../../../../../../topic/common/rvv-point-kernel/tutorial.md#运行范围与编译合同)
