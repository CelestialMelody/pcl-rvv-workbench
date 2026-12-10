# 生成主题声明的 PCL 构建副本。test、perf 和 board 使用各自的构建根。
# 主题声明候选补丁，以及用于识别接入源码的基线补丁。
# 说明见 doc/mirror/mk/pcl-overlay.mk.md。
ifneq ($(strip $(PCL_PATCH_FILES)),)
PATCH ?= patch
PCL_PATCH_TOOL := $(call tool_path,$(PATCH))
PCL_PATCH_INPUTS := $(wildcard $(addprefix $(PCL_SOURCE_ROOT)/,$(PCL_PATCH_FILES)))
PCL_BASE_PATCHES ?= $(PCL_PATCHES)
PCL_OVERLAY_COMMAND := $(TOPIC_BUILD_ROOT)/pcl-overlay.command
PCL_OVERLAY_SCRIPT := $(ROOT)/util/mk/prepare_pcl_overlay.py
prepare_pcl_overlay = $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(PCL_OVERLAY_SCRIPT)) \
  --tool $(call sh_quote,$(PCL_PATCH_TOOL)) --source $(call sh_quote,$(PCL_SOURCE_ROOT)) \
  --output $(call sh_quote,$(PCL_OVERLAY_ROOT)) \
  $(foreach p,$(PCL_PATCH_FILES),--file $(call sh_quote,$(p))) \
  $(foreach p,$(patsubst $(PCL_SOURCE_ROOT)/%,%,$(PCL_PATCH_INPUTS)),--copy $(call sh_quote,$(p))) \
  $(foreach p,$(PCL_BASE_PATCHES),--base $(call sh_quote,$(p))) \
  $(foreach p,$(PCL_PATCHES),--patch $(call sh_quote,$(p)))

.PHONY: check-pcl-patch
check-config: check-pcl-patch
check-pcl-patch:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/pcl-overlay) --tool PATCH $(call sh_quote,$(PCL_PATCH_TOOL)) \
	  $(foreach p,$(sort $(PCL_BASE_PATCHES) $(PCL_PATCHES) $(PCL_OVERLAY_SCRIPT)),--file topic-input $(call sh_quote,$(p)))

ifeq ($(DRY_RUN),1)
.PHONY: preview-pcl-overlay
build: preview-pcl-overlay
preview-pcl-overlay: check-config
	@$(RUN_COMMAND) --phase patch --label $(call sh_quote,$(TOPIC)/pcl-overlay) --dry-run -- $(prepare_pcl_overlay)
else
$(PCL_OVERLAY_COMMAND): FORCE | check-config
	@$(RECORD_COMMAND) --output $(call sh_quote,$@) -- $(prepare_pcl_overlay)

$(PCL_OVERLAY_FILES) &: $(PCL_OVERLAY_COMMAND) $(PCL_PATCH_INPUTS) \
  $(PCL_BASE_PATCHES) $(PCL_PATCHES) $(PCL_OVERLAY_SCRIPT) | check-config
	@$(RUN_COMMAND) --phase patch --label $(call sh_quote,$(TOPIC)/pcl-overlay) \
	  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/prepare-pcl-overlay.log) -- $(prepare_pcl_overlay)

$(foreach mode,$(BUILD_MODES),$(call objects,$(mode))): $(PCL_OVERLAY_FILES)
endif
endif
