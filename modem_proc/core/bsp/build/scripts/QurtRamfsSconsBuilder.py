#============================================================================
#
# CBSP Builders build rules
#
# GENERAL DESCRIPTION
#    Contains builder(s) to create RAMFS Elf
#
# Copyright 2015 by Qualcomm Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#
#----------------------------------------------------------------------------
#
#  $Header: //components/rel/core.mpss/10.0/bsp/build/scripts/QurtRamfsSconsBuilder.py#1 $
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
# 09/18/15   clew      Initial Checkin
#============================================================================
import os
import subprocess
import string
import re
import zipfile
import glob
import shutil
import fnmatch
import operator
from SCons.Script import *


#----------------------------------------------------------------------------
# Global values
#----------------------------------------------------------------------------
QurtRamfsTool = "${COREBSP_ROOT}/kernel/qurt/scripts/qurt-ramfs-builder.py"
suitablequrttool=[]


#----------------------------------------------------------------------------
# Hooks for Scons
#----------------------------------------------------------------------------
def exists(env):
   return env.Detect('qurtramfssconsbuilder')

def generate(env):
   qurtramfs_generate(env)

def qurtramfs_generate(env):
   qurtramfs_act = env.GetBuilderAction(qurtramfs_builder)
   qurtramfs_bld = env.Builder(action = qurtramfs_act,
                                      emitter = qurtramfs_emitter,
                                      suffix = '.elf')

   env.Append(BUILDERS = {'QurtRamfsBuilder' : qurtramfs_bld})

def qurtramfs_builder(target, source, env):
   target_elf= str(target[0])
   source_elf = str(source[0])

   ''' Find the "best" python interpreter to use '''
   ''' Execute the following strings one at a time,
       catching errors on a per line basis, until we get an interpreter '''
   interp = None
   for s in ['interp = env["PYTHON_INTERP"]',
             'import SCons',
             'interp = SCons.Util.python_interpreter_command()',
             'import sys',
             'interp = sys.executable',
             'interp = SCons.Util.WhereIs("python")',
             'interp = "python"']:
      if not interp:
         try:
            exec(s)
         except Exception:
            pass

   #qurt-ramfs-builder.py should be in one of the listed directories. Moves around due to strip/pack. Will be fixed with kernel change to hardcode location of script

   if   os.path.isfile( env.RealPath(QurtRamfsTool)   ):
      tool=env.RealPath(QurtRamfsTool)
   else:

      #try and search for it
      filepatterns=['qurt-ramfs-builder.py']
      sourcetool=env.RealPath("${COREBSP_ROOT}/kernel/qurt")
      for root, dirs, files in os.walk(sourcetool):
         for pattern in filepatterns:
            for file in fnmatch.filter(files, pattern):
               #import pdb; pdb.set_trace()
               currentfile = env.RealPath(os.path.join(root,file)).replace('\\','/')

               #don't use the mba version of the file
               if 'mba' not in currentfile:
                  suitablequrttool.append(currentfile)

   #if we had to find a qurttool, use that
   if not len(suitablequrttool) < 1:
      tool=env.RealPath(suitablequrttool[0])

   arglist=[]
   nameindex=[]

   for w in source:
      name = str(w)
      arglist += ['%s' % name]

   cmd = ' '.join(Flatten([interp, tool,
                            '-o',
                            target_elf,
                            '-p',
                            env.get('PHYS_ADDR'),
                            arglist
                            ]))
   std_out, std_err, return_val = env.ExecCmds(cmd)


def qurtramfs_emitter(target, source, env):
   ''' For each foo.elf in the sources, add foo_reloc.elf in the targets '''
   ntargets = ['_ramfs.'.join(str(w).rsplit('.',1))
               for w in source if str(w).endswith('.elf') or str(w).endswith('.mbn')]

   return (target, source)
