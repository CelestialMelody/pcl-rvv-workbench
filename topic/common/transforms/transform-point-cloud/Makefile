# 从工作台根运行 make help TOPIC=common/transforms/transform-point-cloud。
# 选用当前 PCL 或头文件副本，编译原生与本主题用例，转发性能任务。
# 文件说明见 doc/mirror/topic/common/transforms/transform-point-cloud/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
TRANSFORM_CURRENT_VERSION := v6
TOPIC_VERSION ?= $(TRANSFORM_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(TRANSFORM_CURRENT_VERSION)
TOPIC_VERSION_OPTIONS := v0 pcl
TOPIC_VERSION_FILES := common/include/pcl/common/impl/transforms.hpp
include $(ROOT)/mk/topic-version.mk
transform_overlay = $(if $(TOPIC_PATCH_VERSION),-I$(call sh_quote,$(PCL_OVERLAY_ROOT)/common/include))
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv = -D__RVV10__ $(transform_overlay)

PCL_COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
TEST_ROOT := $(PCL_SOURCE_ROOT)/test
EIGEN_DIR := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
TRANSFORM_INCLUDES := $(PCL_COMMON_HEADERS) $(PCL_HEADERS) $(EIGEN_DIR) $(DEPENDENCY_INSTALL_ROOT)/boost/include
TRANSFORM_FILES := $(PCL_COMMON_HEADERS)/pcl/common/transforms.h \
  $(PCL_SOURCE_ROOT)/$(TOPIC_VERSION_FILES) $(PCL_HEADERS)/pcl/pcl_config.h $(EIGEN_DIR)/Eigen/Core
ifneq ($(filter-out v0,$(TOPIC_VERSION)),)
TRANSFORM_FILES += $(addprefix $(PCL_COMMON_HEADERS)/pcl/,rvv_point_traits.h \
  rvv_point_load.h rvv_point_store.h impl/rvv_point_load.hpp impl/rvv_point_store.hpp)
endif

BENCHMARKS := copy-all coordinates-only in-place
BENCH ?= copy-all
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif

PROGRAM_NAME := test_transform_point_cloud
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
empty :=
space := $(empty) $(empty)
TEST_LIB_DIRS := $(PCL_LIB_DIR) $(foreach dep,gtest boost zlib libpng,$(DEPENDENCY_INSTALL_ROOT)/$(dep)/lib)
TEST_SCAN := $(TEST_ROOT)/bun0.pcd
PROGRAM_SOURCES := $(TEST_ROOT)/common/test_transforms.cpp $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
ifeq ($(filter v1 v2 v3,$(TOPIC_VERSION)),)
PROGRAM_SOURCES += $(sort $(wildcard $(TOPIC_DIR)/test/src/layout/*.cpp))
endif
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/test/include $(TRANSFORM_INCLUDES) $(TEST_ROOT)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(TRANSFORM_FILES) $(TEST_SCAN) $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest.so \
  $(addprefix $(PCL_LIB_DIR)/libpcl_,$(addsuffix .so,io io_ply octree common)) \
  $(DEPENDENCY_INSTALL_ROOT)/boost/lib/libboost_iostreams.so \
  $(DEPENDENCY_INSTALL_ROOT)/libpng/lib/libpng16.so $(DEPENDENCY_INSTALL_ROOT)/zlib/lib/libz.so
TOPIC_LDLIBS := $(foreach dir,$(TEST_LIB_DIRS),-L$(dir) -Wl,-rpath-link,$(dir)) \
  -lgtest -lpcl_io -lpcl_common -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(subst $(space),:,$(TEST_LIB_DIRS))
endif

include $(ROOT)/mk/topic.mk

ifneq ($(PROGRAM_NAME),bench_$(BENCH))
NATIVE_FILTER := Transforms/2.PointCloudXYZDense:Transforms/3.PointCloudXYZDense:Transforms/2.PointCloudXYZSparse:Transforms/3.PointCloudXYZSparse
ifneq ($(filter $(TRANSFORM_CURRENT_VERSION) pcl,$(TOPIC_VERSION)),)
NATIVE_FILTER := $(NATIVE_FILTER):TransformsCloud.CopyFieldsAndTransformInPlace:TransformsCloud.TranslationAfterCancellation
endif
# 早期补丁的已知差异由具名用例单独复现。
FOURTH_LANE_FILTER := $(if $(filter-out v1,$(TOPIC_VERSION)),:TransformPclCompatibility.*)
NUMERIC_ORDER_FILTER := $(if $(filter-out v1 v2,$(TOPIC_VERSION)),:TransformNumericOrder.*)
TEST_FILTER ?= $(NATIVE_FILTER):TransformPointCloud.*$(FOURTH_LANE_FILTER)$(NUMERIC_ORDER_FILTER)
TEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected \
  $(call sh_quote,--gtest_filter=$(TEST_FILTER))

.PHONY: list-tests verify list-benches perf-build perf-check perf-asm
list-tests:
	@printf '%s\n' $(foreach source,$(PROGRAM_SOURCES),$(call sh_quote,$(source)))

verify: export PCL_TRANSFORM_SCAN := $(TEST_SCAN)
verify: build check-qemu
	$(call run_program,compiler-auto-vec,transform,$(TEST_ARGS))
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call run_program,rvv,transform,$(TEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

list-benches:
	@printf '%s\n' $(BENCHMARKS)

perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_$(BENCH) BENCH=$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

TOPIC_HELP := $(TOPIC_VERSION_HELP) \
  '  make verify TEST_FILTER=Suite.Case   Run a selected GoogleTest case' \
  '  make list-benches                    List public transform workloads' \
  '  make perf-build | make perf-check | make perf-asm   Build or inspect BENCH=$(BENCH)' \
  '  make check-board | make board-benchmark            Check or measure the physical board' \
  '  make report | make report-detail | make plot       Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir              Locate a board run'

include $(TOPIC_DIR)/perf/mk/board.mk
endif
