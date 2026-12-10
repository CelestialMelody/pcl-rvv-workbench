# 用途：采集、查看或离线重绘 DOTMOD 的按轮配对结果。
# 输入：板卡配置、采样计划、当前交叉构建或已有运行编号。
# 输出：编译证据、板卡样本、报告和图件。
# 使用：在工作台根运行 make board-benchmark、make report 或 make plot TOPIC=recognition/dotmod。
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
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(TOPIC_VERSION)/perf) $(PREVIEW_OPTION)

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) $(PUBLISH_REPORT_OPTION)

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
