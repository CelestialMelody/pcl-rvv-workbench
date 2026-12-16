# 从工作台根管理实板采集及离线报告，按 TOPIC_VERSION 和 BENCH 选择批次。
# 文件说明见 doc/mirror/topic/common/transforms/transform-point-cloud/perf/mk/board.mk.md。
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) \
  $(call sh_quote,$(TOPIC)) $(call sh_quote,$(BENCH)) $(call sh_quote,$(TOPIC_VERSION))
board_log_root = $(call root_path,$(LOG_ROOT))/$(TOPIC)$(if $(filter-out v1,$(TOPIC_VERSION)),/$(TOPIC_VERSION))
board_store = --root $(call sh_quote,$(board_log_root))
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(board_log_root)/$(RUN_ID)/board/build
board_library = $(PCL_LIB_DIR)/libpcl_common.so.1.15

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark: check-paired-version
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/board) --file PCL_COMMON $(call sh_quote,$(board_library))
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) perf-asm \
	  BENCH=$(call sh_quote,$(BENCH)) RUN_ID=$(call sh_quote,$(RUN_ID)) \
	  BUILD_ROOT=$(call sh_quote,$(board_build_root)) TRANSFORM_BOARD_BUILD_LOG=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_connection) $(board_plan) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(TOPIC_VERSION)/perf/$(BENCH)) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --library $(call sh_quote,$(board_library)) $(PREVIEW_OPTION)

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(filter $(TRANSFORM_CURRENT_VERSION),$(TOPIC_VERSION)),$(PUBLISH_REPORT_OPTION))

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
