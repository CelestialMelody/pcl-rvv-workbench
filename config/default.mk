# 用途：可提交的主题构建默认值；本机覆盖放 config/local.mk。
# 输入：命令行或环境中的可选覆盖；输出：mk/env.mk 使用的配置变量。
# 使用：由根 Makefile 先读取，再读取本机覆盖。
# 文件说明：doc/mirror/config/default.mk.md
TOPIC ?= common/rvv-point-kernel
PCL_SOURCE ?= ../pcl-repos/pcl
PCL_INSTALL ?= env/pcl/install/rvv
DEPENDENCY_ROOT ?= env/dependency/install
CROSS_PREFIX ?= riscv64-unknown-linux-gnu-
PYTHON ?= $(if $(wildcard $(ROOT)/.venv/bin/python),$(ROOT)/.venv/bin/python,python3)
QEMU ?= qemu-riscv64
QEMU_CPU ?= rv64,v=true,vlen=256,elen=64
SYSROOT ?=
# 由板卡采集器显式传给远端，留空时沿用板端系统运行库。
export BOARD_GLIBC_ROOT ?=
BUILD_ROOT ?= build/topic
LOG_ROOT ?= log/topic
DRY_RUN ?= 0
PUBLISH_REPORT ?= 1

CXXFLAGS ?= -O3 -fPIC -fno-strict-aliasing -std=c++17
ARCH_FLAGS ?= -march=rv64gcv_zvl256b -mabi=lp64d -mrvv-vector-bits=zvl
EIGEN_FLAGS ?= -DEIGEN_RISCV64_USE_RVV10 -DEIGEN_RISCV64_DEFAULT_LMUL=2
