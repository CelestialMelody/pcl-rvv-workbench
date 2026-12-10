# 用途：从工作台根选择主题并提供短命令。
# 输入：公共默认值、本机配置和 TOPIC；输出：所选主题的构建、验证或帮助。
# 使用：make help；make build；make verify TOPIC=common/rvv-point-kernel。
# 文件说明：doc/mirror/Makefile.md
SHELL := /bin/bash
.SHELLFLAGS := -eu -o pipefail -c
.DEFAULT_GOAL := help
.DELETE_ON_ERROR:
.NOTPARALLEL:

ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
include $(ROOT)/config/default.mk
-include $(ROOT)/config/local.mk
include $(ROOT)/mk/env.mk

# 可选择范围来自实际存在的主题入口，错误名称在读取主题前报告。
TOPIC_FILES := $(sort $(wildcard $(ROOT)/topic/*/*/Makefile $(ROOT)/topic/*/*/*/Makefile))
TOPIC_NAMES := $(patsubst $(ROOT)/topic/%/Makefile,%,$(TOPIC_FILES))
ifneq ($(words $(TOPIC)),1)
$(error TOPIC must name one topic; available: $(TOPIC_NAMES))
endif
ifneq ($(filter-out $(TOPIC_NAMES),$(TOPIC)),)
$(error unknown TOPIC '$(TOPIC)'; available: $(TOPIC_NAMES))
endif
include $(ROOT)/topic/$(TOPIC)/Makefile

.PHONY: help
help:
	@printf '%s\n' 'Topic: $(TOPIC)' \
	  '  make list-tests         List local runtime test files' \
	  '  make check-config       Check selected source, installation and tools' \
	  '  make build              Build the selected topic programs' \
	  '  make verify             Build and run topic correctness checks in QEMU' \
	  '  make verify DRY_RUN=1   Print compile/run commands without output files' \
	  $(TOPIC_HELP) \
	  '  make plot PUBLISH_REPORT=1   Export a public report and paper figures' \
	  'Configuration: config/local.mk; command-line assignments take priority.'
