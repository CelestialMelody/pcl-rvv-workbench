# 法线平面主题的构建入口

`COUNT_FLAGS` 同时用于正确性和性能构建。两种模式都保留 `-fno-fast-math`，让编译器按目标默认设置决定是否融合普通表达式中的乘加。

- 根 Make 通过 `TOPIC=sample_consensus/normal-plane/count-within-distance` 载入本文件。`build` 和 `verify` 用 `PCL_SOURCE` 下的原生平面测试源文件和工作台新增用例构建 `test_normal_plane`。运行时用同一 PCL 源树中的 `test/sac_plane_test.pcd`。[^make]
- 性能脚本由 Make 用 `TOPIC_PYTHON` 启动，工作台根加入本次调用的 `PYTHONPATH`。板卡工作流接收 `TOPIC`、`BENCH` 和 `COUNT_VERSION`，用于定位源码、记录运行条件和查找生成物。[^make]<sup>,</sup>[^bench]
- `list-benches` 列出四个公开计数任务和两个预计算角度任务。`perf-build`、`perf-check` 和 `perf-asm` 将 `BENCH` 交给性能构建片段，由它选择编译的源码与索引布局。[性能构建片段](perf/mk/bench.mk.md)

## 测试编译的函数来源

- `test_sample_consensus_plane_models.cpp` 包含公开头 `pcl/sample_consensus/sac_model_normal_plane.h`。两种测试构建都定义 `PCL_NO_PRECOMPILE`，该头末尾于是包含下面的实现文件。编译 `test_normal_plane` 里的这份测试时，编译器才为选用的点型生成法线平面计数代码。[^make]

```cpp
#ifdef PCL_NO_PRECOMPILE
#include <pcl/sample_consensus/impl/sac_model_normal_plane.hpp>
#endif
```

- `compiler-auto-vec` 直接从所选 PCL 源树读取这份实现头。默认补丁构建的 RVV 模式优先读取 `pcl-overlay/` 的计数头和数学头，字段特征仍来自所选 PCL 源树。`COUNT_VERSION=pcl` 的两种模式都直接读取所选 PCL 源码。实际进入 RVV 路径还取决于编译宏、点型和输入条件。[^make]<sup>,</sup>[^bench]

## 生成实现头副本

1. 主题 Makefile 将所选 `COUNT_VERSION` 的补丁组同时赋给 `PCL_BASE_PATCHES` 和 `PCL_PATCHES`。`check-config` 核对输入文件和 GNU `patch`，实际应用发生在构建时。若所选补丁与当前头的两面都不匹配，构建会停止。[^make]
2. 公共规则先将要改动的 PCL 头复制到临时目录，再检查其中是否已有接入改动。恢复基线后，正向应用所选补丁。过程写入 `prepare-pcl-overlay.log`。[补丁工作流程](../../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md#基线补丁的正反向检查)
3. 对象旁的 `.o.command` 记录实际编译命令，`.o.d` 记录编译器实际读到的头文件。先看搜索顺序，再用依赖记录核实选中的文件。[^make]<sup>,</sup>[^common]

[历史版本的准备命令](../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#复跑历史计数)先在构建目录外建立 `PCL_SOURCE`。`COUNT_OVERLAY_INCLUDES` 始终在补丁版的 RVV 编译中优先提供模型头。只有该版本带 `rvv_math.hpp.patch` 时才增加副本的 `common/include`。因此 V1 从 `initial` 读取数学头，V2 和 V3 从构建副本读取打过各自补丁的数学头。三版的 `rvv_point_traits.h` 均来自各自 `PCL_SOURCE` 中保留的当前公共头。[版本补丁清单](../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/README.md#历史补丁构建)

副本保留相对于 PCL 根的路径。平面基类、法线平面声明及实现都位于 `sample_consensus/include/`。下表使用默认构建根。历史复跑命令指定 `BUILD_ROOT` 后，将表中的 `build/topic` 换成 `"$replay/build"`。下表以 `<TOPIC>` 表示 `sample_consensus/normal-plane/count-within-distance`。

| 入口 | 副本目录 |
| --- | --- |
| `build`、`verify` | `build/topic/<TOPIC>/<version>/pcl-overlay/` |
| `perf-build`、`perf-check`、`perf-asm` | `build/topic/<TOPIC>/<version>/perf/<bench>/pcl-overlay/` |
| `board-benchmark` | `build/topic/board/<run_id>/<TOPIC>/<version>/perf/<bench>/pcl-overlay/` |

## 核对编译时读取的头文件

从工作台根目录预览并构建当前候选。下面的 `rg` 在两份原生测试对象的依赖中查计数实现头、数学头和字段特征头。

```bash
topic=sample_consensus/normal-plane/count-within-distance
version=v4
make verify TOPIC="$topic" COUNT_VERSION="$version" DRY_RUN=1
make build TOPIC="$topic" COUNT_VERSION="$version"
rg 'sac_model_(normal_)?plane\.h(pp)?|rvv_math\.hpp|rvv_point_traits\.h' \
  "build/topic/$topic/$version"/{compiler-auto-vec,rvv}/obj/test_sample_consensus_plane_models.o.d
```

普通测试应列出 PCL 源树中的计数实现头。RVV 测试应列出 `pcl-overlay/` 中的平面基类、法线平面声明与实现和数学头，以及 PCL 源树中的字段特征。[计数实现头补丁](patch/v4/sac_model_normal_plane.hpp.patch.md) · [主题命令](../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md)

- 核对进入候选时，可运行 `NormalPlaneCount.MixedNaNKeepsValidCounts`。同一个 33 项阈值用例在普通模式计 0，在 RVV 模式计 32，能区分这次调用实际走的路径。若需看机器码，从驱动旁的 `test_normal_plane.command` 定位最终测试程序，再查其中的调用目标或内联后的代码。`perf-asm` 检查的是性能驱动。[混合输入单项](../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#单位法线与非有限输入)

## 参考资料

[^make]: [主题 Makefile 中的输入、宏和副本生成规则](../../../../../../topic/sample_consensus/normal-plane/count-within-distance/Makefile)

[^bench]: [性能构建与反汇编说明](perf/mk/bench.mk.md) · [板卡入口与构建目录](perf/mk/board.mk.md)

[^common]: [公共构建规则及编译记录](../../../../mk/topic.mk.md)
