#===============================================================================
#
# SECUREMSM Libs
#
# GENERAL DESCRIPTION
#    build script
#
# Copyright (c) {2017-2021} Qualcomm Technologies, Inc.
# All Rights Reserved.
# Confidential and Proprietary - Qualcomm Technologies, Inc.
#
#-------------------------------------------------------------------------------
#
#  $Header: //components/rel/core.mpss/10.0/securemsm/cryptodrivers/prng/chipset/build/divar.SConscript#2 $
#  $DateTime: 2021/04/21 02:01:40 $
#  $Author: pwbldsvc $
#  $Change: 30229394 $
#                      EDIT HISTORY FOR FILE
#
#  This section contains comments describing changes made to the module.
#  Notice that changes are listed in reverse chronological order.
#
# when       who     what, where, why
# --------   ---     ---------------------------------------------------------
# 02-20-2017   Sahaj    Intial checkin for sdm845
#===============================================================================
import os
Import('env')
env = env.Clone()

# interface redirection
CHIPSETREDIRECTION = env['CHIPSET']

script_sconfname = None
if os.path.exists('../' + CHIPSETREDIRECTION + '/build/SConscript') :
   script_sconfname = '../' + CHIPSETREDIRECTION + '/build/SConscript'
else :
   print "Directory: {0} doesnot exist".format(script_sconfname)
   raise RuntimeError, "{0} - {1} does not exist".format(CHIPSETREDIRECTION, script_sconfname)

path = env.RealPath('${BUILD_ROOT}/core/securemsm/cryptodrivers/prng/chipset/build/')
DEL_FILES = [os.path.join(path,f) for f in os.listdir(path) if ('.SConscript' in f and CHIPSETREDIRECTION not in f)]

env.CleanPack(['SINGLE_IMAGE', 'CBSP_SINGLE_IMAGE',
      'MODEM_IMAGE',  'CBSP_MODEM_IMAGE',
      'APPS_IMAGE',   'CBSP_APPS_IMAGE',
      'QDSP6_SW_IMAGE', 'CBSP_QDSP6_SW_IMAGE',
      'MBA_CORE_SW'
     ], DEL_FILES)
#-------------------------------------------------------------------------------
# Load sub scripts
#-------------------------------------------------------------------------------
script_scon = None
script_scon = '../' + CHIPSETREDIRECTION + '/build'

env.SConscript(dirs=[script_scon], exports='env')
