#===============================================================================
#
# Target-Level Build Script for Modem Processor - SW Configuration
#
# GENERAL DESCRIPTION
#    Script for generating digest files
#
# Copyright (c) 2018 by Qualcomm Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#
#-------------------------------------------------------------------------------
#
#  $Header: //components/rel/mcfg.mpss/8.1.1/build/mcfg_digest_generate.py#1 $
#  $DateTime: 2021/04/06 20:45:53 $
#  $Change: 29968045 $
#                      EDIT HISTORY FOR FILE
#
#  This section contains comments describing changes made to the module.
#  Notice that changes are listed in reverse chronological order.
#
# when       who     what, where, why
# --------   ---     ---------------------------------------------------------
#
# Example usages: 
#  python ./mcfg_digest_generate.py --chip_type sdm
#  python ./mcfg_digest_generate.py --chip_type sdm --config_type hw
#  python .\mcfg_digest_generate.py --chip_type sdm --config_type sw --build_root 'c:\path\to\build\root'
#===============================================================================
import sys
import os
import hashlib
import subprocess
import glob
import locale
from sets import Set
import argparse


#------------------------------------------------------------------------------
# Global constants & variables utilized throughout this file
#------------------------------------------------------------------------------
# Attempt to force the same sort order regardless of which OS is used
locale.setlocale(locale.LC_ALL, "C")

def find_node_abs_path(abs_path, node):
    head = abs_path
    tail = 'default'

    while (head and tail) and (tail != node):
        (head,tail) = os.path.split(head)

    if not head or not tail:
        print "Path '%s' does not contain node '%s'", abs_path, node
        return None

    # Reattach node to the path returned
    return os.path.join(head, tail)

def get_root_dir():
    '''
    Returns the build_root directory. Assumes build_root is parent directory of modem_proc
    '''
    cwd = os.path.dirname(os.path.realpath(__file__))
    modem_proc_dir = find_node_abs_path(cwd, 'modem_proc')
    if modem_proc_dir == None:
        print "Build root not found. Exiting"
        sys.exit()
    else:
        build_root = os.path.dirname(modem_proc_dir)

    return build_root


def parse_arguments():
    'This function parses command line arguments'
    # python mcfg_group_version_updater.py --configs=mcfg_sw:IMS_ATT_VoLTE --workbook_dir=C:\workspaces\mcfg.mpss.5.0.ln_grouping_project_JO\modem_proc\mcfg\mcfg_gen\groups\ims\
    # convert to modem_proc\mcfg\mcfg_gen\groups\ims\mcfg_sw_gen_IMS_ATT_VoLTE.xml
    parser = argparse.ArgumentParser(description='Find all main configs that reference a group and update it')
    parser.add_argument('--chip_type', required=True, dest='chip_type',
                       help='Identifies the modem chip_type, e.g. sdx, sdm, mdm, msm')
    parser.add_argument('--config_type', required=False, dest='config_type',
                       help='Identifies the mcfg config type, e.g. sw, hw')
    parser.add_argument('--build_root', required=False, dest='build_root',
                       help='Path to build. If none provided then build using current file location is selected')
    args = parser.parse_args()

    parsed_args = {
        'chip_type': args.chip_type,
        'config_type': args.config_type,
        'build_root': args.build_root,
    }

    return parsed_args

BLOCKSIZE = (300*1024)
MCFG_TYPES = ['hw','sw']
# Default values
build_root = os.sep.join([get_root_dir(),'modem_proc'])
mcfg_configs_dir = os.sep.join([build_root,'mcfg','configs'])

chip_type = '' #  no default value. customer required to provide chip type
mcfg_prefix = ''
mcfg_mbn = ''
mcfg_img_configs_dir = ''

#-------------------------------------------------------------------------------
# Functions for generating digests & hashing
#-------------------------------------------------------------------------------
# returns a list of mbn filepaths walking within directory.
def get_filepaths(directory):
    file_paths = []  # List which will store all of the  mbn filepaths.
    filepath =""       
    # Walk the directory.
    for root, directories, files in os.walk(directory):
        for filename in files:
            # Join the two strings in order to form the full filepath.        
            if filename.endswith(".mbn"):
                filepath = os.path.join(root, filename)
                #print "filepath is : " + filepath    
                file_paths.append(filepath)        
    return file_paths
    
#generate master digest and write that to digest_filename
def generate_master_digest(mbn_list, digest_filename):
    #with open(digest_filename, 'wb+') as rfs_file:
    f1=open(digest_filename,'wb+')#open the file for writing in binary mode.
    digest_list = [] #list which stores the digest per line in sorted list filepath.
    
    for mbn in mbn_list:
        #print 'digest_path is : ' + mbn + '\n'
        if os.path.exists(mbn) and os.path.getsize(mbn) > 0:
            digest = generate_hash(mbn)
            #print "digest for line : " + mbn + "is :" + digest + '\n'
            digest_list.append(digest)
    #print "digest_list is : " 
    #print digest_list
    f1.write('\n'.join(digest_list))                                                      
    f1.close()

    #Creating digest for master digest file by computing digest for the appended digest data to make it easier wrt size of reading data.
    with open(digest_filename, 'r+') as f2:
     print "digest_filename is : " + digest_filename + '\n'
     master_digest = generate_hash(digest_filename)
     #print "master_digest is : " + master_digest + '\n'
     f2.seek(0)     
     f2.write(master_digest)
     f2.truncate()

#This is used to generate the filepaths in compliance with rfs(dir name to be truncated upto 8 chars.)
# Different APPS builds may have different filename constraints
def get_rfs_filepath(filepath):
    path_str =""

    filepath_new = os.path.relpath(filepath,mcfg_configs_dir) # substituting with the relative filepath
    filepath_new = filepath_new.strip(".." + os.sep)          # Remove any '..' entries from relative path
    path_list =filepath_new.split(os.sep)
    if (chip_type == 'mdm'):
        #import pdb; pdb.set_trace()
        path_str = '/'.join(path_list)  # Always return unix style paths
    else:
        new_list = []
        # Skip comparing the mcfg_*w.mbn filename, hence -1 index
        for items in path_list[:-1]:
            new_list.append(items[0:8])
        path_str = '/'.join(new_list).lower()  # Always return unix style paths
    # Add mbn filename back in 
    path_str = '/'.join([path_str, mcfg_mbn])
        #print "path_str is : " + path_str + '\n'

    return path_str

#This is used to generate digest based on SHA-256 for filename.
def generate_hash(filename):
    #print "filename inside generate_hash is : " + filename + '\n'
    with open(filename, 'rb') as f:
        m = hashlib.sha256()
        buf = f.read(BLOCKSIZE)
        while len(buf) > 0:
            m.update(buf)
            buf = f.read(BLOCKSIZE)
        sha_bin = m.digest()
    
    return sha_bin

#This is main routine which calls other functions to generate consolidated information for "mbn_*w.dig" and "mbn_*w.txt".
def generate_list_digest(target, source):
    # Get full list of mbns in build
    full_file_paths = get_filepaths(os.path.realpath(mcfg_img_configs_dir))
    full_file_paths_set = set(full_file_paths)
    # todo: determine why HW mbns are sorting differenty on win32 vs linux
    # adding this local function didn't resolve the issue
    sorted_paths = sorted(full_file_paths_set, cmp = locale.strcoll)
    f_oem_mbn_list = ''
    digest_input_list = []

    if len(source) == 1:
        f_oem_mbn_list = str(source.pop())
    if f_oem_mbn_list:
        digest_input_list = map_mbn_list_to_avail_mbns(f_oem_mbn_list,sorted_paths)
    else: 
        digest_input_list = sorted_paths

    #Generating master digest file 
    generate_master_digest(digest_input_list, str(target[1]))
    
    #Modify the mbn_*w.txt file to be in-line for RFS file path format.
    rfs_file_paths = [get_rfs_filepath(fp) for fp in sorted_paths]
    with open(str(target[0]), 'wb') as rfs_file:
      rfs_file.write("\r\n".join(rfs_file_paths))


# Maps mbns listed in oem file to build locations
def map_mbn_list_to_avail_mbns(f_oem_mbn_list,complete_mbn_list):
    oem_paths = []  # filepaths provided by oem
    oem_build_matches = []  # build filepaths mapped to by an oem path

    with open(f_oem_mbn_list, 'r') as f:
      # remove any trailing / leading whitespace from lines 
      if (env.get('CHIP_TYPE') == 'mdm'):
          oem_paths = [line.strip() for line in f]
      else: 
          oem_paths = [line.strip().lower() for line in f]


    for search_path in oem_paths:
        path_match_list = [mbn for mbn in complete_mbn_list if (search_path == get_rfs_filepath(mbn))]
        if len(path_match_list) > 1: 
            print "MCFG Err: Path in oem provided mbn list maps to more than 1 MBN in the build"
            print "-- OEM search path '%s'" % (search_path)
            print "-- matching build paths \n'%s'" % (',\n\t'.join(path_match_list))
            raise
        elif len(path_match_list) < 1: 
            print "MCFG Err: OEM search path doesn't match any mbn path in build"
            print "-- OEM search path '%s'" % (search_path)
            print "-- build location searched \n\t'%s'" % mcfg_configs_dir
        else: 
            oem_build_matches.extend(path_match_list)

    return oem_build_matches

  
#TODO: See what filter_opt is for
if __name__ == '__main__':
   args = parse_arguments()

   if args['build_root']:
     build_root = os.sep.join([args['build_root'], 'modem_proc'])
     mcfg_configs_dir = os.sep.join([build_root,'mcfg','configs'])

   if args['config_type']:
     config_type = [args['config_type']]
   else: 
     config_type = MCFG_TYPES

   chip_type = args['chip_type']
   for mcfg_type in config_type:
       mcfg_prefix = 'mcfg_' + mcfg_type
       mcfg_mbn = mcfg_prefix + '.mbn'
       mcfg_img_configs_dir = os.sep.join([mcfg_configs_dir, mcfg_prefix])
       f_qc_mbn_list  = os.sep.join([mcfg_img_configs_dir,'mbn_'+mcfg_type+'.txt']) # 
       mbn_digest     = os.sep.join([mcfg_img_configs_dir,'mbn_'+mcfg_type+'.dig'])
       f_oem_mbn_list = os.sep.join([mcfg_img_configs_dir,'oem_'+mcfg_type+'.txt']) # oem whitelist (if available)

       if os.path.isfile(f_oem_mbn_list):
           dig_source = [f_oem_mbn_list]
       else: 
           dig_source = []

       generate_list_digest([f_qc_mbn_list, mbn_digest],dig_source)
