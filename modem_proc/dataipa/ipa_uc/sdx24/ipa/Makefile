################################################################################
# Makefile to generate the IPA uC image
# usage: 
#        "c:\ipa_uc\<target>\ipa> make target=<target name>"
#        valid target names are sdx24
#        e.g: c:\ipa_uc\sdx24\ipa> make target=sdx24
# Output files are created under ../img folder
################################################################################

####################################################################################
# Based on the target that is being build, select the target proc name, 
# IPA version and the image name
# TARG_PROC:  is used to define the features that are enabled on a particular target. 
#             The TARG_PROC is added to CFLAGS through the -D directive. 
#             Refer inc/common/target_defs.h for the feature set
# IPA_VER:    IPA version specific header files (e.g msmhwio.h etc) are present under
#             inc/<IPA_VER> directory. The IPA_VER is added to the INC directive to
#             include appropriate IPA_VER folder for the target being built
####################################################################################

ifeq ($(target),sdx24)
TARG_PROC = SDX24
IPA_VER = IPA_4_0
else
$(error 'target' unspecified in make cmd. Valid targets are sdx24. e.g: make target=sdx24)
endif

# Default target: build image
.PHONY: default
default: image post-build

post-build:
	@echo '----: $(IMAGE).h'
	objcopy -O ihex $(BUILD_DIR)/$(IMAGE).elf $(BUILD_DIR)/$(IMAGE).hex
	perl ../tools/hex2c.pl $(BUILD_DIR)/$(IMAGE).hex > $(BUILD_DIR)/$(IMAGE).h
	python ../tools/c2EFSBin.py $(BUILD_DIR)/$(IMAGE).h

sim: image
	$(IU_TOOLS_BIN)/iu-sim obj/$(IMAGE).elf


ROOT_DIR:= .

# Image definition
IMAGE = ipa_uc

LINK_TARGET = $(ROOT_DIR)/inc/$(IPA_VER)/$(IMAGE)
include ../build/Make.setup

DEFINES += TARGET_$(TARGET)

# VUIC support
#DEFINES += HAL_HWIO_EXTERNAL

# flavor modules
INCLUDES += $(ROOT_DIR)/inc/$(IPA_VER)
INCLUDES += $(ROOT_DIR)/inc/common
# common modules
include $(ROOT_DIR)/src/Make.include

# OS support
include $(IU_COMMON_PATH)/core/Make.include

# Include image build rules
include $(IU_BUILD_PATH)/Make.image
