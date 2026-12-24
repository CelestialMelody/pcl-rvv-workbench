# 说明见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/mk/bench.mk.md。
# perf-check 和 perf-asm 在所选子主题构建，保留双模式依赖与反汇编。
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_distance.cpp
TOPIC_INCLUDE_DIRS += $(TOPIC_DIR)/perf/include
override CPPFLAGS += -DCIRCLE_BENCH='"$(BENCH)"'
ARGS := --check
asm: build
ifneq ($(DRY_RUN),1)
	@mkdir -p $(call sh_quote,$(TOPIC_LOG_ROOT))
	@set -e; $(foreach mode,$(BUILD_MODES),$(CROSS_PREFIX)objdump -Cd $(call binary,$(mode)) > $(TOPIC_LOG_ROOT)/bench-$(mode).asm;)
endif
