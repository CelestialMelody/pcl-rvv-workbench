# 用途：管理所选 xyz 读写程序的实板采集、离线报告与图。
# 输入：config/local.mk 的板卡连接与 CPU，perf/config/sampling.mk 的采样参数。
# 输出：每次尝试的样本、上下文、汇总、报告、图；历史运行按 RUN_ID 查阅。
# 使用：make check-board、make board-benchmark、make report、make report-detail、make plot。
# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/mk/board.mk.md
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) --version $(call sh_quote,$(TOPIC_VERSION))
board_store = --root $(call sh_quote,$(call root_path,$(LOG_ROOT))/$(TOPIC))
board_sizes = $(if $(strip $(BOARD_SIZES)),--sizes $(call sh_quote,$(BOARD_SIZES)), \
  --size-log2-range $(call sh_quote,$(BOARD_SIZE_LOG2_MIN)) $(call sh_quote,$(BOARD_SIZE_LOG2_MAX)))
board_plan = --benchmark $(call sh_quote,$(BENCH)) $(board_sizes) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
# 每次采样使用独占的构建根，另一批次的编译参数不会替换待部署程序。
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(call root_path,$(LOG_ROOT))/$(TOPIC)/$(RUN_ID)/board/build

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark: check-paired-version
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) perf-asm \
	  BENCH=$(call sh_quote,$(BENCH)) RUN_ID=$(call sh_quote,$(RUN_ID)) \
	  BUILD_ROOT=$(call sh_quote,$(board_build_root)) TOPIC_LOG_ROOT=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_connection) $(board_plan) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(TOPIC_VERSION)/perf) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) $(PREVIEW_OPTION)

report plot:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) $(PUBLISH_REPORT_OPTION)

report-detail:
	@$(board_cmd) report --detail $(board_store) $(board_use) $(PREVIEW_OPTION)

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib

print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use)
