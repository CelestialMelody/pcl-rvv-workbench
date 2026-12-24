# make verify TOPIC=sample_consensus/circle2d/select-within-distance。见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/Makefile.md
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
TOPIC_VERSION_FILES := sample_consensus/include/pcl/sample_consensus/sac_model_circle.h sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp
TOPIC_VERSION ?= pcl
TOPIC_ADOPTED_PATCH_VERSION := v1
include $(ROOT)/mk/topic-version.mk
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__ -DPCL_NO_PRECOMPILE
override MODE_FLAGS_rvv = -D__RVV10__ -DPCL_NO_PRECOMPILE $(if $(TOPIC_PATCH_VERSION),-I$(PCL_OVERLAY_ROOT)/sample_consensus/include)
LIB := $(PCL_INSTALL_ROOT)/lib
GT := $(DEPENDENCY_INSTALL_ROOT)/gtest
TOPIC_INCLUDE_DIRS := $(PCL_SOURCE_ROOT)/sample_consensus/include $(PCL_SOURCE_ROOT)/common/include $(PCL_INSTALL_ROOT)/include/pcl-1.15 $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3 $(DEPENDENCY_INSTALL_ROOT)/boost/include $(ROOT)/util/lib/cpp
TOPIC_REQUIRED_FILES := $(addprefix $(PCL_SOURCE_ROOT)/,$(TOPIC_VERSION_FILES)) $(LIB)/libpcl_common.so $(PCL_SOURCE_ROOT)/common/include/pcl/rvv_point_traits.h $(PCL_INSTALL_ROOT)/include/pcl-1.15/pcl/pcl_config.h
TOPIC_LDLIBS := $(LIB)/libpcl_common.so -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(LIB)
BENCHMARKS := ascending-10 ascending-50 ascending-90 local-10 local-50 local-90 shuffle-10 shuffle-50 shuffle-90
BENCH ?= shuffle-10
ifneq ($(words $(BENCH)),1)
$(error choose one BENCH from $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH)
endif
PROGRAM_NAME := test_circle_select
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
PROGRAM_SOURCES := $(TOPIC_DIR)/test/src/case/circle.cpp
ifeq ($(LARGE),1)
PROGRAM_SOURCES := $(TOPIC_DIR)/test/src/case/large.cpp
ifneq ($(NATIVE),1)
TEST_FILTER ?= Circle.OffsetOverflow
else
$(error LARGE and NATIVE require separate test drivers)
endif
endif
TOPIC_INCLUDE_DIRS += $(TOPIC_DIR)/test/include $(GT)/include $(PCL_SOURCE_ROOT)/test/include
TOPIC_REQUIRED_FILES += $(GT)/lib/libgtest.so
TOPIC_LDLIBS += $(GT)/lib/libgtest.so
TOPIC_RUNTIME_LIBRARY_PATH := $(GT)/lib:$(LIB)
TEST_FILTER ?= Circle.*
ifeq ($(NATIVE),1)
PROGRAM_SOURCES += $(PCL_SOURCE_ROOT)/test/sample_consensus/test_sample_consensus_quadric_models.cpp
TOPIC_LDLIBS += $(LIB)/libpcl_sample_consensus.so -Wl,-rpath-link,$(LIB):$(DEPENDENCY_INSTALL_ROOT)/flann/lib:$(DEPENDENCY_INSTALL_ROOT)/lz4/lib
TOPIC_RUNTIME_LIBRARY_PATH := $(TOPIC_RUNTIME_LIBRARY_PATH):$(DEPENDENCY_INSTALL_ROOT)/flann/lib:$(DEPENDENCY_INSTALL_ROOT)/lz4/lib
TEST_FILTER := Circle.*:SampleConsensusModelCircle2D.RANSAC
override MODE_FLAGS_compiler-auto-vec += -DCIRCLE_NATIVE
override MODE_FLAGS_rvv += -DCIRCLE_NATIVE
endif
ARGS := --gtest_fail_if_no_test_selected --gtest_filter=$(call sh_quote,$(TEST_FILTER))
endif
include $(ROOT)/mk/topic.mk
.PHONY: verify perf-check perf-build perf-asm asm
verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(PROGRAM_NAME),$(ARGS))
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call run_program,rvv,$(PROGRAM_NAME),$(ARGS))
endif
ifneq ($(PROGRAM_NAME),bench_$(BENCH))
.PHONY: list-tests
list-tests:
	@printf '%s\n' $(PROGRAM_SOURCES)
perf-check: goal := verify
perf-build: goal := build
perf-asm: goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_$(BENCH) RUN_ID=$(RUN_ID) $(goal)
TOPIC_HELP := $(TOPIC_VERSION_HELP) '  LARGE=1 | NATIVE=1  Run the offset test or add native RANSAC' '  BENCH=$(BENCH)  Choose from $(BENCHMARKS)' \
  '  verify TEST_FILTER=Circle.* | perf-check | perf-asm' \
  '  check-board | board-benchmark BOARD_LOCK=/absolute/path' \
  '  print-run-dir | report | report-detail | plot PUBLISH_REPORT=0 (RUN_ID=...)'
TOPIC_HELP += '  make normalize ARCHIVE=main SAMPLE_FILE=... RUN_ID=...  Import paired trials'
include $(TOPIC_DIR)/perf/mk/board.mk
endif
