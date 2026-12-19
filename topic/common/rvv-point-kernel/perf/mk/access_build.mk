# 矩阵、完整平面与真实近邻捕获程序的独立构建。
# 说明见 doc/mirror/topic/common/rvv-point-kernel/perf/mk/access_build.mk.md。
ifneq ($(TOPIC_VERSION),pcl)
$(error access experiments directly compile PCL_SOURCE with TOPIC_VERSION=pcl)
endif
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(PROGRAM_NAME).cpp
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/access/$(PROGRAM_NAME)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/access/$(PROGRAM_NAME)
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/perf/include $(ROOT)/util/lib/cpp $(PCL_INCLUDE_DIRS)
TOPIC_REQUIRED_FILES := $(PCL_REQUIRED_FILES)
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv := -D__RVV10__
PCL_LIB := $(PCL_INSTALL_ROOT)/lib
ifneq ($(filter bench_access_plane bench_access_sphere,$(PROGRAM_NAME)),)
ACCESS_COUNT_MODEL = $(patsubst bench_access_%,%,$(PROGRAM_NAME))
ifeq ($(PROGRAM_NAME),bench_access_sphere)
PROGRAM_SOURCES += $(PCL_SOURCE_ROOT)/sample_consensus/src/sac_model_sphere.cpp
endif
TOPIC_INCLUDE_DIRS := $(PCL_SOURCE_ROOT)/sample_consensus/include $(TOPIC_INCLUDE_DIRS)
TOPIC_REQUIRED_FILES += $(PCL_SOURCE_ROOT)/sample_consensus/include/pcl/sample_consensus/sac_model_$(ACCESS_COUNT_MODEL).h \
  $(PCL_SOURCE_ROOT)/sample_consensus/include/pcl/sample_consensus/impl/sac_model_$(ACCESS_COUNT_MODEL).hpp $(PCL_LIB)/libpcl_common.so
override MODE_FLAGS_compiler-auto-vec += -DPCL_NO_PRECOMPILE
override MODE_FLAGS_rvv += -DPCL_NO_PRECOMPILE $(if $(filter 1,$(ACCESS_PLANE_FIELDS)),-DACCESS_PLANE_FIELDS) $(if $(filter 1,$(ACCESS_SPHERE_FIELDS)),-DACCESS_SPHERE_FIELDS)
ifeq ($(PROGRAM_NAME),bench_access_plane)
override CXXFLAGS += -DNDEBUG
endif
TOPIC_LDLIBS := $(call sh_quote,$(PCL_LIB)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_LIB)
else ifeq ($(PROGRAM_NAME),capture_access_neighbors)
override BUILD_MODES := compiler-auto-vec
TOPIC_INCLUDE_DIRS := $(PCL_SOURCE_ROOT)/io/include $(PCL_SOURCE_ROOT)/kdtree/include \
  $(DEPENDENCY_INSTALL_ROOT)/flann/include $(DEPENDENCY_INSTALL_ROOT)/lz4/include $(TOPIC_INCLUDE_DIRS)
TRACE_LIB_DIRS := $(PCL_LIB) $(foreach d,boost flann lz4 zlib libpng,$(DEPENDENCY_INSTALL_ROOT)/$(d)/lib)
empty :=
space := $(empty) $(empty)
TOPIC_RUNTIME_LIBRARY_PATH := $(subst $(space),:,$(strip $(TRACE_LIB_DIRS)))
TOPIC_REQUIRED_FILES += $(addprefix $(PCL_LIB)/libpcl_,io.so kdtree.so common.so)
TOPIC_LDLIBS := $(foreach d,$(TRACE_LIB_DIRS),-Xlinker -rpath-link -Xlinker $(call sh_quote,$(d))) \
  $(call sh_quote,$(PCL_LIB)/libpcl_io.so) $(call sh_quote,$(PCL_LIB)/libpcl_kdtree.so) $(call sh_quote,$(PCL_LIB)/libpcl_common.so) -pthread -lm
endif
include $(ROOT)/mk/topic.mk
NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump

.PHONY: verify asm capture
verify: build check-qemu
ifneq ($(PROGRAM_NAME),capture_access_neighbors)
	$(call run_program,compiler-auto-vec,access,--check)
	$(call run_program,rvv,access,--check)
	@$(PRINT_STATUS) pass verify $(PROGRAM_NAME)
endif

asm: build
	@$(if $(filter 1,$(DRY_RUN)),$(RUN_COMMAND) --phase asm --label access --dry-run --,) $(PYTHON_EXECUTABLE) -B $(TOPIC_DIR)/perf/util/inspect_access.py \
	  --nm $(call sh_quote,$(NM)) --objdump $(call sh_quote,$(OBJDUMP)) \
	  --kind $(call sh_quote,$(if $(ACCESS_COUNT_MODEL),$(ACCESS_COUNT_MODEL),matrix)) \
	  --ordinary $(call sh_quote,$(call binary,compiler-auto-vec)) --rvv $(call sh_quote,$(call binary,rvv)) \
	  --plane-fields $(if $(filter 1,$(ACCESS_PLANE_FIELDS) $(ACCESS_SPHERE_FIELDS)),1,0) --out $(call sh_quote,$(TOPIC_LOG_ROOT)/asm)

TRACE_PCD ?= $(PCL_SOURCE_ROOT)/test/milk.pcd
TRACE_FILE ?= $(TOPIC_LOG_ROOT)/neighbors.bin
capture: build check-qemu
ifeq ($(DRY_RUN),0)
	@mkdir -p $(call sh_quote,$(dir $(TRACE_FILE)))
endif
	@sysroot=$(call sh_quote,$(SYSROOT_PATH)); if [[ -z "$$sysroot" ]]; then sysroot="$$($(call sh_quote,$(CXX_EXECUTABLE)) -print-sysroot)"; fi; \
	  $(RUN_COMMAND) --phase qemu --label capture-neighbors --echo $(PREVIEW_OPTION) \
	  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/capture.log) -- \
	  $(call sh_quote,$(QEMU_EXECUTABLE)) -L "$$sysroot" -cpu $(call sh_quote,$(QEMU_CPU)) \
	  -E $(call sh_quote,LD_LIBRARY_PATH=$(TOPIC_RUNTIME_LIBRARY_PATH)) \
	  $(call sh_quote,$(call binary,compiler-auto-vec)) $(call sh_quote,$(TRACE_PCD)) $(call sh_quote,$(TRACE_FILE))
