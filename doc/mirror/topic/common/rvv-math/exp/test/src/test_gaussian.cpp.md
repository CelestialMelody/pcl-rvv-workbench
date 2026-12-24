# 复算高斯权重

[原文件](../../../../../../../../topic/common/rvv-math/exp/test/src/test_gaussian.cpp) · [验证步骤](../../../../../../../../topic/common/rvv-math/exp/doc/test-command.md)

`verify-gaussian` 运行一次 ExpGaussian.Normalization。前三行参数传给真实 PCL，调用后得到归一化强度。再用同一组实参调用寄存器函数，以普通求和顺序归一化。3×3、σ=0.065 时预期历史截断丢失八个零，候选保住全部位置。5×5、σ=1.3 时可观察分母的传播。

```cpp
  generator.setKernelSize(side);
  generator.setKernelSigma(sigma);
  generator.setKernelType(pcl::kernel<pcl::PointXYZI>::GAUSSIAN);
  pcl::PointCloud<pcl::PointXYZI> cloud;
  generator.fetchKernel(cloud);
```
