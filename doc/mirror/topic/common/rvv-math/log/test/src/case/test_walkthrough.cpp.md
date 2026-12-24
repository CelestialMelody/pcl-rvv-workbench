# 核对 17 项自然对数算例

[测试源码](../../../../../../../../../topic/common/rvv-math/log/test/src/case/test_walkthrough.cpp) · [单项运行命令](../../../../../../../../../topic/common/rvv-math/log/doc/test-command.md) · [按位置跟算](../../../../../../../../topic/common/rvv-math/log/tutorial.md)

`Logarithm.Walkthrough` 把 0.75 和 3 放在同一批。两者都用 0.75 作为尾数，指数却分别为 0 和 2。若实现忘了加回指数，这两项就会错误地相等。第 16 号元素单独取 2，防止漏写尾项时恰好读到期望的零。

```cpp
y.fill(-73.f);
operation(method)(x.data(), y.data(), x.size());
```

每次调用前都填入不可能是这列答案的 −73。`expected` 存放对输入精确取自然对数后按最近偶数舍入的单精度位模式。例中 1 和它的前驱要求完全匹配，其他非零样本允许相邻一步，随后再单独固定拆链实现的两项实际输出。

```cpp
EXPECT_EQ(bits(y[0]), 0xbe934b10u);
EXPECT_EQ(bits(y[3]), 0x3f8c9f54u);
```

第一项与数学参考 `0xbe934b11` 相邻，第二项与数学参考相同。若改了系数或求值顺序，先定位变化发生在多项式还是指数还原，再决定是否更新这组回归值。历史七次对照还应暴露 1 的前驱错号。两模式各单独运行时都应通过一项。
