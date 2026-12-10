# RANSAC OpenMP 指令补丁

- `build_rvv.sh` 在 `<build-dir>/source/` 应用补丁，只改 `sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp` 中输出线程数的一行 OpenMP 指令[^entry]<sup>,</sup>[^patch]。

## 线程行为

- 在 `computeModel` 中，进入 `omp_in_parallel()` 分支时执行下面的调试输出。补丁将已弃用的 `master` 指令改为不带 `filter` 的 `masked`[^patch]<sup>,</sup>[^openmp]。

```diff
     if (omp_in_parallel())
-#pragma omp master
+#pragma omp masked
       PCL_DEBUG ("[pcl::RandomSampleConsensus::computeModel] Computing in parallel with up to %i threads.\n", omp_get_num_threads());
```

- OpenMP 5.1 规定两种写法均由当前线程团队的 0 号线程执行这段输出，入口和出口都没有隐式屏障。检查新工具链时，确认编译器支持 OpenMP 5.1 或更新版本，并[核对配置及编译命令](../../../../../env/pcl/warnings.md#openmp-改名已生效)[^openmp]<sup>,</sup>[^warnings]。

## 应用与复查

- 构建入口自动复制源码并应用补丁。匹配失败会停止构建，副本保留供排查。修改原始源码或补丁后，[重新构建以生成新副本](../../../../../env/pcl/rvv.md#清理后重新构建)[^entry]。
- 从工作台根目录用 `PCL_SOURCE_DIR` 指定待检查的原始源码目录，可用以下命令检查补丁上下文。

```bash
patch --dry-run --batch --forward --fuzz=0 -p1 \
  -d "$PCL_SOURCE_DIR" \
  -i "$PWD/util/env/pcl/patch/ransac-master-to-masked.patch"
```

## 参考资料

[^entry]: [PCL 源码副本、应用补丁与安装步骤](../build_rvv.sh.md#副本与安装)
[^patch]: [RANSAC 单行指令补丁](../../../../../../util/env/pcl/patch/ransac-master-to-masked.patch)
[^openmp]: [OpenMP 5.1 的 masked 指令和 master 弃用说明](https://www.openmp.org/spec-html/5.1/openmpse16.html)
[^warnings]: [PCL 安装中 OpenMP 改名的核对方法](../../../../../env/pcl/warnings.md#openmp-改名已生效)
