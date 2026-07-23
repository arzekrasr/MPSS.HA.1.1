################################################################################
# Makefile to generate the IPA uC image
# usage: 
#        "c:\ipa_uc\build> make target=<target name>"
#        valid target names are 9x35, 8994, 9x45, 9x55, 9x65
#        e.g: c:\ipa_uc\build> make target=9x35
# Output files are created under ../img/<target> folder
################################################################################

ifndef target
$(error ----- 'target' unspecified in make cmd. Valid targets are 9x35/8994/9x45/9x55/9x65. e.g: make target=9x35 -----)
endif

####################################################################################
# Based on the target that is being build, select the target proc name, 
# IPA version and the image name
# TARG_PROC:  is used to define the features that are enabled on a particular target. 
#             The TARG_PROC is added to CFLAGS through the -D directive. 
#             Refer inc/common/target_defs.h for the feature set
# IPA_VER:    IPA version specific header files (e.g msmhwio.h etc) are present under
#             inc/<IPA_VER> directory. The IPA_VER is added to the INC directive to
#             include appropriate IPA_VER folder for the target being built
# IMG_EXT:    The resultant uC image is in the form of a binary header file and the IMG_EXT
#             is appended to the output binary header file name. 
#             This will help the uC loader code to determine which uC image to load 
#             at run time -- Not used right now
####################################################################################

ifeq ($(target),9x35)
TARG_PROC = MDM9x35
IPA_VER = IPA_2_0
#IMG_EXT = tn

else ifeq ($(target),8994)
TARG_PROC = MSM8994
IPA_VER = IPA_2_1
#IMG_EXT = msm

else ifeq ($(target),8996)
TARG_PROC = MSM8996
IPA_VER = IPA_2_6
#IMG_EXT = msm

else ifeq ($(target),9x45)
TARG_PROC = MDM9x45
IPA_VER = IPA_2_5
#IMG_EXT = tn

else ifeq ($(target),9x55)
TARG_PROC = MDM9x55
IPA_VER = IPA_3_0
#IMG_EXT = tn

else ifeq ($(target),9x65)
TARG_PROC = MDM9x65
IPA_VER = IPA_3_5
#IMG_EXT = tn

else ifeq ($(target),50m)
TARG_PROC = SDX50
IPA_VER = IPA_3_5
#IMG_EXT = tn

else
$(error 'target' unspecified in make cmd. Valid targets are 9x35/8994/8996/9x45/9x55. e.g: make target=9x35)
endif


ROOTDIR=../
OUTDIR=../img/$(target)
CC=armcc
CD=armlink
CFLAGS= -c --thumb -Ospace --cpu=Cortex-M3 --no_rtti --no_exceptions --emit_frame_directives --split-sections -g --dwarf2 -D$(TARG_PROC)
LDFLAGS= --cpu=Cortex-M3 --bestdebug --remove --scatter=$(OUTDIR)/ipa_uc_mem.scl --map --list=IPA_UC.map --info=architecture,common,stack,unused,unusedsymbols,merge,sizes,summarysizes,totals
RM := rm -rf

INC=-I../inc/common -I../inc/$(IPA_VER) -I../src

SOURCES= \
../src/channelSM.cpp \
../src/cpu_comm.cpp \
../src/doorbell.cpp \
../src/eventSM.cpp \
../src/exceptions.cpp \
../src/main.cpp \
../src/misc.cpp \
../src/mmio.cpp \
../src/notif_mgr.cpp \
../src/qmb.cpp \
../src/ring.cpp \
../src/services.cpp \
../src/systick.cpp \
../src/ipa_power_collapse_uc.cpp \
../src/ipa_hw_common.cpp \
../src/debug_logging.cpp \
../src/mhi_cpu_comm.cpp \
../src/wdi_cpu_comm.cpp \
../src/wdi_tx_sm.cpp \
../src/wdi_ce_ring_sm.cpp \
../src/wdi_rx_sm.cpp \
../src/ipa_ucp.cpp \
../src/memcpy_mgr.cpp \
../src/zip_proc.cpp \
../src/ipa_if.cpp\
../src/gsi_mgr.cpp\

OBJS = \
../src/channelSM.o \
../src/cpu_comm.o \
../src/doorbell.o \
../src/eventSM.o \
../src/exceptions.o \
../src/main.o \
../src/misc.o \
../src/mmio.o \
../src/notif_mgr.o \
../src/qmb.o \
../src/ring.o \
../src/services.o \
../src/systick.o \
../src/ipa_power_collapse_uc.o \
../src/ipa_hw_common.o \
../src/debug_logging.o \
../src/mhi_cpu_comm.o\
../src/wdi_cpu_comm.o \
../src/wdi_tx_sm.o \
../src/wdi_ce_ring_sm.o \
../src/wdi_rx_sm.o \
../src/ipa_ucp.o \
../src/memcpy_mgr.o \
../src/zip_proc.o \
../src/ipa_if.o\
../src/gsi_mgr.o\

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all: | pre-build $(SOURCES) main-build

# Main-build Target
main-build: IPA_UC

# Tool invocations
IPA_UC: $(OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: ARM Linker'
	$(CD) $(LDFLAGS) $(OBJS) -o $(OUTDIR)/$@
	@echo 'Finished building target: $@'
	@echo ' '
	$(MAKE) --no-print-directory post-build

.cpp.o:
	$(CC) $(CFLAGS) $(INC) $< -o $@
.c.o:
	$(CC) $(CFLAGS) $(INC) $< -o $@


# Other Targets
clean:
	-$(RM) $(OBJS) $(OUTDIR)
	-@echo ' '

pre-build:
	@echo 'Cleaning old objs'
	$(MAKE) clean
	@echo 'Generate uC Mem Layout Scatter Loading File'
	mkdir -p $(OUTDIR)
	$(CC) $(INC) -E -c -o $(OUTDIR)/ipa_uc_mem.scl $(ROOTDIR)src/ipa_uc.scl

post-build:
	@echo 'Create intel-hex image and disassemble'
	fromelf --i32combined --output=$(OUTDIR)/IPA_UC.hex $(OUTDIR)/IPA_UC ; perl hex2c.pl $(OUTDIR)/IPA_UC.hex > $(OUTDIR)/ipa_hwp.h ; fromelf --cpu=Cortex-M3 --emit=code --interleave=source -o $(OUTDIR)/IPA_UC.dasm $(OUTDIR)/IPA_UC
	python $(ROOTDIR)build/c2EFSBin.py $(OUTDIR)/ipa_hwp.h
.PHONY: all clean dependents
.SECONDARY: pre-build main-build post-build