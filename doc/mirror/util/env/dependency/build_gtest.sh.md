# GoogleTest 构建脚本

- `build_gtest.sh` 为工作台测试程序交叉构建 GoogleTest 与 GoogleMock 共享库。公共交叉配置读取原始源码，在独立目录生成构建产物[^entry]<sup>,</sup>[^common]。
- 在工作台根目录查看参数，随后[预览和安装 GoogleTest](../../../../env/dependency/gtest.md#首次构建)。

```bash
bash util/env/dependency/build_gtest.sh --help
```

## 测试框架选项

- `cmake_options` 开启共享库和框架安装，关闭框架自身的测试、样例及可选 Abseil 依赖[^entry]。

```bash
cmake_options+=(
  -DBUILD_SHARED_LIBS=ON -DBUILD_GMOCK=ON -DINSTALL_GTEST=ON
  -DGTEST_HAS_ABSL=OFF -Dgtest_build_tests=OFF -Dgtest_build_samples=OFF
  -Dgmock_build_tests=OFF -Dgtest_disable_pthreads=OFF
)
```

- `gtest_disable_pthreads=OFF` 保留 pthread 支持，线程接口由目标 CMake 配置的 Threads 模块检测。`wb_cmake` 使用 C++17，在构建目录生成配置，再安装头、四个共享库和 `lib/cmake/GTest/` 包[^entry]<sup>,</sup>[^common]。
- 安装完成后，[用目标程序检查 GoogleTest 和 GoogleMock](../../../../env/dependency/gtest.md#检查安装与运行)[^install-guide]。

## 参考资料

[^entry]: [GoogleTest 入口的源码标记和 CMake 开关](../../../../../util/env/dependency/build_gtest.sh)
[^common]: [公共交叉构建参数和执行阶段](../../../../../util/env/common.sh)
[^install-guide]: [GoogleTest 安装产物和目标程序验收](../../../../env/dependency/gtest.md)
