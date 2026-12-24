# 从根运行 make check-board 或 make board-benchmark TOPIC=common/rvv-math/log BENCH=log。
# 使用本机 SSH 和主题采样参数，生成按轮样本、汇总、反汇编和报告。
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) $(BENCH)
board_topic = $(if $(filter logf,$(BENCH)),common/rvv-math/logf,$(TOPIC))
board_store = --root $(call sh_quote,$(call root_path,$(LOG_ROOT))/$(board_topic))
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(call root_path,$(LOG_ROOT))/$(TOPIC)/$(RUN_ID)/board/build

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(BOARD_GUARD) $(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) check-config
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) perf-asm \
	  RUN_ID=$(call sh_quote,$(RUN_ID)) BUILD_ROOT=$(call sh_quote,$(board_build_root)) \
	  MATH_BOARD_BUILD_LOG=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@$(BOARD_GUARD) $(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) \
	  $(board_connection) $(board_plan) --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/perf/$(BENCH)) $(PREVIEW_OPTION)

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) $(PUBLISH_REPORT_OPTION)

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib

sample_file := $(value SAMPLE_FILE)
perf-summary:
	@if [[ -z $(call sh_quote,$(strip $(sample_file))) ]]; then \
	  $(PRINT_STATUS) fail summary $(TOPIC) --detail 'set SAMPLE_FILE=path/to/sample.jsonl'; exit 2; \
	fi
	@$(RUN_COMMAND) --phase summary --label $(TOPIC) $(PREVIEW_OPTION) --echo -- \
	  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) \
	  $(BENCH) summarize $(call sh_quote,$(call root_path,$(sample_file)))
# 文件说明见 doc/mirror/topic/common/rvv-math/log/perf/mk/board.mk.md。
