# 紧凑点型的空云实例化

`PackedPoint` 构造两种首坐标偏移为 1 的点型。

```cpp
static_assert(sizeof(PackedPoint<1>) == 17);
static_assert(sizeof(PackedPoint<4>) == 20);
```

两种步长分别覆盖记录本身未对齐和记录对齐但字段错位。两次调用都传入空云并检查输出为空。编译器仍须实例化公开重载，错误地实例化 RVV 读写时会触发偏移断言。空云避免在普通路径中解引用未对齐的浮点指针。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/layout/test_packed_point.cpp) · [核对方法](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
