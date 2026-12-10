# PCL 的三类 Eigen 编译告警

- 这三条记录来自研究期 RISC-V RVV 1.0 与 Eigen RVV 分支的构建。按告警中的函数名和源码位置匹配案例，再核对本次编译实际选中的 Eigen 版本。
- 构建当前工作台时，先[查看当前 PCL 告警](../../env/pcl/warnings.md)。需要确认实际头文件时，[核对编译输入与加载来源](../../env/pcl/compilation.md#编译与加载来源检查)。

## `cross3()` 缺少定义

- 编译 `pcl_common` 时（例如 `common/src/distances.cpp`），会看到 `Eigen::MatrixBase::cross3(...) used but never defined`。
- `pcl/common/distances.h` 中的 `sqrPointToLineDistance()` 调用 `line_dir.cross3(line_pt - pt)`。这次使用的 Eigen 版本在 `<Eigen/Core>` 中提供声明，定义位于 `<Eigen/Geometry>` 所含的 `OrthoMethods.h`。
- 在 `common/include/pcl/common/distances.h` 补上 `#include <Eigen/Geometry>`，使编译单元可以看到内联函数定义。

## `jacobiSvd()` 选项弃用

- 编译或链接涉及 `sac_model_torus` 的目标时，会看到 `MatrixBase::jacobiSvd(unsigned int) is deprecated`，提示改用方法的模板参数传递选项。
- 在 `sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp` 中保留 `ComputeThinU | ComputeThinV` 的设置，将调用从函数实参改为模板参数。以下是研究记录的改动。

```diff
- A.jacobiSvd(Eigen::ComputeThinU | Eigen::ComputeThinV).solve(B);
+ A.template jacobiSvd<Eigen::ComputeThinU | Eigen::ComputeThinV>().solve(B);
```

## `eulerAngles()` 弃用

- 告警 `MatrixBase::eulerAngles(...) is deprecated: Use .canonicalEulerAngles() instead` 出现在识别与配准相关调用中。研究期按提示把 `eulerAngles(0, 1, 2)` 改为 `canonicalEulerAngles(0, 1, 2)`。
- `recognition/src/face_detection/face_detector_data_provider.cpp` 有两处对应调用，`recognition/src/face_detection/rf_face_detector_trainer.cpp` 和 `registration/include/pcl/registration/impl/ndt.hpp` 各一处。
