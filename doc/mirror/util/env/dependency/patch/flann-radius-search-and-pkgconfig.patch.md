# FLANN 半径接口与包配置补丁

- `build_flann.sh` 在 CMake 配置前，将补丁应用到 `<build-dir>/source/`。副本中修改半径查询的 C++ 虚函数和 `flann.pc` 的依赖参数[^entry]<sup>,</sup>[^patch]。

## 半径查询

- `NNIndex` 的虚函数用 `float` 表示半径，原 `AutotunedIndex` 的参数为 `DistanceType`。当距离类型是 `double` 时，签名不匹配，经基类调用会进入通用路径，再调用该自动调参索引未实现的 `findNeighbors`。此时启用断言的程序会触发断言，关闭断言后可能找不到邻居[^upstream-virtual]<sup>,</sup>[^radius-source]<sup>,</sup>[^patch]。
- 补丁在 `src/cpp/flann/algorithms/autotuned_index.h` 将 `Matrix<size_t>` 和 `vector<size_t>` 对应的两个重载改为 `float` 半径，并让编译器检查 `override`。下面是矩阵重载的变更[^patch]。

```diff
     int radiusSearch(const Matrix<ElementType>& queries,
             Matrix<size_t>& indices,
             Matrix<DistanceType>& dists,
-            DistanceType radius,
-            const SearchParams& params) const
+            float radius,
+            const SearchParams& params) const override
```

- 结果距离继续用 `DistanceType`。`using BaseClass::radiusSearch` 让基类的 `int` 下标重载保持可见，其包装函数会调用更新后的虚接口[^target]<sup>,</sup>[^patch]。

## pkg-config 参数

- FLANN 公共头包含 LZ4。补丁在 `cmake/CMakeLists.txt` 生成 `flann.pc` 前导出 `liblz4`，并将 CMake 列表分隔符转为空格[^patch]<sup>,</sup>[^missing-requires]。

```diff
+# 公共头包含 LZ4，pkg-config 消费者也需要其头文件与链接参数。
+list(APPEND PKG_EXTERNAL_DEPS liblz4)
+string(REPLACE ";" " " PKG_EXTERNAL_DEPS "${PKG_EXTERNAL_DEPS}")
+# pkg-config 需要空格分隔的标志，不能直接输出 CMake 列表分号。
+string(REPLACE ";" " " LZ4_STATIC_LDFLAGS "${LZ4_STATIC_LDFLAGS}")
```

- `Requires: liblz4` 让使用 `flann.pc` 的消费者可以取得 LZ4 的编译和链接参数。`LZ4_STATIC_LDFLAGS` 转换后以独立参数输出 `-L` 和 `-l`，解决上游报告的列表分号问题[^patch]<sup>,</sup>[^stray-semicolon]<sup>,</sup>[^escaped-semicolon]。

## 源码与验收

- 适用源码为 `f9caaf609d8b8cb2b7104a85cf59eb92c275a25d`，Git 描述为 `1.9.2-21-gf9caaf6`。较早的 `1.9.2` 标签下，先核对基类半径接口是否包含对应的 `virtual` 声明[^target]<sup>,</sup>[^upstream-virtual]。
- 入口用 `--batch --forward --fuzz=0 -p1` 检查并应用补丁。上下文空白属于匹配条件，版本不符时检查保留的源码副本[^entry]。
- 从工作台根目录用 `FLANN_SOURCE_DIR` 指定待检查的原始源码目录。下面的命令只检查补丁上下文。

```bash
patch --dry-run --batch --forward --fuzz=0 -p1 \
  -d "$FLANN_SOURCE_DIR" \
  -i "$PWD/util/env/dependency/patch/flann-radius-search-and-pkgconfig.patch"
```

- [重新构建、安装并验收](../../../../../env/dependency/flann.md#检查安装与运行)时，分别检查 `float` 和 `double`、矩阵和向量结果容器、`size_t` 和 `int` 下标、共享库 C 接口以及包参数。下游模板调用程序使用新头文件重编，并核对实际加载的库[^target]<sup>,</sup>[^install-guide]。

## 上游记录

- 上游 PR #481 讨论 `flann.pc` 缺失 LZ4 导出，并通过移除模板的重复链接参数处理该依赖。当前补丁保留模板，在生成前转换变量[^missing-requires]<sup>,</sup>[^patch]。
- 上游 issue #219 讨论自动调参索引的搜索数量。这里的签名变更由基类和派生类的虚函数匹配关系决定[^query-count]<sup>,</sup>[^target]<sup>,</sup>[^patch]。

## 参考资料

[^entry]: [FLANN 工作副本与补丁应用步骤](../build_flann.sh.md#复制与应用补丁)
[^patch]: [FLANN 两处补丁原文](../../../../../../util/env/dependency/patch/flann-radius-search-and-pkgconfig.patch)
[^target]: [FLANN 补丁基准提交 f9caaf6](https://github.com/flann-lib/flann/commit/f9caaf609d8b8cb2b7104a85cf59eb92c275a25d)
[^radius-source]: [基准提交的半径重载和 findNeighbors](https://github.com/flann-lib/flann/blob/f9caaf609d8b8cb2b7104a85cf59eb92c275a25d/src/cpp/flann/algorithms/autotuned_index.h#L261)
[^upstream-virtual]: [FLANN 基类添加 virtual 的变更](https://github.com/flann-lib/flann/commit/3111a42fc5c12b3aa3a05e3211e0558fa8deb2ac)
[^install-guide]: [FLANN 安装和目标程序检查](../../../../../env/dependency/flann.md)
[^stray-semicolon]: [上游 issue #514 的 pkg-config 分号](https://github.com/flann-lib/flann/issues/514)
[^escaped-semicolon]: [上游 issue #466 的 pkg-config 链接参数](https://github.com/flann-lib/flann/issues/466)
[^missing-requires]: [上游 PR #481 的 LZ4 依赖导出](https://github.com/flann-lib/flann/pull/481)
[^query-count]: [上游 issue #219 的自动调参搜索数量](https://github.com/flann-lib/flann/issues/219)
