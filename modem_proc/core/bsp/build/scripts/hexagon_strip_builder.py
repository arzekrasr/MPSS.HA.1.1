#============================================================================
#
# CBSP Builders build rules
#
# GENERAL DESCRIPTION
#    Contains builder(s) to strip  elf/so files of symbols and debug information
#
# Copyright 2011 by Qualcomm Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#
#----------------------------------------------------------------------------
#
#  $Header: //components/rel/core.mpss/10.0/bsp/build/scripts/hexagon_strip_builder.py#1 $
#  $DateTime: 2019/04/24 00:03:26 $
#  $Author: pwbldsvc $
#  $Change: 18983508 $
#
#                      EDIT HISTORY FOR FILE
#
#  This section contains comments describing changes made to the module.
#  Notice that changes are listed in reverse chronological order.
#
# when       who       what, where, why
# --------   ---       ------------------------------------------------------
# 07/20/15   clew    Initial Checkin
# 09/18/15   clew    Add support to use custom flags for strip
#============================================================================
import os
import subprocess
import string
import re
import zipfile
import glob
import shutil
import fnmatch
from SCons.Script import *

#----------------------------------------------------------------------------
# Hooks for Scons
#----------------------------------------------------------------------------
def exists(env):
   return env.Detect('hexagonstripsconsbuilder')

def generate(env):
   hexagonstrip_generate(env)

def hexagonstrip_generate(env):
   hexagonstrip_act = env.GetBuilderAction(hexagonstrip_builder)
   hexagonstrip_bld = env.Builder(action = hexagonstrip_act, emitter = hexagonstrip_emitter)

   env.Append(BUILDERS = {'HexagonStripBuilder' : hexagonstrip_bld})

def hexagonstrip_builder(target, source, env):
   target_path, target_file = os.path.split(str(target))
   source_path, source_file = os.path.split(str(source))

   hexagon_strip = env.subst('$STRIP')
   options = env.subst('$OPTIONS')
   if options == '':
      options = '--strip-all'

   cmd = ' '.join([hexagon_strip, str(source[0]), options, '-o', str(target[0])])
   std_out, std_err, return_val = env.ExecCmds(cmd)

   return None

def hexagonstrip_emitter(target, source, env):
   ''' For each foo.elf or foo.so in the sources, add foo_stripped.elf/so in the targets '''
   ntargets = ['_stripped.'.join(str(w).rsplit('.',1))
               for w in source if (str(w).endswith('.elf') or str(w).endswith('.so'))]
   return (target, source)