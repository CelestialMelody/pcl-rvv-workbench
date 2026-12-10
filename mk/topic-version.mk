# 选择一个主题补丁版本，并给构建与日志分配独立目录。
# 主题先声明 TOPIC_VERSION_FILES，再包含本文件。用 make help TOPIC=... 查看版本入口。
# 说明见 doc/mirror/mk/topic-version.mk.md。
TOPIC_PATCH_ROOT := $(TOPIC_DIR)/patch
TOPIC_PATCH_VERSIONS := $(filter-out v0,$(patsubst $(TOPIC_PATCH_ROOT)/%/,%,$(wildcard $(TOPIC_PATCH_ROOT)/v*/)))
TOPIC_VERSION_OPTIONS ?= v0 pcl
TOPIC_VERSION ?= v1
TOPIC_VERSIONS := $(sort $(TOPIC_VERSION_OPTIONS) $(TOPIC_PATCH_VERSIONS))
ifneq ($(words $(TOPIC_VERSION)),1)
$(error TOPIC_VERSION must name one of $(TOPIC_VERSIONS))
endif
ifeq ($(filter $(TOPIC_VERSIONS),$(TOPIC_VERSION)),)
$(error unknown TOPIC_VERSION '$(TOPIC_VERSION)'; available: $(TOPIC_VERSIONS))
endif

TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/$(TOPIC_VERSION)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/$(TOPIC_VERSION)
TOPIC_VERSION_HELP := '  TOPIC_VERSION=$(TOPIC_VERSION)  Choose one of $(TOPIC_VERSIONS)'

ifeq ($(TOPIC_VERSION),v0)
override BUILD_MODES := compiler-auto-vec
else
override BUILD_MODES := compiler-auto-vec rvv
endif

TOPIC_PATCH_VERSION := $(filter $(TOPIC_PATCH_VERSIONS),$(TOPIC_VERSION))
ifneq ($(TOPIC_PATCH_VERSION),)
TOPIC_ADOPTED_PATCH_VERSION ?= v1
PCL_PATCH_FILES := $(TOPIC_VERSION_FILES)
PCL_BASE_PATCHES := $(sort $(wildcard $(TOPIC_PATCH_ROOT)/$(TOPIC_ADOPTED_PATCH_VERSION)/*.patch))
PCL_PATCHES := $(sort $(wildcard $(TOPIC_PATCH_ROOT)/$(TOPIC_PATCH_VERSION)/*.patch))
ifeq ($(strip $(PCL_PATCHES)),)
$(error TOPIC_VERSION '$(TOPIC_VERSION)' has no patch files)
endif
endif

.PHONY: check-paired-version
check-paired-version:
ifeq ($(TOPIC_VERSION),v0)
	@$(PRINT_STATUS) fail config $(call sh_quote,$(TOPIC)/board) --detail 'choose an RVV patch version or pcl for paired sampling'
	@exit 2
endif
