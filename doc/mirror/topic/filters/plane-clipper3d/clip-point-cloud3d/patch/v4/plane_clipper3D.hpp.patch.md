# 普通实现独立及公开入口分发

在已有按布局读取的整云向量循环基础上增加显式索引加载内核，并将普通裁剪主体集中为 `clipPointCloud3DStandard`。[实现补丁](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v4/plane_clipper3D.hpp.patch)

公开入口先按编译期类型和运行期动态类型检查是否可使用 RVV，再由 `indices.empty()` 选择整云助手和显式索引助手。显式列表至少有 64 项时才尝试索引加载。两个 RVV 助手成功时直接返回，普通回退统一执行以下调用。

```cpp
clipPointCloud3DStandard (cloud_in, clipped, indices);
```

普通成员内部保留整云顺序遍历，非空且不别名的列表使用原范围遍历，输入输出别名的列表保存原始长度后逐项复制点号再追加。普通成员对每项调用虚函数 `clipPoint3D`。RVV 构建和取消 RVV 宏的普通构建均读取同一候选头。[复跑](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#显式索引子集)

## 子集原点号的保序压紧

```cpp
const vint32m2_t source = __riscv_vle32_v_i32m2 (source_indices + i, vl);
const vuint32m2_t offsets = pcl::rvv_load::byte_offsets_u32m2<PointT> (
    __riscv_vreinterpret_v_i32m2_u32m2 (source), vl);
```

以 16 字节 PointXYZ 和索引 `{64,2,1,64}` 为例，记录偏移分别是 1024、32、16、1024 字节。公共 `indexed_load3_f32m2` 按 XYZ 间距选择分段或逐字段加载。每批用保留掩码紧凑写回 `source` 中的原点号，保存顺序和重复项。索引助手在扩容前检查别名、原云字节偏移上限和最坏输出长度。
