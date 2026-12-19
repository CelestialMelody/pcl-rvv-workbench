# 从工作台根运行 make help TOPIC=sample_consensus/plane/count-within-distance。
# 构建普通平面计数的模板副本与测试，提供完整公开入口的性能测量。
# 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
PLANE_CURRENT_VERSION := v3
TOPIC_VERSION ?= $(PLANE_CURRENT_VERSION)
TOPIC_VERSION_OPTIONS := v0 pcl
TOPIC_ADOPTED_PATCH_VERSION ?= $(PLANE_CURRENT_VERSION)
BENCH ?= identity
PLANE_BENCHES := identity ordered-subset shuffled-subset boundary-mixed axis-identity axis-adjacent-swap
ifneq ($(words $(BENCH)),1)
$(error BENCH must name exactly one of $(PLANE_BENCHES))
endif
ifeq ($(filter $(PLANE_BENCHES),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(PLANE_BENCHES))
endif
PLANE_MODULE := sample_consensus/include
PLANE_DECL := $(PLANE_MODULE)/pcl/sample_consensus/sac_model_plane.h
PLANE_IMPL := $(PLANE_MODULE)/pcl/sample_consensus/impl/sac_model_plane.hpp
TOPIC_VERSION_FILES := $(PLANE_DECL) $(PLANE_IMPL)
include $(ROOT)/mk/topic-version.mk

ifeq ($(TOPIC_VERSION),v0)
# 在构建副本恢复已接入前的两份普通头文件。
PCL_PATCH_FILES := $(TOPIC_VERSION_FILES)
PCL_BASE_PATCHES := $(sort $(wildcard $(TOPIC_PATCH_ROOT)/$(TOPIC_ADOPTED_PATCH_VERSION)/*.patch))
PCL_PATCHES :=
endif

PLANE_OVERLAY = $(if $(PCL_PATCH_FILES),-I$(call sh_quote,$(PCL_OVERLAY_ROOT)/$(PLANE_MODULE)))
override MODE_FLAGS_compiler-auto-vec = -U__RVV10__ -DPCL_NO_PRECOMPILE $(if $(filter v0,$(TOPIC_VERSION)),$(PLANE_OVERLAY))
override MODE_FLAGS_rvv = -D__RVV10__ -DPCL_NO_PRECOMPILE $(PLANE_OVERLAY)
# 与现行 PCL Release 一致，保留默认的乘加融合设置。
CXXFLAGS += -DNDEBUG
COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
EIGEN_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3
BOOST_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/boost/include
PLANE_INCLUDES := $(PCL_SOURCE_ROOT)/$(PLANE_MODULE) $(COMMON_HEADERS) $(PCL_HEADERS) $(EIGEN_HEADERS) $(BOOST_HEADERS)
PLANE_FILES := $(addprefix $(PCL_SOURCE_ROOT)/,$(TOPIC_VERSION_FILES)) \
  $(PCL_HEADERS)/pcl/pcl_config.h $(EIGEN_HEADERS)/Eigen/Core $(BOOST_HEADERS)/boost/version.hpp \
  $(PCL_LIB_DIR)/libpcl_common.so $(COMMON_HEADERS)/pcl/rvv_point_traits.h
ifneq ($(filter rvv,$(BUILD_MODES)),)
PLANE_FILES += $(addprefix $(COMMON_HEADERS)/pcl/,rvv_point_load.h impl/rvv_point_load.hpp)
endif

PROGRAM_NAME := test_plane_count
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
PROGRAM_SOURCES := $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
TOPIC_INCLUDE_DIRS := $(PLANE_INCLUDES) $(TOPIC_DIR)/test/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(PLANE_FILES) $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest_main.so $(GTEST_ROOT)/lib/libgtest.so
TOPIC_LDLIBS := $(call sh_quote,$(GTEST_ROOT)/lib/libgtest_main.so) \
  $(call sh_quote,$(GTEST_ROOT)/lib/libgtest.so) $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(GTEST_ROOT)/lib:$(PCL_LIB_DIR)
endif

include $(ROOT)/mk/topic.mk

ifneq ($(PROGRAM_NAME),bench_$(BENCH))
TEST_FILTER ?= PlaneCount.*
TEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected \
  $(call sh_quote,--gtest_filter=$(TEST_FILTER))

.PHONY: verify list-tests
list-tests:
	@printf '%s\n' $(foreach source,$(PROGRAM_SOURCES),$(call sh_quote,$(source)))

verify: build check-qemu
	$(call run_program,compiler-auto-vec,plane-count,$(TEST_ARGS))
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call run_program,rvv,plane-count,$(TEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

.PHONY: perf-build perf-check perf-asm
perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

TOPIC_HELP := $(TOPIC_VERSION_HELP) \
  '  make verify TEST_FILTER=PlaneCount.Case             Run a named plane count test' \
  '  BENCH=identity|ordered-subset|shuffled-subset|boundary-mixed|axis-identity|axis-adjacent-swap       Index distribution' \
  '  make perf-build | make perf-check | make perf-asm   Build or inspect the public count benchmark' \
  '  make check-board | make board-benchmark             Check or measure the physical board' \
  '  make report | make report-detail | make plot        Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir               Locate a board run'
include $(TOPIC_DIR)/perf/mk/board.mk
endif
