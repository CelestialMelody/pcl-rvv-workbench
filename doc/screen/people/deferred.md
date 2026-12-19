# 暂缓优化

本组共 1 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`people::HOG::gradHist`](analysis/hog.md#peoplehoggradhist) | [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L169) | 把直方图更新按互不相交的单元分组 | 相同桶的加法和空间插值会冲突。 |

## 定义归属

### `people::HOG::gradHist`

`people/src/hog.cpp`

- 代表函数　[`void pcl::people::HOG::gradHist( float *M, float *O, int h, int w, int bin_size, int n_orients, bool soft_bin, float *H ) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L169)
