# 用途：解析根目录、工具与公共命令位置，供主题规则使用。
# 输入：default.mk 和 local.mk 的配置；输出：实际路径及 shell 参数引用函数。
# 使用：由根 Makefile 在读取主题入口前包含。
# 文件说明：doc/mirror/mk/env.mk.md

# 路径字段统一以工作台根解析；可执行文件的简单名称交给 PATH。
root_path = $(if $(filter /%,$(1)),$(1),$(ROOT)/$(1))
tool_path = $(if $(findstring /,$(1)),$(call root_path,$(1)),$(1))
sh_quote = '$(subst ','"'"',$(1))'

PCL_SOURCE_ROOT := $(call root_path,$(PCL_SOURCE))
PCL_INSTALL_ROOT := $(call root_path,$(PCL_INSTALL))
DEPENDENCY_INSTALL_ROOT := $(call root_path,$(DEPENDENCY_ROOT))
SYSROOT_PATH := $(if $(strip $(SYSROOT)),$(call root_path,$(SYSROOT)))
TOPIC_BUILD_ROOT := $(call root_path,$(BUILD_ROOT))/$(TOPIC)
PCL_OVERLAY_ROOT = $(TOPIC_BUILD_ROOT)/pcl-overlay
# 离线查看时，省略编号表示最近一次板卡尝试。新采集单独生成编号。
REQUESTED_RUN_ID := $(RUN_ID)
RUN_ID ?= $(shell date -u +%Y%m%dT%H%M%S%N)
RUN_ID := $(RUN_ID)
TOPIC_LOG_ROOT := $(call root_path,$(LOG_ROOT))/$(TOPIC)/$(RUN_ID)

# 在主题填入默认值前保留调用方的版本选择。只给编号时列出该主题各版本的查询目录。
REQUESTED_VERSION_KEYS := $(foreach key,TOPIC_VERSION COUNT_VERSION SELECT_VERSION,$(if $($(key)),$(key)))
board_replay = $(if $(strip $(REQUESTED_RUN_ID)),--run-id $(call sh_quote,$(REQUESTED_RUN_ID)) \
  $(if $(filter $(1),$(REQUESTED_VERSION_KEYS)),,\
    $(foreach $(1),$(filter-out v0,$($(1)S)),--version-root $(call sh_quote,$($(1))) $(call sh_quote,$(board_log_root))))) \
  $(if $(and $(PUBLISH_REPORT_OPTION),$(2)),--publish-versions $(2))

# GNU Make 自带 CXX=g++；保留用户设置，否则采用交叉工具链前缀。
ifeq ($(origin CXX),default)
CXX := $(CROSS_PREFIX)g++
endif
CXX ?= $(CROSS_PREFIX)g++
CXX_CANDIDATE := $(call tool_path,$(CXX))
CXX_PATH := $(shell command -v $(call sh_quote,$(CXX_CANDIDATE)) 2>/dev/null)
CXX_EXECUTABLE := $(or $(CXX_PATH),$(CXX_CANDIDATE))
QEMU_EXECUTABLE := $(call tool_path,$(QEMU))
PYTHON_EXECUTABLE := $(call tool_path,$(PYTHON))

RUN_COMMAND := $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/command/run.py)
PRINT_STATUS := $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/command/status.py)
CHECK_INPUTS := $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/mk/check_inputs.py)
RECORD_COMMAND := $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/mk/record_command.py)

ifeq ($(DRY_RUN),0)
PREVIEW_OPTION :=
else ifeq ($(DRY_RUN),1)
PREVIEW_OPTION := --dry-run
else
$(error DRY_RUN must be 0 or 1)
endif

ifeq ($(PUBLISH_REPORT),1)
PUBLISH_REPORT_OPTION = $(if $(filter plot,$@),--publish-report)
else ifneq ($(PUBLISH_REPORT),0)
$(error PUBLISH_REPORT must be 0 or 1)
endif
