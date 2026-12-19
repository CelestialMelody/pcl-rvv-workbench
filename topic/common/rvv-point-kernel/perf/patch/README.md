# 完整调用读法对照

在独立 PCL 副本使用对应补丁。普通平面补丁以已接入的 V3 为基线，球模型补丁以当前公共自动索引加载实现为基线。两侧应先使用同一套 `XYZFields<T>::offsets` 和 `pcl::rvv::byte_offsets_u32m2`。两者均只替换该算法的索引 XYZ 取点调用。

- [普通平面非恒等索引逐字段](plane-indexed-fields.patch)
- [球模型索引逐字段](sphere-indexed-fields.patch)

先对独立副本运行 `git apply --check --whitespace=error-all` 检查相关补丁，再应用。格式变动导致上下文差异时核对实际调用位置并仅修改对应助手。候选构建用实际 PCL 源码目录，准备入口核对来源和机器码。公共接口及默认选择仍由现行 PCL 维护。
