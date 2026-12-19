# 用途：从当前 PCL 和隔离头文件副本构建平面点云裁剪。
# 输入：PCL 源码、支撑安装、主题补丁和测试源。输出：按版本保存的程序和验证日志。
# 使用：从工作台根运行 make help TOPIC=filters/plane-clipper3d/clip-point-cloud3d。
# 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/Makefile.md
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
CLIP_CURRENT_VERSION := v4
TOPIC_VERSION ?= $(CLIP_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(CLIP_CURRENT_VERSION)
TOPIC_VERSION_FILES := filters/include/pcl/filters/plane_clipper3D.h \
  filters/include/pcl/filters/impl/plane_clipper3D.hpp
include $(ROOT)/mk/topic-version.mk

ifeq ($(TOPIC_VERSION),v0)
# V0 恢复已接入补丁的两份原始头，只构建普通模式。
PCL_PATCH_FILES := $(TOPIC_VERSION_FILES)
PCL_BASE_PATCHES := $(sort $(wildcard $(TOPIC_PATCH_ROOT)/$(TOPIC_ADOPTED_PATCH_VERSION)/*.patch))
PCL_PATCHES :=
endif
CLIP_SOURCE_VERSION := $(if $(filter pcl,$(TOPIC_VERSION)),$(TOPIC_ADOPTED_PATCH_VERSION),$(TOPIC_VERSION))

TOPIC_PYTHON = env PYTHONPATH=$(call sh_quote,$(ROOT)$(if $(PYTHONPATH),:$(PYTHONPATH))) $(call sh_quote,$(PYTHON_EXECUTABLE)) -B
FILTERS_HEADERS := $(PCL_SOURCE_ROOT)/filters/include
COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
EIGEN_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3
BOOST_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/boost/include
CLIP_INCLUDES := $(FILTERS_HEADERS) $(COMMON_HEADERS) $(PCL_HEADERS) $(EIGEN_HEADERS) $(BOOST_HEADERS)
CLIP_FILES := $(PCL_HEADERS)/pcl/pcl_config.h $(EIGEN_HEADERS)/Eigen/Core \
  $(BOOST_HEADERS)/boost/version.hpp \
  $(sort $(FILTERS_HEADERS)/pcl/filters/plane_clipper3D.h $(addprefix $(PCL_SOURCE_ROOT)/,$(TOPIC_VERSION_FILES)))
ifneq ($(filter rvv,$(BUILD_MODES)),)
CLIP_FILES += $(COMMON_HEADERS)/pcl/rvv_point_traits.h $(COMMON_HEADERS)/pcl/rvv_point_load.h
endif
CLIP_FLAGS := -DNDEBUG -fopenmp
CLIP_OVERLAY_INCLUDE = $(PCL_OVERLAY_ROOT)/filters/include
CLIP_OVERLAY_FLAGS = $(if $(PCL_PATCH_FILES),-I$(call sh_quote,$(CLIP_OVERLAY_INCLUDE)) \
  $(if $(filter v0 v1 v2 v3,$(TOPIC_VERSION)),-I$(call sh_quote,$(FILTERS_HEADERS)/pcl/filters)))
# 历史声明使用同目录引用，两个模式均读取同一个重放副本。
override MODE_FLAGS_compiler-auto-vec = -U__RVV10__ $(CLIP_FLAGS) $(CLIP_OVERLAY_FLAGS)
override MODE_FLAGS_rvv = -D__RVV10__ $(CLIP_FLAGS) $(CLIP_OVERLAY_FLAGS)

CLIP_SUBSET_BENCHMARKS := $(foreach access,contiguous strided random repeated,\
  $(foreach retention,low balanced high,subset-$(access)-$(retention)))
BENCHMARKS := balanced high-retention $(CLIP_SUBSET_BENCHMARKS)
BENCH ?= balanced
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCH),$(BENCHMARKS)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif

PROGRAM_NAME := test_plane_clipper3d
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
PROGRAM_SOURCES := $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
ifeq ($(TOPIC_VERSION),v1)
# 首轮实现会在未对齐点型上触发加载助手的编译期断言。
PROGRAM_SOURCES := $(filter-out %/test_packed_point_layout.cpp,$(PROGRAM_SOURCES))
override MODE_FLAGS_rvv += -DPLANE_CLIP_EXPECT_LEGACY
endif
TOPIC_INCLUDE_DIRS := $(CLIP_INCLUDES) $(GTEST_ROOT)/include
ifeq ($(CLIP_SOURCE_VERSION),v4)
# 原生别名用例之外继续覆盖短列表和已预留容量的情况。
override MODE_FLAGS_compiler-auto-vec += -DPLANE_CLIP_TEST_ALIAS
override MODE_FLAGS_rvv += -DPLANE_CLIP_TEST_ALIAS
endif
ifneq ($(filter pcl v4,$(TOPIC_VERSION)),)
# 接入后的原生测试源自带 main，选取平面整云用例并保留工作台专项断言。
PROGRAM_SOURCES += $(PCL_SOURCE_ROOT)/test/filters/test_clipper.cpp
TOPIC_INCLUDE_DIRS += $(PCL_SOURCE_ROOT)/test/include $(DEPENDENCY_INSTALL_ROOT)/flann/include
CLIP_LIB_DIRS := $(PCL_INSTALL_ROOT)/lib $(GTEST_ROOT)/lib $(foreach dep,boost flann lz4 zlib libpng,$(DEPENDENCY_INSTALL_ROOT)/$(dep)/lib)
empty :=
space := $(empty) $(empty)
TOPIC_RUNTIME_LIBRARY_PATH := $(subst $(space),:,$(CLIP_LIB_DIRS))
TOPIC_REQUIRED_FILES := $(CLIP_FILES) $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest.so \
  $(PCL_INSTALL_ROOT)/lib/libpcl_filters.so $(PCL_INSTALL_ROOT)/lib/libpcl_common.so
TOPIC_LDLIBS := $(foreach d,$(CLIP_LIB_DIRS),-L$(call sh_quote,$(d)) -Wl,-rpath-link,$(call sh_quote,$(d))) \
  -lpcl_filters -lpcl_common -lgtest -fopenmp -pthread -lm
TEST_FILTER ?= PlaneClipper3DCloud.*:PlaneClipper3D.*
else
TOPIC_REQUIRED_FILES := $(CLIP_FILES) $(GTEST_ROOT)/include/gtest/gtest.h \
  $(GTEST_ROOT)/lib/libgtest.so $(GTEST_ROOT)/lib/libgtest_main.so
TOPIC_LDLIBS := -L$(call sh_quote,$(GTEST_ROOT)/lib) -lgtest_main -lgtest $(filter -fopenmp,$(CLIP_FLAGS)) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(GTEST_ROOT)/lib
endif

include $(ROOT)/mk/topic.mk

TEST_FILTER ?= PlaneClipper3DCloud.*
TEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected \
  $(call sh_quote,--gtest_filter=$(TEST_FILTER))

.PHONY: verify list-tests
list-tests:
	@printf '%s\n' $(patsubst $(ROOT)/%,%,$(PROGRAM_SOURCES))

verify: build check-qemu
	$(call run_program,compiler-auto-vec,clip,$(TEST_ARGS))
ifneq ($(TOPIC_VERSION),v0)
	$(call run_program,rvv,clip,$(TEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

TOPIC_HELP := $(TOPIC_VERSION_HELP) '  make verify TEST_FILTER=Suite.Case   Run a named test in the selected modes'
TOPIC_HELP += '  make list-benches       List plane clipping workloads' \
  '  make perf-build | make perf-check | make perf-asm   Build or inspect BENCH=$(BENCH)' \
  '  make check-board | make board-benchmark            Check or measure the physical board' \
  '  make report | make report-detail | make plot       Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir              Locate a board run'

.PHONY: list-benches perf-build perf-check perf-asm
list-benches:
	@printf '%s\n' $(BENCHMARKS)

perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_$(BENCH) BENCH=$(BENCH) \
	  RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

include $(TOPIC_DIR)/perf/mk/board.mk
endif
