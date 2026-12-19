# 从根运行 make check-board、make board-benchmark 和离线报告命令。
# 输入为主题、BENCH 和采样参数，输出写入该 RUN_ID 的 board 目录。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/perf/mk/board.mk.md。
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = $(TOPIC_PYTHON) $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) \
  $(call sh_quote,$(TOPIC)) $(call sh_quote,$(BENCH)) $(SELECT_VERSION)
board_log_root = $(call root_path,$(LOG_ROOT))/$(TOPIC)$(if $(filter $(SELECT_PATCH_VERSIONS),$(SELECT_VERSION)),/versions)/$(SELECT_VERSION)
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

board-benchmark:
ifeq ($(SELECT_VERSION),v0)
	@$(PRINT_STATUS) fail config $(call sh_quote,$(TOPIC)/board) --detail 'choose an RVV candidate for paired sampling'
	@exit 2
else
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_$(BENCH) BENCH=$(BENCH) \
	  RUN_ID=$(call sh_quote,$(RUN_ID)) check-config
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/board) --file PCL_COMMON $(call sh_quote,$(board_library))
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory perf-asm BENCH=$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) \
	  BUILD_ROOT=$(call sh_quote,$(board_build_root)) SELECT_BOARD_BUILD_LOG=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) \
	  $(board_connection) $(board_plan) --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(SELECT_VERSION)/perf/$(BENCH)) \
	  --library $(call sh_quote,$(board_library)) $(PREVIEW_OPTION)
endif

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(filter $(SELECT_CURRENT_VERSION) pcl,$(SELECT_VERSION)),$(PUBLISH_REPORT_OPTION))

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
