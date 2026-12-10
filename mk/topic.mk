# 用途：按主题声明逐文件编译 C++ 对象，再链接测试或性能程序。
# 输入：PROGRAM_NAME、PROGRAM_SOURCES、可选按模式源码、头目录与库。
# 输出：对象及其 .d/.command、程序及链接命令、完整执行日志。
# 使用：主题先声明参数，再包含本文件；验证入口由主题定义。
# 文件说明：doc/mirror/mk/topic.mk.md

binary = $(TOPIC_BUILD_ROOT)/$(1)/$(PROGRAM_NAME)
mode_sources = $(if $(filter undefined,$(origin PROGRAM_SOURCES_$(1))),$(PROGRAM_SOURCES),$(PROGRAM_SOURCES_$(1)))
source_key = $(basename $(notdir $(1)))
object = $(TOPIC_BUILD_ROOT)/$(1)/obj/$(call source_key,$(2)).o
objects = $(foreach source,$(call mode_sources,$(1)),$(call object,$(1),$(source)))
all_sources := $(sort $(foreach mode,$(BUILD_MODES),$(call mode_sources,$(mode))))
PCL_OVERLAY_FILES := $(addprefix $(PCL_OVERLAY_ROOT)/,$(PCL_PATCH_FILES))

# 对象目录按模式区分。每个模式内的源码文件名须唯一。
source_keys = $(foreach source,$(1),$(call source_key,$(source)))
define check_mode_sources
$(if $(strip $(2)),,$(error no source files for mode $(1)))
$(if $(filter $(words $(2)),$(words $(sort $(call source_keys,$(2))))),,$(error $(1) must have unique source basenames))
endef
$(foreach mode,$(BUILD_MODES),$(call check_mode_sources,$(mode),$(call mode_sources,$(mode))))

compile_command = $(call sh_quote,$(CXX_EXECUTABLE)) \
  $(CPPFLAGS) $(CXXFLAGS) $(ARCH_FLAGS) $(EIGEN_FLAGS) $(MODE_FLAGS_$(1)) \
  $(foreach p,$(TOPIC_INCLUDE_DIRS),-I$(call sh_quote,$(p))) \
  -MMD -MP -MF $(call sh_quote,$(call object,$(1),$(2)).d) \
  -MT $(call sh_quote,$(call object,$(1),$(2))) \
  -c $(call sh_quote,$(2)) -o $(call sh_quote,$(call object,$(1),$(2)))
link_command = $(call sh_quote,$(CXX_EXECUTABLE)) $(CXXFLAGS) $(ARCH_FLAGS) \
  $(foreach p,$(call objects,$(1)),$(call sh_quote,$(p))) \
  $(LDFLAGS) $(TOPIC_LDLIBS) -o $(call sh_quote,$(call binary,$(1)))

.PHONY: build check-config check-qemu FORCE
FORCE:

check-config:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)) \
	  --make-path ROOT $(call sh_quote,$(ROOT)) \
	  --make-path BUILD_ROOT $(call sh_quote,$(call root_path,$(BUILD_ROOT))) \
	  --make-path LOG_ROOT $(call sh_quote,$(call root_path,$(LOG_ROOT))) \
	  --name RUN_ID $(call sh_quote,$(RUN_ID)) \
	  --directory TOPIC_ROOT $(call sh_quote,$(ROOT)/topic/$(TOPIC)) \
	  --directory PCL_SOURCE $(call sh_quote,$(if $(strip $(PCL_SOURCE)),$(PCL_SOURCE_ROOT))) \
	  --directory PCL_INSTALL $(call sh_quote,$(PCL_INSTALL_ROOT)) \
	  --directory DEPENDENCY_ROOT $(call sh_quote,$(DEPENDENCY_INSTALL_ROOT)) \
	  --output BUILD_ROOT $(call sh_quote,$(call root_path,$(BUILD_ROOT))) \
	  --output LOG_ROOT $(call sh_quote,$(TOPIC_LOG_ROOT)) \
	  --tool CXX $(call sh_quote,$(CXX_EXECUTABLE)) \
	  $(foreach p,$(filter-out $(PCL_OVERLAY_FILES),$(all_sources)),--file PROGRAM_SOURCES $(call sh_quote,$(p))) \
	  $(foreach p,$(TOPIC_REQUIRED_FILES),--file topic-input $(call sh_quote,$(p)))

check-qemu:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/qemu) --tool QEMU $(call sh_quote,$(QEMU_EXECUTABLE))

ifeq ($(DRY_RUN),1)
build: check-config
	@$(foreach mode,$(BUILD_MODES),$(foreach source,$(call mode_sources,$(mode)),$(RUN_COMMAND) --phase build --label $(call sh_quote,$(TOPIC)/$(mode)/$(call source_key,$(source))) --dry-run -- $(call compile_command,$(mode),$(source));) $(RUN_COMMAND) --phase link --label $(call sh_quote,$(TOPIC)/$(mode)) --dry-run -- $(call link_command,$(mode));)
else
build: $(foreach mode,$(BUILD_MODES),$(call binary,$(mode)))
	@if [[ -d $(call sh_quote,$(TOPIC_LOG_ROOT)) ]]; then \
	  $(PRINT_STATUS) info build $(call sh_quote,$(TOPIC)) --path $(call sh_quote,$(TOPIC_LOG_ROOT)); \
	fi

# 每个编译单元独立记录命令和头依赖，编辑一个用例可复用其它对象。
define object_rule
$(call object,$(1),$(2)).command: FORCE | check-config
	@$(RECORD_COMMAND) --output $(call sh_quote,$(call object,$(1),$(2)).command) -- $(call compile_command,$(1),$(2))

$(call object,$(1),$(2)): $(call object,$(1),$(2)).command $(2) $(CXX_PATH) $(MAKEFILE_LIST) | check-config
	@$(RUN_COMMAND) --phase build --label $(call sh_quote,$(TOPIC)/$(1)/$(call source_key,$(2))) --log $(call sh_quote,$(TOPIC_LOG_ROOT)/compile-$(1)-$(call source_key,$(2)).log) -- $(call compile_command,$(1),$(2))
endef
$(foreach mode,$(BUILD_MODES),$(foreach source,$(call mode_sources,$(mode)),$(eval $(call object_rule,$(mode),$(source)))))

# 链接记录包括当前对象集合，裁剪用例后按新的集合生成驱动。
define link_rule
$(call binary,$(1)).command: FORCE | check-config
	@$(RECORD_COMMAND) --output $(call sh_quote,$(call binary,$(1)).command) -- $(call link_command,$(1))

$(call binary,$(1)): $(call binary,$(1)).command $(call objects,$(1)) $(CXX_PATH) $(TOPIC_REQUIRED_FILES) $(MAKEFILE_LIST) | check-config
	@$(RUN_COMMAND) --phase link --label $(call sh_quote,$(TOPIC)/$(1)) --log $(call sh_quote,$(TOPIC_LOG_ROOT)/link-$(1).log) -- $(call link_command,$(1))
endef
$(foreach mode,$(BUILD_MODES),$(eval $(call link_rule,$(mode))))

# 头依赖与产生它的编译上下文关联，一致时读取现有 .d。
dependency_file = $(if $(wildcard $(call object,$(1),$(2)).command),$(if $(shell $(RECORD_COMMAND) --check --output $(call sh_quote,$(call object,$(1),$(2)).command) -- $(call compile_command,$(1),$(2)) && printf current),$(call object,$(1),$(2)).d))
ifneq ($(filter-out help check-config check-qemu list-tests,$(MAKECMDGOALS)),)
-include $(foreach mode,$(BUILD_MODES),$(foreach source,$(call mode_sources,$(mode)),$(call dependency_file,$(mode),$(source))))
endif
endif

# $(1) 为模式，$(2) 为结果标签，$(3) 为程序参数。$(4) 为 log-only 时只保留完整日志。
define run_program
@sysroot=$(call sh_quote,$(SYSROOT_PATH)); \
if [[ -z "$$sysroot" ]]; then sysroot="$$($(call sh_quote,$(CXX_EXECUTABLE)) -print-sysroot)"; fi; \
[[ -n "$$sysroot" && -d "$$sysroot" ]] || { $(PRINT_STATUS) fail config SYSROOT --detail 'set SYSROOT in config/local.mk'; exit 2; }; \
$(RUN_COMMAND) --phase qemu --label $(call sh_quote,$(TOPIC)/$(1)/$(2)) $(PREVIEW_OPTION) $(if $(filter log-only,$(4)),,--echo) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/verify-$(1)-$(2).log) -- \
  $(call sh_quote,$(QEMU_EXECUTABLE)) -L "$$sysroot" -cpu $(call sh_quote,$(QEMU_CPU)) \
  -E PCL_WORKBENCH_QEMU=1 \
  $(if $(TOPIC_RUNTIME_LIBRARY_PATH),-E $(call sh_quote,LD_LIBRARY_PATH=$(TOPIC_RUNTIME_LIBRARY_PATH))) \
  $(call sh_quote,$(call binary,$(1))) $(3)
endef

include $(ROOT)/mk/pcl-overlay.mk
