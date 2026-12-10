# 根 Make 通过这些目标采集、查询和重绘一个 BENCH 的板卡批次。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk.md。
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = $(TOPIC_PYTHON) $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) \
  $(call sh_quote,$(TOPIC)) $(call sh_quote,$(BENCH)) $(call sh_quote,$(COUNT_VERSION))
board_store = --root $(call sh_quote,$(call root_path,$(LOG_ROOT))/$(TOPIC))
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(call root_path,$(LOG_ROOT))/$(TOPIC)/$(RUN_ID)/board/build
board_library = $(PCL_LIB_DIR)/libpcl_common.so.1.15

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark:
ifeq ($(COUNT_VERSION),v0)
	@$(PRINT_STATUS) fail config $(call sh_quote,$(TOPIC)/board) --detail 'choose an RVV patch version or pcl for paired sampling'
	@exit 2
else
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_$(BENCH) BENCH=$(BENCH) \
	  RUN_ID=$(call sh_quote,$(RUN_ID)) check-config
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/board) --file PCL_COMMON $(call sh_quote,$(board_library))
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory perf-asm BENCH=$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) \
	  BUILD_ROOT=$(call sh_quote,$(board_build_root)) COUNT_BOARD_BUILD_LOG=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) \
	  $(board_connection) $(board_plan) --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(COUNT_VERSION)/perf/$(BENCH)) \
	  --library $(call sh_quote,$(board_library)) $(PREVIEW_OPTION)
endif

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(filter $(COUNT_CURRENT_VERSION) pcl,$(COUNT_VERSION)),$(PUBLISH_REPORT_OPTION))

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
