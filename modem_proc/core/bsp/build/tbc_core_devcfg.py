#==============================================================================
# SCONS Tool for Target-Specific Build Parameters.
#
# Copyright (c) 2009-2010 by Qualcomm Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#==============================================================================
#==============================================================================
#
#                        EDIT HISTORY FOR MODULE
#
# $Header: //components/rel/core.mpss/10.0/bsp/build/tbc_core_devcfg.py#1 $
#
# when       who    what, where, why
# -------    ---    -------------------------------------------
# 09/03/10   dlb'   Initial Revision
#==============================================================================
import xml.dom.minidom
import unicodedata


def generate(env):
   if env.PathExists('${BUILD_ROOT}/build/scripts/build_utils.py'):
      env.LoadToolScript('build_utils', toolpath = ['${BUILD_ROOT}/build/scripts'])
   env.Append(CPPDEFINES = [])

def exists(env):
    return env.Detect('tbc_core_devcfg')
