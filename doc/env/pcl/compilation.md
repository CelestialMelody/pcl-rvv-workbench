# PCL 编译与测试验证

从被测函数的**定义**入手。声明给出函数名和参数等信息，定义还包括执行计算的函数体。找到函数体所在的文件，查哪条编译命令读了它，再从链接结果确认实际调用的实现。

## 直接编译选定的源码

例 1 和例 2 都把选定的 PCL 源码编入测试程序。差别在于函数体跟着哪个 `.cpp` 一起编译。例 3 使用已经编译进库的函数体。

| 找到的函数体 | 怎样选中它 | 编译或链接时看什么 |
| --- | --- | --- |
| 例 1，模板定义在 `impl/*.hpp` | 让测试 `.cpp` 包含所选实现头，再以具体点型调用模板 | 测试对象的 `.d` 文件列出该 `.hpp` |
| 例 2，函数定义在 PCL 的 `.cpp` | 将选定的 PCL `.cpp` 加入源文件列表 | 该 `.cpp` 有自己的编译命令，生成的对象参与链接 |
| 例 3，所需定义已在安装库中 | 调用方使用声明，链接提供定义的模块库 | 查调用方的未定义引用、链接目标及运行时加载的库 |

```text
例 1    test_circle.cpp + 包含的 sac_model_circle.hpp
        └─ 编译 → test_circle.o（含圆模型实现）

例 2    test_dotmod.cpp → 编译 → test_dotmod.o ─┐
        dotmod.cpp      → 编译 → dotmod.o      ─┴─ 链接

例 3    test_circle_library.cpp → 编译 → test_circle_library.o
        └─ 链接时由 libpcl_sample_consensus 提供圆模型实现
```

同一个函数也可以换一种方式验证。例如圆模型可以走例 1 或例 3。即使测试程序还链接了其他 PCL 库，也要单独确认被测函数的来源。

## 文件与构建参数

| 文件 | 在验证中的职责 |
| --- | --- |
| 工作台测试源码 | 准备输入、调用实现、检查结果，例如 `test_circle.cpp` |
| PCL 源码 | 提供待编译的模板或 cpp，例如圆模型的 `impl/sac_model_circle.hpp` 和 `recognition/src/dotmod.cpp` |
| PCL 安装库 | 提供编译后的模块，例如 `libpcl_common.so` 和 `libpcl_sample_consensus.so` |
| 第三方依赖 | 提供 LZ4、FLANN、Boost 等头与库，Eigen 主要以头文件参与编译 |

- 编译器将每个 cpp 和它包含的头作为一个编译单元，生成对象文件。链接器把选中的对象组成可执行文件或库。模板定义经实例化后进入实际编译产物[^template-guide]<sup>,</sup>[^gcc-template]。
- 下文是编译关系示意。Make 示例里的 `PCL_SRC` 指选定源码根，`PCL_INSTALL` 指可用安装。`CPPFLAGS`、`CXXFLAGS`、`LDFLAGS` 和 `LDLIBS` 对应头路径与宏、编译、链接和依赖库参数。

## 例1：在测试中编译 PCL 模板实现

- 圆模型的模板定义在 `impl/sac_model_circle.hpp`。测试包含公共头并选择 PointXYZI，示例省略输入构造和内点判定。

```cpp
// 工作台的 test_circle.cpp
#define PCL_NO_PRECOMPILE
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_circle.h>

void check_circle(
    const pcl::PointCloud<pcl::PointXYZI>::ConstPtr& cloud,
    const Eigen::VectorXf& coefficients)
{
  pcl::SampleConsensusModelCircle2D<pcl::PointXYZI> model(cloud);
  pcl::Indices inliers;
  model.selectWithinDistance(coefficients, 0.01, inliers);
  // 输入构造与 inliers 的正确性判定在这里省略。
}
```

### 模板定义怎样进入测试

`PCL_NO_PRECOMPILE` 是部分 PCL 头文件检查的预处理宏。判断某个模板是否需要它，先找出**哪一行把实现头包含进来**，再看这行是否受 `#ifdef PCL_NO_PRECOMPILE` 控制。下面三种写法都属于例 1。

#### 方式一　公共头有条件地包含实现

打开上例的 `pcl/sample_consensus/sac_model_circle.h`，文件末尾有以下代码。

```cpp
// sac_model_circle.h 末尾
#ifdef PCL_NO_PRECOMPILE
#include <pcl/sample_consensus/impl/sac_model_circle.hpp>
#endif
```

如果测试只包含这个公共头，且其他头没有带入实现，未定义宏时预处理器会跳过这条 `#include`。测试能看到 `selectWithinDistance` 的声明，但还需要从别处取得这个点型的函数定义，例如例 3 的安装库。

要通过这条路径编译模板，在第一次包含公共头前定义宏，或为编译命令添加 `-DPCL_NO_PRECOMPILE`。两种写法选一种即可。[法线平面计数](../../../topic/sample_consensus/normal-plane/count-within-distance/Makefile)给普通和 RVV 两侧都传入这个选项，两侧再分别选择算法分支。

#### 方式二　公共头无条件地包含实现

点到平面 LLS 的调用方只需包含声明头。沿着下列两行查看，第二行由 PCL 写在公共头末尾。

```cpp
// 测试源码中
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>

// 上述公共头末尾，摘录自另一个文件
#include <pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp>
```

第二行外面没有检查 `PCL_NO_PRECOMPILE` 的条件。即使没有定义这个宏，预处理器也会读入 LLS 的实现。调用方可以用具体点型实例化该模板。

#### 方式三　调用方自己包含实现

仍用方式一的圆模型。把上例测试开头改成以下三行，保留原来的 `check_circle` 函数。

```cpp
// test_circle.cpp 中，无需定义 PCL_NO_PRECOMPILE
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_circle.h>
#include <pcl/sample_consensus/impl/sac_model_circle.hpp>
```

即使公共头跳过了方式一的条件分支，测试的最后一行仍会读入同一个实现头。方式二与方式三的区别是这行 `#include` 分别写在 PCL 公共头和调用方中。直接包含实现头或定义 `PCL_NO_PRECOMPILE` 都不会改变类成员的访问权限。

若要复用现有测试源码，可以在编译该 `.cpp` 时添加 `-include`，让编译器先读入指定头。此时 `test_circle.cpp` 保留最初的两个 `#include`，去掉 `#define PCL_NO_PRECOMPILE`。编译器仍然只编译 `test_circle.cpp`，不会单独生成 `sac_model_circle.o`。

```make
test_circle.o: test_circle.cpp
	$(CXX) -I$(PCL_SRC)/sample_consensus/include $(CPPFLAGS) $(CXXFLAGS) \
	  -include pcl/sample_consensus/impl/sac_model_circle.hpp \
	  -MMD -MF test_circle.o.d -c test_circle.cpp -o test_circle.o
```

**宏的作用范围。** 为一个编译单元定义 `PCL_NO_PRECOMPILE`，可能使它包含的多个 PCL 公共头都带入各自的实现。直接指定一个实现头时，只需处理该头及其依赖。判断时要逐个查看所需模板的包含条件。最终生成独立函数还是内联到调用处，还取决于实例化和编译优化[^template-guide]<sup>,</sup>[^gcc-template]。

#### 用同一个调用核对编译结果

保留例 1 的 `check_circle` 函数，只改变文件开头的包含方式和编译选项。用交叉工具链的 `nm -C test_circle.o` 查找 `SampleConsensusModelCircle2D<pcl::PointXYZI>::selectWithinDistance`。下面是工作台 GCC 构建中观察到的结果。

| 圆模型测试的写法 | 对象依赖中有 `impl/sac_model_circle.hpp` | `nm` 中的该成员 |
| --- | --- | --- |
| 只包含公共头，未定义宏 | 否 | `U`，调用要由其他对象或库提供定义 |
| 包含公共头前定义宏 | 是 | `W`，测试对象中有弱定义 |
| 直接添加实现头的 `#include` | 是 | `W`，测试对象中有弱定义 |
| 编译命令添加 `-include` 指定实现头 | 是 | `W`，测试对象中有弱定义 |

这里的三种本地写法都读入了同一份实现。若编译器把函数内联，可能看不到单独的 `W` 符号。若多个对象都提供了定义，仍要核对链接器最终选用的代码。[编译与加载来源检查](#编译与加载来源检查)

### 头文件依赖规则

- Make 根据依赖判断是否重编。下面只列出一个相关头文件，实际项目可由编译器生成完整的依赖文件[^topic-make-guide]。

```make
test_circle.o: test_circle.cpp $(PCL_SRC)/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp
	$(CXX) -I$(PCL_SRC)/sample_consensus/include $(CPPFLAGS) $(CXXFLAGS) -c test_circle.cpp -o test_circle.o
```

- 独立编译的源是 `test_circle.cpp`。cpp 通过 `#include` 读取 hpp，Make 则用依赖列表比较时间戳。目标不存在或源、相关头比对象更新时执行配方[^topic-make-guide]。

### 源码头与安装头的选择

- 安装目录的 `include/pcl-1.15/` 是安装阶段生成的一份头文件树。同名的圆模型公共头和 hpp 可以同时存在于源码和安装中。验证源文件改动时，将源码模块的 include 路径放到安装路径前[^pcl-install]<sup>,</sup>[^gcc-directory]。

```make
-I$(PCL_SRC)/sample_consensus/include \
-I$(PCL_INSTALL)/include/pcl-1.15
```

- `-I` 增加头文件的搜索目录，`-include` 要求编译器实际读入一个头。仅把源码目录放在前面，不能让缺少包含语句的实现头自动参与编译。对本例的尖括号 include，多项普通 `-I` 按顺序查找头文件。`-L` 则供链接器查找 `-l` 指定的库。根据编译和链接的具体需要补齐 common、生成配置及第三方依赖，再从实际命令核对读入路径[^gcc-directory]。

- 使用补丁时，先在构建副本中生成修改后的头文件，按原来的相对路径组织，再将副本的包含目录放在源码和安装目录之前。核对对象的 `.d` 文件，确认声明与实现来自预期路径。若调用方只读到声明，链接时仍可能由安装库提供定义。[编译与加载来源检查](#编译与加载来源检查)

## 例2：直接编译 PCL cpp

在 `recognition/include/pcl/recognition/dotmod.h` 中搜索 `detectTemplates`，声明以分号结束。继续到 `recognition/src/dotmod.cpp` 中搜索同名函数，可以找到带花括号的定义。下面省略参数和函数体，只展示定位时的特征。

```cpp
// dotmod.h 中，位于 DOTMOD 类内
void detectTemplates(/* 参数略 */) const;

// dotmod.cpp 中，类外定义
void pcl::DOTMOD::detectTemplates(/* 参数略 */) const
{
  // 按编译条件调用普通或 RVV 实现
}
```

测试 `test_dotmod.cpp` 包含 `<pcl/recognition/dotmod.h>` 就可以编译调用语句。公共头没有包含 `dotmod.cpp`，定义 `PCL_NO_PRECOMPILE` 也不会让编译器读入这个源文件。要验证改动，把 `dotmod.cpp` 作为另一份编译输入。使用补丁时，将下面命令中的路径换成打过补丁的副本。

- 下面示意将测试及所需辅助 cpp 交给同一编译和链接命令。第一个 `-I` 供头查找。随后列出的 cpp 是分别处理的编译单元[^gcc-directory]。

```make
	$(CXX) -I$(PCL_SRC)/recognition/include $(CPPFLAGS) $(CXXFLAGS) \
	  test_dotmod.cpp \
	  $(PCL_SRC)/recognition/src/dotmod.cpp \
	  $(PCL_SRC)/recognition/src/quantizable_modality.cpp \
	  $(PCL_SRC)/recognition/src/mask_map.cpp \
	  $(LDFLAGS) $(LDLIBS) -o test_dotmod
```

- 重新执行这条示意命令会编译全部列出的 cpp。若为每个源保留独立对象和头依赖，增量构建可重编受影响的文件并重新链接[^topic-make-guide]。

## 例3：使用已安装的 PCL 库

- PCL 为常用点类型预先实例化模板，并把生成代码编入模块库。圆模型的 `sample_consensus/src/sac_model_circle.cpp` 在保留预实例化的构建中生成一组点类型。下面以单个类型示意显式实例化[^template-guide]<sup>,</sup>[^gcc-template]。

```cpp
// 构建 PCL 模块时编译的源码，示意
#include <pcl/point_types.h>
#include <pcl/sample_consensus/impl/sac_model_circle.hpp>

#ifndef PCL_NO_PRECOMPILE
template class pcl::SampleConsensusModelCircle2D<pcl::PointXYZI>;
#endif
```

- 这里的 `#ifndef` 控制构建库时是否预先生成模板实例。例 1 的 `#ifdef` 控制调用方是否读入模板定义。两处条件分别用于不同编译单元。若安装库提供所需定义，调用方使用公共声明。对于圆模型的 `selectWithinDistance`，测试对象记录调用，链接时由 sample_consensus 模块提供定义[^gcc-template]<sup>,</sup>[^pcl-install]。

```cpp
// 工作台的 test_circle_library.cpp
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_circle.h>
// 圆模型方法的定义由已安装的 sample_consensus 库提供。
```

- 以下用 PCL 1.15 安装示意链接。通过 `-I` 选择安装头，`-L` 指定库目录，`-lpcl_sample_consensus` 选择对应模块。修改库中实现后更新模块和安装，随后核对运行时实际加载的新库[^gcc-directory]<sup>,</sup>[^pcl-install]。

```make
	$(CXX) -I$(PCL_INSTALL)/include/pcl-1.15 $(CPPFLAGS) $(CXXFLAGS) test_circle_library.cpp \
	  -L$(PCL_INSTALL)/lib -lpcl_sample_consensus -lpcl_common \
	  $(LDFLAGS) $(LDLIBS) -o test_circle_library
```

## 局部验证与库集成

- **频繁检查局部改动。** 把被测模板或 `.cpp` 编入测试，复用其余兼容的库。每轮确认实际编入了哪份实现。
- **检查模块或应用。** 将修改编入并安装到所需模块库，再由应用或测试调用。尚无支撑时可[构建 PCL RVV 安装](rvv.md#首次构建)。

### 模板可见性和 RVV 开关

以实现中用 `#if defined(__RVV10__)` 选择分支的函数为例，构建时分别核对两件事。

| 要确认的问题 | 核对位置 |
| --- | --- |
| 本次编译能否看到模板定义 | 例 1 的包含路径、条件宏和对象依赖 |
| 编入的是哪个算法分支 | 编译函数体时所用的源码版本和 `-D__RVV10__` 或 `-U__RVV10__` |

例如按例 2 构建时，要看编译 `dotmod.cpp` 的命令。按例 3 调用安装库时，要看当初构建该模块的命令。预编译库可以包含普通实现，也可以包含 RVV 实现。仅给调用方切换宏不会重新编译已安装的库。若两份程序最终都调用同一个库函数，即便数值检查通过，也不能据此认定测到了两个不同分支。

## 共用库中的函数改动

### 将改动继续编进测试

- 若又修改了 `common/src/gaussian.cpp`，可以把它和所需路径纳入测试构建。以下先生成对象，再与已有安装中的 common 库链接。

```make
gaussian.o: $(PCL_SRC)/common/src/gaussian.cpp
	$(CXX) -I$(PCL_SRC)/common/include $(CPPFLAGS) $(CXXFLAGS) \
	  -c $(PCL_SRC)/common/src/gaussian.cpp -o gaussian.o
```

```make
	$(CXX) test_gaussian.o gaussian.o $(LDFLAGS) \
	  -L$(PCL_INSTALL)/lib -lpcl_common $(LDLIBS) -o test_gaussian
```

- **测试直接调用。** 完整链接符号相同时，加入测试的 `gaussian.o` 可满足该调用，已有共享库继续提供剩余函数。检查符号及链接映射确认来源[^elf-dynamic]。
- **共享库内的调用。** 对仍以动态方式查找、允许被抢占的符号，且新定义由主程序导出时，旧库内部的调用可绑定到主程序定义。使用 `-Bsymbolic-functions` 将函数引用绑定到共享库自身时，或调用处已内联旧代码时，该位置仍可能执行旧实现[^elf-dynamic]<sup>,</sup>[^gnu-ld]。

### 更新 PCL 模块库

1. 确认已有构建目录已配置相应模块，且 `CMAKE_HOME_DIRECTORY` 指向需要编译的源码。工作台的 PCL 入口使用构建目录内的副本[^pcl-install]。
2. 增量编译改动源，用当前模块对象集合重建对应共享库。
3. 按 `CMAKE_INSTALL_PREFIX` 安装新版。首次完整安装还需要公共包配置及依赖模块。若更新了被依赖模块，也更新对应安装。

**只更新 common**

```bash
pcl_build="<已完成配置的 PCL 构建目录>"
cmake --build "$pcl_build" --target pcl_common --parallel 4 &&
  cmake --install "$pcl_build" --component pcl_common
```

**更新圆模型所在模块**

```bash
pcl_build="<已完成配置的 PCL 构建目录>"
cmake --build "$pcl_build" --target pcl_sample_consensus --parallel 4 &&
  cmake --install "$pcl_build" --component pcl_sample_consensus
```

- `--target` 按依赖构建所选目标，`--component` 安装相应组件。接口和 ABI 兼容时，依赖该库的测试通常可加载新版再验证，加载位置需要实际核对[^pcl-install]<sup>,</sup>[^elf-dynamic]。

## 接口一致性与增量构建

- 跨库的类布局、接口或 Eigen 对齐变化时，重编受影响的 PCL 库和消费者。ABI（二进制调用约定）不一致可能崩溃，也可能静默算错[^pcl-install]。
- 增量构建复用与当前配置匹配的对象，重新编译受源、头或参数变化影响的对象。缓存来源不明、更换工具链或迁移编译路径时重新配置。LZ4、FLANN 等依赖按自身和实际受影响的配置重建[^topic-make-guide]<sup>,</sup>[^dependency-guide]。
- 尚无可用安装时，先准备所需模块、第三方依赖和 `pcl_config.h` 等生成配置，再验证消费者[^pcl-install]。

## 编译与加载来源检查

1. 查实际编译命令及头依赖，核对所读源码、头路径、宏和参与编译的 cpp。
2. 查看链接映射和反汇编，确认符号及调用目标。`nm -C` 中 `U` 表示未定义引用，`T` 和 `W` 分别可用于定位普通文本符号及弱符号定义。内联实现从实际调用位置检查。
3. 对共享库分别核对链接时 `-L` 选中的库和实际加载文件。glibc（GNU C 运行库）的动态加载器可用 `LD_DEBUG=bindings` 检查实际绑定[^elf-dynamic]<sup>,</sup>[^gnu-ld]。

- 比较两侧编译结果时，用[编译模式与基线](../../../.agents/skills/pcl-workbench-validation/SKILL.md#编译模式与基线)核对优化级别、宏开关、指令集、向量位宽和依赖。QEMU（仿真器）用于正确性和执行检查，性能结论来自已确认的真实目标硬件[^testing-policy]。

## 参考资料

[^pcl-install]: [PCL RVV 安装的模块、缓存和消费端参数](rvv.md)
[^template-guide]: [PCL 点类型与模板定义的使用说明](https://pointclouds.org/documentation/tutorials/adding_custom_ptype.html)
[^gcc-template]: [GCC 模板实例化的规则](https://gcc.gnu.org/onlinedocs/gcc/Template-Instantiation.html)
[^topic-make-guide]: [工作台的逐文件对象、链接及头依赖](../../topic/topic-make/build.md)
[^gcc-directory]: [GCC 的头文件和库目录选项](https://gcc.gnu.org/onlinedocs/gcc/Directory-Options.html)
[^elf-dynamic]: [ELF 共享对象依赖和符号解析规则](https://gabi.xinuos.com/elf/08-dynamic.html#shared-object-dependencies)
[^gnu-ld]: [GNU ld 共享库函数符号绑定选项](https://sourceware.org/binutils/docs/ld/Options.html)
[^dependency-guide]: [依赖安装、缓存复用和后续构建](../dependency/README.md)
[^testing-policy]: [性能测量与验证规则](../../../.agents/skills/pcl-workbench-validation/SKILL.md#性能测量与测试接入)
