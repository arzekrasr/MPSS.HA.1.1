#==============================================================================
# SCONS Tool for Scripts Component Utilities.
#
# Copyright (c) 2015 by QUALCOMM Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#
# $Header: //components/rel/mcfg.mpss/8.1.1/build/tbc_mcfg.py#1 $
#
#==============================================================================

'''
Contains utility scripts for the scripts component.

'''
import os
def generate(env):
  #import pdb;pdb.set_trace()
  env.LoadToolScript('${BUILD_ROOT}/mcfg/build/mcfg_mbn_builder.py',)


def exists(env):
    return True
