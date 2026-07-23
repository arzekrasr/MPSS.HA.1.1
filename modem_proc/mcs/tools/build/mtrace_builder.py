# --------------------------------------------------------------------------- #
# Description   ::  Appends the Mtrace internal string handling action
#                   (if enabled) to the env Object and Library builders
# --------------------------------------------------------------------------- #
# $Header: //components/rel/mcs.mpss/5.2/tools/build/mtrace_builder.py#1 $
# --------------------------------------------------------------------------- #
# Copyright (c) 2018 Qualcomm Technologies Incorporated.
#
# All Rights Reserved. Qualcomm Confidential and Proprietary
# Export of this technology or software is regulated by the U.S. Government.
# Diversion contrary to U.S. law prohibited.
#
# All ideas, data and information contained in or disclosed by
# this document are confidential and proprietary information of
# Qualcomm Technologies Incorporated and all rights therein are expressly reserved.
# By accepting this material the recipient agrees that this material
# and the information contained therein are held in confidence and in
# trust and will not be used, copied, reproduced in whole or in part,
# nor its contents revealed in any manner to others without the express
# written permission of Qualcomm Technologies Incorporated.
# --------------------------------------------------------------------------- #

# --------------------------------------------------------------------------- #
#                       IMPORT MODULES & DEFINITONS                           #
# --------------------------------------------------------------------------- #
import os.path
from SCons.Action import Action

# --------------------------------------------------------------------------- #
#                       GLOBAL VARIABLE DEFINITIONS                           #
# --------------------------------------------------------------------------- #


#------------------------------------------------------------------------------
#                      SCONS HOOKS (exist/generate)
#------------------------------------------------------------------------------
def exists(env):
    '''Scons function to check if builder exists'''

    return env.Detect('mtrace_builder')

def generate(env):
    '''Function to register actions with scons'''

    # Uncomment to drop into debugger here
    #import pdb;pdb.set_trace()

    # Disable for MOB/off-target builds
    if 'USES_MOB' in env:
      env.PrintInfo("MOB disables mtrace internal string hashing")
      return

    # Check if the mtrace internal script should be invoked
    if not 'USES_MTRACE_HASH_INTERNAL_STRINGS' in env:
        env.PrintInfo("Disabled mtrace internal string hashing")
        return
    else:
        env.PrintInfo("Enabling mtrace internal string hashing")

    # Check if the utility exists, bail if not
    mtrace_int_hash_util = env.get('BUILD_ROOT') + '/mcs/tools/build/elfstringhash/elfstringhash.py'
    if not os.path.isfile(mtrace_int_hash_util):
        env.PrintError("Mtrace internal string hashing utility not found at: " +
                       mtrace_int_hash_util)
        return

    # Get build verbosity level
    verbose = int(env.GetOption('verbose'))

    # String hashing command to run on objs & libs
    mtrace_int_hash_cmd  = 'python ' + mtrace_int_hash_util
    if verbose == 0:
        mtrace_int_hash_cmd += ' -q'  # No output
    elif verbose > 1:
        mtrace_int_hash_cmd += ' -d'  # Enables verbose debug output
    mtrace_int_hash_cmd += ' "^MTRACE_TYPE1_STR.+internal$" "^\d+(:.*)$" ":::{}::"'
    mtrace_int_hash_cmd += ' $TARGET'

    # Action object for scons to run, with beautified comstr
    mtrace_int_hash_obj_action = Action( mtrace_int_hash_cmd, "Hashing internal mtrace strings in object: ${TARGET.file}" )
    mtrace_int_hash_lib_action = Action( mtrace_int_hash_cmd, "Hashing internal mtrace strings in library: ${TARGET.file}" )

    # Which builders to wrap
    wrapped_builders = [ ('Object',mtrace_int_hash_obj_action),
                         ('Library',mtrace_int_hash_lib_action) ]
    
    # Add the mtrace obj/lib massager action into the action list (at the end)
    # Replace the 'Objects' &  'Library' keys with an identical Builder objects that were defined in /Tools/__init__.py,
    # but with a modified action list.  Commonly known as "wrapping the builder" in scons parlance.
    for builder,add_action in wrapped_builders:
        env_builders = env.get('BUILDERS')
        wrapped_builder = env.Builder(action         = [env_builders[builder].action, add_action],
                                      emitter        = env_builders[builder].emitter,
                                      prefix         = env_builders[builder].prefix,
                                      suffix         = env_builders[builder].suffix,
                                      src_builder    = env_builders[builder].src_builder,
                                      source_scanner = env_builders[builder].source_scanner,
                                      single_source  = env_builders[builder].single_source)
        env_builders[builder] = wrapped_builder
        env.Replace(BUILDERS = env_builders)
        env.PrintInfo("Mtrace internal string handling action added to builder: " + builder)

