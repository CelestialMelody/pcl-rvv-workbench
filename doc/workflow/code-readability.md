# 源库代码组织与排版

在已有库中新增或迁移实现时，先沿用目标文件的接口和代码习惯，再用提前退出、短分流和空行把执行顺序写清楚。

## 先看原库

- 查目标库的贡献说明、格式化配置和相邻实现。文件后缀、命名、包含顺序、缩进、括号和大括号按原库规则或同模块惯例处理。PCL 使用两空格缩进，模板实现通常放在 `.hpp` 中。[^pcl]。
- 让同一文件内相同结构保持一致。格式调整以本次改动为范围。若需要统一整文件的旧格式，把它作为独立的差异，便于审阅行为变更。
- 优先沿用已有数据表示、返回约定和错误处理。例如已有计数路径用 `std::optional<std::size_t>` 表示是否执行了 RVV 计数，`0` 也是有效结果。

## 在原入口分流

- 保留公开函数的签名及处理顺序。在原入口按已有平台优先级选择普通实现和 SIMD 实现，让调用方继续走同一接口。
- 原库已有 `Standard` 成员时复用它。原普通循环位于公开函数中时，可以沿用原来的位置。PCL 的法线平面计数在 RVV 构建下采用下列分流，选点则在向量路径处理不了整次调用时继续执行入口中的普通循环。[计数分流](../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#在公开入口分流) · [选点分流](../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#进入向量循环)

```cpp
if (const auto count = countWithinDistanceRVV (model_coefficients, threshold))
  return *count;

return countWithinDistanceStandard (model_coefficients, threshold);
```

## 把运行时拒绝条件写在前面

- 在解引用、窄化或写回之前处理不满足条件的输入。若这个分支会直接 `return`，后面的正常代码放在同一缩进层。循环中也可在完成本轮必要的状态更新后用 `continue` 跳过不处理的项。[^early-exit]。
- 一组条件描述同一种失败时可以合并。若条件有不同退路，分别检查并返回对应结果。已有的类型、参数和业务检查按各自职责放置。
- 把编译期约束和运行时检查分开。对于布局不符合的模板实例，依赖字段偏移的代码要留在可被丢弃的分支里，或者由短的 `if constexpr` 分支调用仅在匹配类型上实例化的函数。单独写一条 `if constexpr` 后提前返回，后续独立语句仍会参与实例化。[^constexpr]。
- 法线平面的两个 RVV 成员先在短分支中选择可用布局。通过后，实际计算函数在开头检查本次参数，再平铺取数、计算和写回。点型检查由编译器求值，运行时检查仍在进入向量循环前完成。

## 用空行划分步骤

- 把同一项检查及其退出语句、一个计算及其紧接着的使用放在一起。检查完后留一个空行，再准备正常路径的变量。
- 较长的循环按读者需要区分取数、计算和输出。段落之间留一个空行，简短且连贯的表达式可以相邻。注释紧靠它解释的代码，`if` 与 `else` 遵循源文件的连续排版。[^whitespace]。
- 在首次需要的位置声明变量。让同一个量的取得、变换和使用尽量靠近，减少阅读时要记住的变量和条件。
- 让注释解释为什么给出某个限制、选用某种指令或保留某个分支。条件与返回值已经表达的动作让代码自己说明。

## 复查行为与热点

- 改写前后逐条核对输入检查顺序、回退路径、空结果、别名、末段和返回值。对模板分流，同时验证能进入向量路径和必须使用普通路径的类型。
- 热点代码即使算式相同，编译器也可能改变内联、寄存器分配或指令布局。检查最终二进制的热点，用同输入、同编译选项、同板配对采样判断耗时。[补丁来源与复跑](pcl-patch.md)

[^pcl]: [PCL C++ Programming Style Guide](https://pcl.readthedocs.io/projects/advanced/en/latest/pcl_style_guide.html)
[^early-exit]: [LLVM Coding Standards · Use Early Exits and continue to Simplify Code](https://llvm.org/docs/CodingStandards.html#use-early-exits-and-continue-to-simplify-code)
[^constexpr]: [C++ 草案 · The if statement](https://eel.is/c++draft/stmt.if#2)
[^whitespace]: [Google C++ Style Guide · Vertical Whitespace](https://google.github.io/styleguide/cppguide.html#Vertical_Whitespace)
