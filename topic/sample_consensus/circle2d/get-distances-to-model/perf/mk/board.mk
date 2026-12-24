# 说明见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/mk/board.mk.md。
include $(TOPIC_DIR)/perf/config/sampling.mk

board_cmd = env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/workflow.py) $(TOPIC_VERSION) $(BENCH) $(call sh_quote,$(ARCHIVE))
ARCHIVE ?= live
board_log_root = $(call root_path,$(LOG_ROOT))/$(TOPIC)/$(if $(filter live,$(ARCHIVE)),$(TOPIC_VERSION),archive-$(ARCHIVE))/$(BENCH)
board_store = --root $(call sh_quote,$(board_log_root))
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
board_connection = --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU))
board_use = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)))
board_build_root = $(call root_path,$(BUILD_ROOT))
board_build_log = $(board_log_root)/$(RUN_ID)/board/build
board_library = $(LIB)/libpcl_common.so.1.15

.PHONY: check-board board-benchmark report report-detail plot print-run-id print-run-dir
check-board:
	@$(board_cmd) check $(board_connection) $(PREVIEW_OPTION)

board-benchmark: check-paired-version
	@test $(call sh_quote,$(ARCHIVE)) = live || { echo 'Use normalize for recorded trials' >&2; exit 2; }
	@test "$(DRY_RUN)" = 1 || [[ $(call sh_quote,$(BOARD_LOCK)) = /* ]] || { echo 'BOARD_LOCK must be absolute' >&2; exit 2; }
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/board) --file PCL_COMMON $(call sh_quote,$(board_library))
	@$(board_cmd) begin $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_plan) $(PREVIEW_OPTION) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --install $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --deps $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT))
	@$(MAKE) --no-print-directory perf-asm RUN_ID=$(call sh_quote,$(RUN_ID)) \
	  BUILD_ROOT=$(call sh_quote,$(board_build_root)) BOARD_BUILD_LOG=$(call sh_quote,$(board_build_log)) || { \
	  rc=$$?; $(board_cmd) build-failed $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION); exit $$rc; }
	@flock $(call sh_quote,$(BOARD_LOCK)) $(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) $(board_connection) $(board_plan) \
	  --build-dir $(call sh_quote,$(board_build_root)/$(TOPIC)/$(TOPIC_VERSION)/perf/$(BENCH)) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) --library $(call sh_quote,$(board_library)) $(PREVIEW_OPTION)

.PHONY: normalize
normalize:
	@$(board_cmd) normalize $(board_store) --run-id $(call sh_quote,$(RUN_ID)) --sample $(call sh_quote,$(SAMPLE_FILE)) $(PREVIEW_OPTION)

report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(and $(filter live,$(ARCHIVE)),$(filter-out pcl,$(TOPIC_VERSION))),,$(PUBLISH_REPORT_OPTION))

plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
# 导出元数据使用固定日期，实际运行时间随批次记录保存。
plot: export SOURCE_DATE_EPOCH ?= 0

# 保留三方法历史样本的离线检查和重绘。
SERIES ?= scale
series_root = $(call root_path,$(LOG_ROOT))/$(TOPIC)/series
series_cmd = env PYTHONPATH=$(call sh_quote,$(ROOT)) $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/series.py)
series_args = --root $(call sh_quote,$(series_root)) --kind $(call sh_quote,$(SERIES)) --run-id $(call sh_quote,$(RUN_ID)) $(PREVIEW_OPTION)
.PHONY: series-report series-plot series-check
series-report series-plot series-check:
	@$(series_cmd) $@ $(series_args) $(if $(and $(filter series-plot,$@),$(filter 1,$(PUBLISH_REPORT))),--publish-report)

series-plot: export SOURCE_DATE_EPOCH := 0
series-plot: export MPLCONFIGDIR ?= $(ROOT)/build/cache/matplotlib
TOPIC_HELP += '  series-check | series-report | series-plot  RUN_ID=... SERIES=scale'
