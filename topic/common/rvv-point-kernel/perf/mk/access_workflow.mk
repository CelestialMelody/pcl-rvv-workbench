# Opt-in study commands. The four historical BENCH values retain their own entry.
# 说明见 doc/mirror/topic/common/rvv-point-kernel/perf/mk/access_workflow.mk.md。
ACCESS_PROGRAM ?= bench_access_matrix
ifeq ($(filter $(ACCESS_PROGRAM),$(ACCESS_PROGRAMS)),)
$(error unknown ACCESS_PROGRAM '$(ACCESS_PROGRAM)')
endif
.PHONY: access-build access-check access-asm access-trace access-plan access-prepare access-benchmark access-report access-plot access-summary access-repeat-prepare access-archive access-tests
access-build: access_goal := build
access-check: access_goal := verify
access-asm: access_goal := asm
access-build access-check access-asm:
	@$(MAKE) --no-print-directory PROGRAM_NAME=$(call sh_quote,$(ACCESS_PROGRAM)) RUN_ID=$(call sh_quote,$(RUN_ID)) $(access_goal)
access-trace:
	@$(MAKE) --no-print-directory PROGRAM_NAME=capture_access_neighbors RUN_ID=$(call sh_quote,$(RUN_ID)) capture

ACCESS_TOOL := $(TOPIC_DIR)/perf/util/access_experiment.py
ACCESS_PREVIEW = $(if $(filter 1,$(DRY_RUN)),$(RUN_COMMAND) --phase preview --label access --dry-run --,)
ACCESS_PLAN ?= $(TOPIC_LOG_ROOT)/access-plan.json
ACCESS_PREPARED ?= $(TOPIC_LOG_ROOT)/access-prepared.json
ACCESS_KIND ?= matrix
ACCESS_PART ?= all
ACCESS_LOCK ?= $(ROOT)/build/jupiter-board-sampling.lock
ACCESS_BINARY_ROOT ?= $(call root_path,$(BUILD_ROOT))/$(TOPIC)/pcl/access/$(ACCESS_PROGRAM)
ACCESS_RUN ?= $(TOPIC_LOG_ROOT)/access-run
access-plan:
	@$(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B $(ACCESS_TOOL) plan --kind $(ACCESS_KIND) --output $(call sh_quote,$(ACCESS_PLAN)) $(if $(ACCESS_TRACE),--trace $(call sh_quote,$(ACCESS_TRACE))) $(if $(filter 1,$(ACCESS_INCLUDE_INDEXED)),--include-indexed)
access-prepare:
	@sysroot=$(call sh_quote,$(SYSROOT_PATH)); if [[ -z "$$sysroot" ]]; then sysroot="$$($(call sh_quote,$(CXX_EXECUTABLE)) -print-sysroot)"; fi; \
	  $(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B $(ACCESS_TOOL) prepare --kind $(ACCESS_KIND) --plan $(call sh_quote,$(ACCESS_PLAN)) \
	  --binary-root $(call sh_quote,$(ACCESS_BINARY_ROOT)) $(if $(ACCESS_FIELDS_BINARY),--fields-binary $(call sh_quote,$(ACCESS_FIELDS_BINARY))) \
	  --prepared $(call sh_quote,$(ACCESS_PREPARED)) --qemu $(call sh_quote,$(QEMU_EXECUTABLE)) --sysroot "$$sysroot" \
	  --qemu-cpu $(call sh_quote,$(QEMU_CPU)) --nm $(call sh_quote,$(CROSS_PREFIX)nm) --objdump $(call sh_quote,$(CROSS_PREFIX)objdump) \
	  --pcl $(call sh_quote,$(PCL_SOURCE_ROOT)) $(if $(ACCESS_FIELDS_SOURCE),--fields-source $(call sh_quote,$(ACCESS_FIELDS_SOURCE))) \
	  $(if $(ACCESS_TRACE),--trace $(call sh_quote,$(ACCESS_TRACE))) $(if $(filter plane sphere,$(ACCESS_KIND)),--library $(call sh_quote,$(PCL_INSTALL_ROOT)/lib/libpcl_common.so.1.15)) \
	  $(if $(ACCESS_PRIOR_MANIFEST),--prior-manifest $(call sh_quote,$(ACCESS_PRIOR_MANIFEST)))
access-repeat-prepare:
	@$(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B $(ACCESS_TOOL) prepare-repeat --parent $(call sh_quote,$(ACCESS_PARENT_PREPARED)) \
	  --plan $(call sh_quote,$(ACCESS_REPEAT_PLAN)) --prepared $(call sh_quote,$(ACCESS_PREPARED))
access-benchmark:
	@$(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B $(ACCESS_TOOL) collect --prepared $(call sh_quote,$(ACCESS_PREPARED)) --part $(ACCESS_PART) \
	  --run $(call sh_quote,$(ACCESS_RUN)) --run-id $(call sh_quote,$(RUN_ID)) \
	  --target $(call sh_quote,$(BOARD_TARGET)) --cpu $(call sh_quote,$(BOARD_CPU)) --lock $(call sh_quote,$(ACCESS_LOCK))
access-report:
	@$(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B $(ACCESS_TOOL) report --run $(call sh_quote,$(ACCESS_RUN)) $(if $(ACCESS_REPORT_PREPARED),--prepared $(call sh_quote,$(ACCESS_REPORT_PREPARED)))
access-plot:
	@$(ACCESS_PREVIEW) env PUBLISH_REPORT=$(PUBLISH_REPORT) $(PYTHON_EXECUTABLE) -B $(ACCESS_TOOL) plot --run $(call sh_quote,$(ACCESS_RUN)) $(if $(ACCESS_REPORT_PREPARED),--prepared $(call sh_quote,$(ACCESS_REPORT_PREPARED)))
ACCESS_SUMMARY_ROOT ?= $(TOPIC_LOG_ROOT)/access-summary
access-tests:
	@$(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B -m unittest discover -s $(call sh_quote,$(TOPIC_DIR)/perf/test) -v
access-archive:
	@$(ACCESS_PREVIEW) $(PYTHON_EXECUTABLE) -B $(TOPIC_DIR)/perf/util/access_archive.py \
	  --prior $(call sh_quote,$(ACCESS_PRIOR_STAGE)) --output $(call sh_quote,$(ACCESS_SUMMARY_ROOT))
access-summary:
	@$(ACCESS_PREVIEW) env PUBLISH_REPORT=$(PUBLISH_REPORT) $(PYTHON_EXECUTABLE) -B $(TOPIC_DIR)/perf/util/access_results.py \
	  $(if $(ACCESS_MATRIX_PREPARED),--matrix $(call sh_quote,$(ACCESS_MATRIX_PREPARED))) \
	  $(if $(ACCESS_PLANE_PREPARED),--plane $(call sh_quote,$(ACCESS_PLANE_PREPARED))) \
	  $(if $(ACCESS_SPHERE_PREPARED),--sphere $(call sh_quote,$(ACCESS_SPHERE_PREPARED))) \
	  $(foreach p,$(ACCESS_REPEAT_PREPARED),--repeat-prepared $(call sh_quote,$(p))) \
	  $(foreach r,$(ACCESS_RUNS),--run $(call sh_quote,$(r))) $(foreach r,$(ACCESS_REPEAT_RUNS),--repeat-run $(call sh_quote,$(r))) --output $(call sh_quote,$(ACCESS_SUMMARY_ROOT)) \
	  $(if $(filter 1,$(ACCESS_PLOT)),--plot)
ifneq ($(strip $(ACCESS_PRIOR_STAGE)),)
	@$(MAKE) --no-print-directory access-archive ACCESS_SUMMARY_ROOT=$(call sh_quote,$(ACCESS_SUMMARY_ROOT))
endif
TOPIC_HELP += '  make access-build | access-check | access-asm   Build and check the point access study' \
  '  make access-trace         Capture actual PCL nearest-neighbor IDs' \
  '  make access-plan | access-prepare | access-benchmark   Plan, verify and collect the matrix' \
  '  make access-report | access-plot PUBLISH_REPORT=0       Replay an isolated study'
TOPIC_HELP += '  make access-summary   Validate all selected prepared plans and repeat plans' \
  '  make access-archive   Check the archived first-round runs separately' \
  '  make access-tests     Run host-side summary and board protocol tests'
