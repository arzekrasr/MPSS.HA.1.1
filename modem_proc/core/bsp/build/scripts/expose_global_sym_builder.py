#============================================================================
#
# CORE TECHNOLOGY Builders
#
# GENERAL DESCRIPTION
#    Contains scripts to expose global symbols and APIs for COREUSE.SO and its child 
#
# Copyright 2016 by Qualcomm Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#
#----------------------------------------------------------------------------
#
#  $Header: //components/rel/core.mpss/10.0/bsp/build/scripts/expose_global_sym_builder.py#3 $
#  $DateTime: 2019/05/28 04:19:42 $
#  $Author: pwbldsvc $
#  $Change: 19336182 $
#
#                      EDIT HISTORY FOR FILE
#
#  This section contains comments describing changes made to the module.
#  Notice that changes are listed in reverse chronological order.
#
# when       who       what, where, why
# --------   ---       ------------------------------------------------------
# 05/17/16   tkuo      Remove C lib gating as libc.a is part of COREUSER.SO.
# 04/26/16   tkuo      Add exposed symbols into a text file and CSV file.
# 03/28/16   tkuo      Add core external reference check to avoid dynmaic linking failure.   
# 02/23/16   tkuo      Initial Checkin
#============================================================================
import string
from SCons.Script import *
import re
import csv
'''
This builder will take CORE list file as input and generate a set of global symbols as external list to the hexagon linker.
if you plan to exclude libs or obj files from the input list. Please update this list
--path_not_included[]
if you plan to include key words from  hexagon objec symbol file, please update this list
--key_word_to_be_included[]
This builder will also check if external symbols can be reference through User PD image. Technically, CORE shouldn't reference 
any symbol from User PD, but for now, we do reference some symbols such as C library, RCINIT table..etc. 
'''

#----------------------------------------------------------------------------
# Hooks for Scons
#----------------------------------------------------------------------------
def exists(env):
   return env.Detect('exposeglobalsymbuilder')

def generate(env):
   expose_global_sym_gen(env)
   return

def expose_global_sym_gen(env):

   ''' builder to grab unreference symbols for COREUSER.SO '''
   expose_global_sym_act = env.GetBuilderAction(expose_global_sym)
   expose_global_sym_bld = env.Builder(action = expose_global_sym_act)
   env.Append(BUILDERS = {'ExposeGlobalSym' : expose_global_sym_bld})
   ''' builder to parse external dependency for COREUSER.SO '''
   exam_sym_act = env.GetBuilderAction(exam_external_dependency)
   exam_sym_bld = env.Builder(action = exam_sym_act)
   env.Append(BUILDERS = {'ScanExtToUserPDList' : exam_sym_bld})
   return
#===============================================================================
# Builder to scan and check external dependency symbol list 
#===============================================================================
def exam_external_dependency(target,source, env):
   core_ext_lst_to_userpd = str(source[0])
   #Define exception symbols here; temporary done until uniciation from kernel team is done.
   exception_list=['__${MSM_ID}_devcfg_data_addr_base__;','__845_devcfg_data_addr_base__;','__9655_devcfg_data_addr_base__;', '__8998_devcfg_data_addr_base__;','__660_devcfg_data_addr_base__;','__670_devcfg_data_addr_base__;','__6150_devcfg_data_addr_base__;','__7150_devcfg_data_addr_base__;','__nicobar_devcfg_data_addr_base__;','__kamorta_devcfg_data_addr_base__;']
   found = False
   #Define it here to avoid SCONS remove it. This is the exception list which we can tolerate for external reference. 
   core_ext_ref_to_userpd_lst = env.RealPath('${IMAGE_ROOT}/core_ref_exception.lst',posix= True)
   #Check if there is any exception symbol which is not in golden list 
   with open(core_ext_lst_to_userpd, 'r') as input_fh:
       symbol_list = input_fh.readlines()
       with open(core_ext_ref_to_userpd_lst,'r') as output_fh:
             content = output_fh.readlines()
             for line in symbol_list:
                  if line not in content and line.rstrip() not in exception_list :
                     found = True
                     env.PrintError("COREUSER.SO/Unresolved Symbols Found:" + line)
   if found:
      raise LookupError,'CORE Generates Unresolved Symbols to User PD!' 
   else: 
      return None
#===============================================================================
# Builder to generate global symbols file that will be passed to the linker
#===============================================================================
def expose_global_sym(target, source, env):
#    input the object name or lib name to exclude them from the global symbol parsing.
#   For example: 
#    ../modem_proc/core/kernel/qurt/build/core_user_pic/qdsp6/9655.corepic.test/install/modemv61/lib/libqube_compat.a
#    Please input "libqube_compat.a" into path_not_included

   path_not_included=["libqcc.a","libqube_compat.a","libtimer.a","libposix.a","libqurtdebugger.a","libc.a"]
   #define output text file and CSV file names here. 
   #name1= env.RealPath('${IMAGE_ROOT}/core_global_symbols_readme.txt',posix= True)
   #name2= env.RealPath('${IMAGE_ROOT}/core_global_symbols.csv',posix= True)

   # Use hexagon_readelf to dump global symbols for all core obj/lib files
   core_global_symbols_fname = str(target[0])
   core_global_symbols_raw_fname = str(target[1])
   core_obj_lib_list_raw_fname = str(target[2])
   name1 =  str(target[3])
   name2 =  str(target[4])
   core_obj_lib_list_fname = str(source[0])
   content = []

   try:   
      # Create temp file to capture raw path output - during pass 1
      output_obj_fh = open(core_obj_lib_list_raw_fname, 'w')
      # Create temp file to capture raw readelf output - during pass 2
      output_sym_fh = open(core_global_symbols_raw_fname, 'w')
   except IOError, error :
      errStr = error.strerror + ":" + error.filename
      sharelib_error(env,errStr)

   # Open/read the obj and lib list file which contains the path to each library or object file within "CORE"
   with open(core_obj_lib_list_fname, 'r') as input_fh:
      content = input_fh.readlines()
   for line in content:
      found = 0
   # Exclude the path which we don't want them to be included into parser for global symbols
      for word in path_not_included:
         if word in line:
            found =1
            break;
      if(found == 0):   
         output_obj_fh.write(line)

   output_obj_fh.close()      

   content= ' '
   #Issue hexgon-readelf command to generate obj symbol files
   with open(core_obj_lib_list_raw_fname, 'r') as input_fh_raw:
      content = input_fh_raw.readlines()
   env.Replace(HEXAGON_READELF = "${QDSP6BIN}/hexagon-readelf${EXE_EXT}")
   for line in content:
         cmd = "${HEXAGON_READELF} -s" + " " + str(env.RealPath(line))
         cmd=env.subst(cmd)
         # output into a file by assigning silent = True
         std_out, std_err, return_val = env.ExecCmds(cmd, silent=True, target= 'Generating COREUSER.SO GLOBAL Symbol List')
         output_sym_fh.write(std_out)
         cmd = ' '
   output_sym_fh.close()
   # Call into parser to parse the temporary symbol file
   expose_global_sym_parser(core_global_symbols_fname, core_global_symbols_raw_fname, env) 
   # Call into cvs parser to generate a readable txt file 
   expose_global_sym_parser_to_cvs(name1, core_global_symbols_raw_fname, used_by_cvs_file= False)
   # Call into cvs parser to generate a readable cvs file 
   expose_global_sym_parser_to_cvs(name2, core_global_symbols_raw_fname, used_by_cvs_file= True)
   return None
   
#===============================================================================
# Parser to generate global symbol lst file
#===============================================================================
def expose_global_sym_parser(core_global_symbols_fname, core_global_symbols_raw_fname, env):

   content = []
   out=[]
   temp = []
   # key word to be scanned and retrieved from hexagon symbol files
   key_word_to_be_included = ['GLOBAL', 'FUNC', 'DEFAULT']
   key_word_to_be_included_2 = ['GLOBAL', 'OBJECT', 'DEFAULT']
   # Open the output file where we will store symbol names into
   #follow linker format such as {func 1; func 2;func 3,}
   try:
      output_fh = open(core_global_symbols_fname,'w')
   except IOError, error :
      errStr = error.strerror + ":" + error.filename
      sharedlib_error(env, errStr)

   temp_str = "{\n"
   output_fh.write(temp_str)
   
   # Read file line by line into an array
   with open(core_global_symbols_raw_fname, 'r') as f:
      content = f.readlines()

   for line in content:
      found_func =0
      found_object=0
   # Parse every line to look for line that contains words "Global", "Default" and "FUNC"
      for word in key_word_to_be_included:
         if word in line:
            found_func = found_func+1 
            continue
   # Parse every line to look for line that contains words "Global", "Default" and "OBJECT"
      for word in key_word_to_be_included_2:
         if word in line:
            found_object = found_object+1 
            continue


      if found_func == len(key_word_to_be_included) or found_object ==len(key_word_to_be_included_2):
         line.strip('\n')
         temp = line.split(" ")
         #Store symbol name, which is last word, into the out list 
         if temp[-1] not in out :
            temp[-1]=temp[-1].rstrip()
            temp[-1]=temp[-1] +';' +'\n'
            out.append(temp[-1])

   f.close()
   for word in out:
      output_fh.write(word)
   temp_str = '};'
   output_fh.write(str(temp_str))
   output_fh.close()

   return None
#===============================================================================
# Parser to generate global symbol lst file to CVS file
#===============================================================================
def expose_global_sym_parser_to_cvs(core_global_symbols_fname, core_global_symbols_raw_fname, used_by_cvs_file):
   content = []
   out=[]
   temp = []
   path_dict=dict()
   # key word to be scanned and retrieved from hexagon symbol files
   key_word_to_be_included = ['GLOBAL', 'FUNC', 'DEFAULT']
   file_path_included = ['File:', 'FILE']

   # Read file line by line into an array
   with open(core_global_symbols_raw_fname, 'r') as f:
      content = f.readlines()
   for line in content:
   #search for path as dictionary key
      for word in file_path_included:
        if word in line:
           path = re.search(r'ABS\s(.\w+\.\w+$)',line,0)
           if path != None:
             core_path_key = path.group(1)
             #add to dictionary if core path key doesn't exist
             if not path_dict.has_key(core_path_key):
             #create a new list if it's a new key
               path_dict[core_path_key] = []
               break
      #search for symbols as dictionary elements 
      # Parse every line to look for line that contains words "Global", "Default" and "FUNC"
      found_symbols_count =0
      for word in key_word_to_be_included:
         if word in line:
            found_symbols_count = found_symbols_count+1 
            continue
      if found_symbols_count == len(key_word_to_be_included):
         line.strip('\n')
         temp = line.split(" ")
         #Store symbol name, which is last word, into the out list 
         if temp[-1] not in out :
            temp[-1]=temp[-1].rstrip()
            if not used_by_cvs_file:
                temp[-1]='\t'+temp[-1] +'\n'
            path_dict[core_path_key].append(temp[-1])

#sorted the dictionary key before writting into a file
   keys=path_dict.keys()
   keys.sort(key=str.lower)
# write the dictionary into a text file
   if not used_by_cvs_file: 
      with open(core_global_symbols_fname,'w') as output_fh:
           for key in keys:
               if len(path_dict[key]) != 0:
                  output_fh.write('PATH=: /core/'+key +'\n')
                  for item in path_dict[key]:
                      output_fh.write(item)
   else:
#write the dictionary to cvs file
      with open(core_global_symbols_fname,'wb') as csvfile:
          csv_write = csv.writer(csvfile)
          csv_write.writerow(['PATH', 'SYMBOL'])
          for key in keys:
              if len(path_dict[key]) != 0:
                 for item in path_dict[key]: 
                     csv_write.writerow(['/core/'+key,item])

   return None
#======================================================================================
# Error handler function
#======================================================================================
def sharedlib_error(env, Info, Info1=None):
    """
    Error handler for linker symbol generate script. Info can be a string that
    describes the error and Info1 can be any data that needs to be printed along
    with the error message.
    """
    env.PrintError("CORE Generate Global Symbols error found: " + Info)
    env.PrintError(Info1)
    raise Exception(Info)
