# 从根目录运行 make check-board、make board-benchmark、make report 或 make plot。
# 输入为 BENCH、版本及采样计划，输出为同一 RUN_ID 的板卡样本与报告。
# 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/mk/board.mk.md
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = $(TOPIC_PYTHON) $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) \
  $(call sh_quote,$(BENCH)) $(TOPIC_VERSION)
board_log_root = $(call root_path,$(LOG_ROOT))/$(TOPIC)/release-series/$(TOPIC_VERSION)
board_store = --root $(call sh_quote,$(board_log_root))
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(board_log_root)/$(RUN_ID)/board/build

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark: check-paired-version
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory perf-asm BENCH=$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) \
	  BUILD_ROOT=$(call sh_quote,$(board_build_root)) CLIP_BOARD_BUILD_LOG=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) \
	  $(board_connection) $(board_plan) --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(TOPIC_VERSION)/perf/$(BENCH)) $(PREVIEW_OPTION)

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(filter $(CLIP_CURRENT_VERSION),$(TOPIC_VERSION)),$(PUBLISH_REPORT_OPTION))

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
