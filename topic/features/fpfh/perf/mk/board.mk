# 用途：从根目录管理 FPFH 采样、报告与离线重绘。
# 输入：采样计划、板卡配置和当前性能二进制及支撑库。
# 输出：按运行编号保存的编译记录、原始样本、统计、报告和图。
# 使用：make check-board、make board-benchmark、make report 或 make plot TOPIC=features/fpfh。
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) $(call sh_quote,$(TOPIC_VERSION))
board_store = --root $(call sh_quote,$(call root_path,$(LOG_ROOT))/$(TOPIC))
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(call root_path,$(LOG_ROOT))/$(TOPIC)/$(RUN_ID)/board/build

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark: check-paired-version
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) perf-asm \
	  RUN_ID=$(call sh_quote,$(RUN_ID)) BUILD_ROOT=$(call sh_quote,$(board_build_root)) \
	  TOPIC_LOG_ROOT=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) \
	  $(board_connection) $(board_plan) --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(TOPIC_VERSION)/perf) \
	  $(foreach lib,$(FPFH_RUNTIME_LIBS),--library $(call sh_quote,$(lib))) $(PREVIEW_OPTION)

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(filter $(FPFH_CURRENT_VERSION),$(TOPIC_VERSION)),$(PUBLISH_REPORT_OPTION))

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
