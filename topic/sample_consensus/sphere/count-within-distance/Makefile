# 从工作台根运行 make help TOPIC=sample_consensus/sphere/count-within-distance。
# 编译 PCL 球模型和测试，转发性能检查、板卡采集及离线重绘。
# 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
SPHERE_CURRENT_VERSION := v5
TOPIC_VERSION ?= $(SPHERE_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(SPHERE_CURRENT_VERSION)
SPHERE_MODULE := sample_consensus/include
SPHERE_DECL := $(SPHERE_MODULE)/pcl/sample_consensus/sac_model_sphere.h
SPHERE_IMPL := $(SPHERE_MODULE)/pcl/sample_consensus/impl/sac_model_sphere.hpp
TOPIC_VERSION_FILES := $(SPHERE_DECL) $(SPHERE_IMPL)
include $(ROOT)/mk/topic-version.mk

# 只在 V5 重放后追加分组补丁，保持原版本目录和普通模式的头搜索顺序。
ifneq ($(origin SPHERE_LMUL),undefined)
ifneq ($(TOPIC_VERSION),v5)
$(error SPHERE_LMUL requires TOPIC_VERSION=v5)
endif
endif
SPHERE_LMUL ?= m2
ifeq ($(SPHERE_LMUL),m1)
ifneq ($(filter board-benchmark report report-detail print-run-id print-run-dir plot,$(MAKECMDGOALS)),)
$(error SPHERE_LMUL=m1 requires the three-program lmul targets)
endif
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/m1
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/m1
PCL_PATCH_FILES += common/include/pcl/rvv_point_traits.h common/include/pcl/impl/rvv_point_load.hpp
PCL_PATCHES += $(TOPIC_PATCH_ROOT)/v5/m1/group.patch
else ifneq ($(SPHERE_LMUL),m2)
$(error SPHERE_LMUL must be m1 or m2)
endif

SPHERE_OVERLAY = $(if $(TOPIC_PATCH_VERSION),-I$(call sh_quote,$(PCL_OVERLAY_ROOT)/$(SPHERE_MODULE)))
ifeq ($(SPHERE_LMUL),m1)
SPHERE_OVERLAY += -I$(call sh_quote,$(PCL_OVERLAY_ROOT)/common/include)
endif
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__ -DPCL_NO_PRECOMPILE
override MODE_FLAGS_rvv = -D__RVV10__ -DPCL_NO_PRECOMPILE $(SPHERE_OVERLAY)

COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
EIGEN_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3
BOOST_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/boost/include
SPHERE_INCLUDES := $(PCL_SOURCE_ROOT)/$(SPHERE_MODULE) $(COMMON_HEADERS) $(PCL_HEADERS) $(EIGEN_HEADERS) $(BOOST_HEADERS)
SPHERE_FILES := $(addprefix $(PCL_SOURCE_ROOT)/,$(TOPIC_VERSION_FILES)) \
  $(PCL_HEADERS)/pcl/pcl_config.h $(EIGEN_HEADERS)/Eigen/Core $(BOOST_HEADERS)/boost/version.hpp
ifneq ($(filter rvv,$(BUILD_MODES)),)
SPHERE_FILES += $(addprefix $(COMMON_HEADERS)/pcl/,rvv_point_traits.h rvv_point_load.h impl/rvv_point_load.hpp)
endif

PROGRAM_NAME := test_sphere_count
ifeq ($(PROGRAM_NAME),bench_count)
include $(TOPIC_DIR)/perf/mk/bench.mk
else
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
TEST_ROOT := $(PCL_SOURCE_ROOT)/test
TEST_LIB_DIRS := $(PCL_LIB_DIR) $(DEPENDENCY_INSTALL_ROOT)/flann/lib $(DEPENDENCY_INSTALL_ROOT)/lz4/lib
empty :=
space := $(empty) $(empty)
SPHERE_CASE_SOURCES := $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
ifeq ($(filter v1 v2,$(TOPIC_VERSION)),)
# 早期向量版本在已注册但不能向量读取的点型上触发助手的编译期断言。
SPHERE_CASE_SOURCES += $(sort $(wildcard $(TOPIC_DIR)/test/src/case/guard/*.cpp))
endif
PROGRAM_SOURCES := $(TEST_ROOT)/sample_consensus/test_sample_consensus_quadric_models.cpp \
  $(SPHERE_CASE_SOURCES)
TOPIC_INCLUDE_DIRS := $(SPHERE_INCLUDES) $(TEST_ROOT)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(SPHERE_FILES) $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest.so \
  $(addprefix $(PCL_LIB_DIR)/libpcl_,$(addsuffix .so,sample_consensus search octree kdtree common)) \
  $(DEPENDENCY_INSTALL_ROOT)/flann/lib/libflann_cpp.so $(DEPENDENCY_INSTALL_ROOT)/lz4/lib/liblz4.so
TOPIC_LDLIBS := $(call sh_quote,$(GTEST_ROOT)/lib/libgtest.so) \
  $(call sh_quote,$(PCL_LIB_DIR)/libpcl_sample_consensus.so) $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) \
  $(foreach dir,$(TEST_LIB_DIRS),-Xlinker -rpath-link -Xlinker $(call sh_quote,$(dir))) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(GTEST_ROOT)/lib:$(subst $(space),:,$(TEST_LIB_DIRS))
ifeq ($(TOPIC_VERSION),v1)
override MODE_FLAGS_rvv += -DSPHERE_COUNT_EXPECT_V1
endif
ifneq ($(filter v1 v2 v3,$(TOPIC_VERSION)),)
# 历史用例保留从 x 平方开始累加的计数，当前版本与普通模式共用预期值。
override MODE_FLAGS_rvv += -DSPHERE_COUNT_X_FIRST
endif
endif

include $(ROOT)/mk/topic.mk

ifneq ($(PROGRAM_NAME),bench_count)
SPHERE_RVV_BOUNDARY := SampleConsensusModelSphere.RVVCountMatchesStandardNearOuterBoundary
SPHERE_NATIVE := SampleConsensusModelSphere.RANSAC:SampleConsensusModelSphere.SIMD_countWithinDistance:SampleConsensusModelSphere.CountWithinDistanceIndexedSubset
# V1 至 V3 用工作台的旧预期复现求和差异。V4 起另查与普通计数的一致性。
ifeq ($(filter v0 v1 v2 v3,$(TOPIC_VERSION)),)
SPHERE_NATIVE := $(SPHERE_NATIVE):$(SPHERE_RVV_BOUNDARY)
endif
TEST_FILTER ?= $(SPHERE_NATIVE):SphereCount.*
TEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected \
  $(call sh_quote,--gtest_filter=$(TEST_FILTER))

.PHONY: verify list-tests
list-tests:
	@printf '%s\n' $(foreach source,$(PROGRAM_SOURCES),$(call sh_quote,$(source)))

verify: build check-qemu
ifneq ($(TEST_FILTER),$(SPHERE_RVV_BOUNDARY))
	$(call run_program,compiler-auto-vec,sphere-count,$(TEST_ARGS))
else ifeq ($(TOPIC_VERSION),v0)
	$(error $(SPHERE_RVV_BOUNDARY) requires an RVV build)
endif
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call run_program,rvv,sphere-count,$(TEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

.PHONY: perf-build perf-check perf-asm
perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_count RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

TOPIC_HELP := $(TOPIC_VERSION_HELP) \
  '  make verify TEST_FILTER=Suite.Case                  Run a named sphere test' \
  '  make perf-build | make perf-check | make perf-asm   Build or inspect the count benchmark' \
  '  make check-board | make board-benchmark             Check or measure the physical board' \
  '  make report | make report-detail | make plot        Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir               Locate a board run'

include $(TOPIC_DIR)/perf/mk/board.mk
include $(TOPIC_DIR)/perf/mk/lmul.mk
endif
