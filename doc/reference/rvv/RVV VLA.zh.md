# RVV 向量长度无关循环

- AVX 的 `_mm256_add_ps` 固定处理 8 个 `float`。若元素数 `n` 不是 8 的倍数，整块循环之后用标量循环或掩码处理 `n % 8` 个元素。例如 19 个元素分成两个 8 元素块和一个 3 元素尾段。
- RVV 的向量长度无关（VLA）写法每轮用剩余元素数请求向量长度，将实际返回的 `vl` 传给本轮访存和运算，再按同一个 `vl` 推进输入位置。向量寄存器位宽（VLEN）可以随硬件变化。

## 选择本轮长度

- `AVL` 是这轮请求处理的元素数，`VLMAX = LMUL × VLEN / SEW` 是当前寄存器组倍率 `LMUL` 和元素位宽 `SEW` 支持的最大元素数。内建函数 `__riscv_vsetvl_e32m2(remaining)` 使用 `SEW=32`、`LMUL=2` 请求长度[^vl-rules]。
- 当 `AVL <= VLMAX` 时，实际长度等于 `AVL`。当 `AVL >= 2 * VLMAX` 时，实际长度等于 `VLMAX`。两者之间允许返回 `ceil(AVL / 2)` 至 `VLMAX`[^vl-rules]。
- 例如 `VLMAX = 8` 时，尚有 9 个元素，硬件可以先返回 6。该轮处理索引 0 至 5，下一轮以剩余 3 为请求，处理索引 6 至 8。

## 从实际调用看推进

- 工作台的 `StridedThreeFieldLoadReadsEveryLane` 用例向同一组三字段加载传递基址和 `vl`。以下是实际循环开头[^strided-load-source]。

```cpp
  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    vfloat32m2_t vx, vy, vz;
    pcl::rvv_load::strided_load3_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
        base + i * sizeof(pcl::PointXYZI), vl, vx, vy, vz);
```

- 断言用 `i + lane` 取输入点，只比较 `lane < vl` 的元素。最后执行 `i += vl`，下一轮从尚未读取的第一个点继续[^strided-load-source]。
- 工作台的构建选项另有目标位宽及 Eigen 设置。运行同一主题时，按实际配置检查仿真器或板卡支持的位宽[^target-config]。
- 想观察当前主题的加载判定时，[运行三字段跨步加载测试](../../../topic/common/rvv-point-kernel/doc/run-command.md#运行单项测试)。跨轮保留累加器时，另查[尾部策略](Tail-Agnostic-Tail-Undisturbed.zh.md)。

## 参考资料

[^vl-rules]: [RVV 1.0 规范 6.3，设置 vl 的约束](https://github.com/riscvarchive/riscv-v-spec/blob/v1.0/v-spec.adoc#63-constraints-on-setting-vl)
[^strided-load-source]: [三字段跨步加载的循环与逐通道断言](../../../topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp)
[^target-config]: [当前主题的指令集、位宽与 QEMU 参数](../../config/topic-build.md)
