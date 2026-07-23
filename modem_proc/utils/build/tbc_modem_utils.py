#==============================================================================
# SCONS Tool for Target-Specific Build Parameters.
#
# Copyright (c) 2018 by Qualcomm Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#==============================================================================
#==============================================================================
#
#                        EDIT HISTORY FOR MODULE
#
# $Header: //components/rel/utils.mpss/5.4/build/tbc_modem_utils.py#1 $
#
# when       who    what, where, why
# -------    ---    -------------------------------------------
# 09/03/10   dlb    Initial Revision
#==============================================================================

import sys

#=====================================================================
# Global data
#=====================================================================

image_env = None


#=====================================================================
# exists()
#=====================================================================
def exists(env):
    return env.Detect('tbc_modem_utils')
# End of exists()


#=====================================================================
# generate()
#=====================================================================
def generate(env):

    #-------------------------------------------
    # Save our image-level environment.
    #-------------------------------------------
    global image_env
    image_env = env

    #-------------------------------------------
    # Load the component scons path
    #-------------------------------------------
    sys.path.append(env.subst('${BUILD_ROOT}/utils/scripts'))

# End of generate()

