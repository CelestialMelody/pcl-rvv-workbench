# V5 三程序对照。说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/mk/lmul.mk.md。
TOPIC_HELP += '  TOPIC_VERSION=v5 SPHERE_LMUL=m2|m1                 Replay V5 (default m2)' \
  '  make lmul-check | lmul-smoke | lmul-board | lmul-report | lmul-plot   Compare plain, m2 and m1' \
  '  make access-report | access-plot   Compare field-wise and segmented loads' \
  '  make access-report-detail | lmul-report-detail   Show paired rounds'

ifneq ($(filter lmul-% access-% count-history%,$(MAKECMDGOALS)),)
ifneq ($(TOPIC_VERSION)/$(SPHERE_LMUL),v5/m2)
$(error comparison targets require V5 with the default m2 and select both groups internally)
endif
endif

.PHONY: lmul-check lmul-smoke lmul-board lmul-report lmul-plot
lmul-check:
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_count study-check SPHERE_LMUL=m2 RUN_ID=$(call sh_quote,$(RUN_ID))
	@$(MAKE) --no-print-directory PROGRAM_NAME=bench_count study-check SPHERE_LMUL=m1 RUN_ID=$(call sh_quote,$(RUN_ID))
	@$(lmul_cmd) check --output $(call sh_quote,$(TOPIC_LOG_ROOT)) $(PREVIEW_OPTION)

lmul_cmd = env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/lmul.py)
lmul_root := $(call root_path,$(LOG_ROOT))/$(TOPIC)/v5/lmul
SPHERE_SAMPLES ?=
SPHERE_LOCK ?= $(ROOT)/build/jupiter-board-sampling.lock
lmul-board lmul-smoke: lmul-check
	@$(lmul_cmd) $(@:lmul-%=%) --build $(call sh_quote,$(TOPIC_BUILD_ROOT)) --output $(call sh_quote,$(lmul_root)/$(RUN_ID)) \
	  --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU)) \
	  --library $(call sh_quote,$(board_library)) --lock $(call sh_quote,$(SPHERE_LOCK)) $(PREVIEW_OPTION)

comparison_goals := lmul-report lmul-report-detail lmul-plot access-report access-report-detail access-plot
.PHONY: $(comparison_goals)
lmul-plot access-plot: export MPLCONFIGDIR ?= $(call root_path,$(BUILD_ROOT))/cache/matplotlib
lmul-plot access-plot: export SOURCE_DATE_EPOCH ?= 0
$(comparison_goals): kind = $(firstword $(subst -, ,$@))
$(comparison_goals):
	@$(CHECK_INPUTS) --label sphere/comparison --name RUN_ID $(call sh_quote,$(RUN_ID))
	@$(lmul_cmd) $(patsubst $(kind)-%,%,$@) --kind $(kind) \
	  $(if $(SPHERE_SAMPLES),--samples $(call sh_quote,$(SPHERE_SAMPLES))) \
	  --output $(call sh_quote,$(call root_path,$(LOG_ROOT))/$(TOPIC)/v5/$(kind)/$(RUN_ID)/analysis) \
	  $(if $(and $(filter %-plot,$@),$(filter 1,$(PUBLISH_REPORT))),--publish-report) $(PREVIEW_OPTION)

.PHONY: count-history count-history-plot
TOPIC_HELP += '  make count-history | count-history-plot   Replay archived two-program comparisons'
count-history-plot: export MPLCONFIGDIR ?= $(call root_path,$(BUILD_ROOT))/cache/matplotlib
count-history-plot: export SOURCE_DATE_EPOCH ?= 0
count-history count-history-plot:
	@$(CHECK_INPUTS) --label sphere/count --name RUN_ID $(call sh_quote,$(RUN_ID))
	@$(lmul_cmd) $@ --output $(call sh_quote,$(call root_path,$(LOG_ROOT))/$(TOPIC)/count-history/$(RUN_ID)) $(PREVIEW_OPTION)
