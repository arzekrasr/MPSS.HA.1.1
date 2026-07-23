#===========================================================================
#  GENERAL DESCRIPTION:
#    Contains a scons custom build for creating mcfg mbns
#
#  Copyright (c) 2012-2016 Qualcomm Technologies, Inc. (QTI).
#  All Rights Reserved.
#  Qqualcomm Technologies Confidential and Proprietary
#===========================================================================
#
#  OVERVIEW:
#   The following gives an overview for using the sleep_lpr_builder.
#
#
#===========================================================================

import os
import subprocess
import itertools
import fnmatch
import string
import time
import shutil
import re
import xml.etree.ElementTree as ET
from collections import defaultdict
from SCons.Script import *

#---------------------------------------------------------------------------
# Globals
#---------------------------------------------------------------------------
CONFIG_XML_LOCATION = 'CONFIG_XML_LOCATION'

#---------------------------------------------------------------------------
# Plugins for the SCons framework
#---------------------------------------------------------------------------
def exists(env):
  return True;

def generate(env):
    ''' 
    Sets up a custom scons builder for generating mcfg mbns
    '''

    env.PrintDebugInfo('mcfg_mbn_builder', 'mcfg mbn builder is getting constructed') 
    rootenv = env.get('IMAGE_ENV')
    rootenv[CONFIG_XML_LOCATION] = []
    ''' 
    Publish methods for using au aliasing mechanism
    '''
    if not rootenv.get('AU_ALIAS'):
        rootenv['AU_ALIAS'] = init_alias_dict(env)

    env.AddMethod(mcfg_vu_name, "McfgVuName")  #optional aliases can be set via this api
    env.AddMethod(stringify_au_aliases, "StringifyAuAliases")

    mcfg_mbn_source_scanner = env.Scanner(function = mcfg_mbn_scanner, name="McfgMbnScanner", 
                                          skeys = ['.xml', '.XML'], 
                                          recursive=True)
    mcfg_mbn_actn = env.GetBuilderAction(mcfg_mbn_builder, action_source=None)
    mcfg_mbn_bldr = env.Builder(action=mcfg_mbn_actn, emitter = mcfg_mbn_emitter, source_scanner = mcfg_mbn_source_scanner, multi=True)
    rootenv.Append(BUILDERS={'McfgMbnBuilder' : mcfg_mbn_bldr})

    env.PrintDebugInfo('MCFG MBN Builder',' Inside generate function %s' %str(env['IMAGE_NAME']))

    return

def init_alias_dict(env):
    # Standard alias locations
    aliases = dict([ ('1x','1x_r'),
                     ('datamodem','datamodem_r'),
                     ('dataims','dataims_r'), 
                     ('geran','geran_r'), 
                     ('gps','gps_r'), 
                     ('hdr','hdr_r'), 
                     ('lte','lte_r'), 
                     ('mmcp','mmcp_r'),
                     ('uim','uim_r'),
                     ('wcdma','wcdma_r')
                   ])

    # Update with any non-standard alias locations if present
    for au in aliases.keys():
        try: 
            global_alias = env.GetGlobalVar('GLOBAL_'+au.upper()+'_ROOT')
            au_alias = get_aus_from_groups(global_alias)[0]
            if au_alias is not None:
                env.PrintDebugInfo('mcfg_info','asandstr_lte: setting lte alias to %s' % au_alias)
                aliases[au] = au_alias
        except: 
            # There is no non-standard location set by AU 
            pass

    return aliases


def set_default_alias(env,au):
    alias = au+'_r'
    rootenv  = env.get('IMAGE_ENV')
    alias_map = rootenv['AU_ALIAS'] 
    alias_map[au] = alias

    return alias


# Returns the alias explicit set by MCFG SCons in AU
# If no alias set, then use default alias
def alias_lookup(env,au):
    rootenv  = env.get('IMAGE_ENV')
    alias_map = rootenv['AU_ALIAS'] 

    try: 
        alias = alias_map[au]
    except KeyError:
        # no explicit alias set in SCons, and that's ok
        alias = ''

    return alias


def get_alias(env,au):
    alias = alias_lookup(env,au)

    env.PrintDebugInfo('mcfg_info', "Alias lookup returned %s " % alias)
    if not alias and 'MCFG' not in au.upper():
        alias = set_default_alias(env,au)

    return alias


# Substitute filepath with aliased version if it physically exists
# Function assumes the filepath passed in is an absolute path
def use_alias_path_if_present(env,abs_fp):
    new_fp = abs_fp 
    au_matcher = re.compile( r'(modem_proc[\\/])([^\\/]+)', re.I)
    alias = ''

    env.PrintDebugInfo('mcfg_info','parsing path: "%s"' % abs_fp)
    match = au_matcher.search(abs_fp)
    try: 
        au = match.group(2)
        env.PrintDebugInfo('mcfg_info','au found in path: "%s"' % au)
    except AttributeError:
        # no au found in abs_fp, so no way to update abs_fp
        return abs_fp

    alias = get_alias(env,au)
    if alias:
        env.PrintDebugInfo('mcfg_info','au: "%s" ==> alias: "%s"' % (au,alias))
        alias_fp = au_matcher.sub(r'\g<1>%s' % alias, abs_fp)
        env.PrintDebugInfo('mcfg_info','alias_fp: "%s"' % (alias_fp))
        if File(alias_fp).exists():
            new_fp = alias_fp
    
    return new_fp


# Flatten AU dictionary data into a string
def stringify_au_aliases(env):
  rootenv  = env.get('IMAGE_ENV')
  au_alias = rootenv['AU_ALIAS'] 
  alias_map = ''

  for key,value in au_alias.iteritems():
      alias_map += ("%s:%s;" % (key,value))

  return alias_map


# Allow teams to supply alternate names for their VUs
def mcfg_vu_name(env, au_list):
  rootenv  = env.get('IMAGE_ENV')

  try:
      au_alias = rootenv['AU_ALIAS'] 
      au_alias[au_list[0]] = au_list[1]
      rootenv['AU_ALIAS']  = au_alias
  except: 
      print "Could not set VU alias with following options: '%s'" % (','.join(au_list))


def mcfg_mbn_scanner(node, env, path):
    '''
    This will be called once all XML/Excel files are added to the environment. Put
    dependencies on each of them
    '''
    env.PrintDebugInfo('MCFG MBN Builder','In scanner function')
    node_dependencies = []
    node_path = str(node)
    # Only parse MCFG XMLs. Currently, this means any xml starting with "mcfg_..."
    if node_path[-4:] == '.xml' and os.path.basename(node_path).find('mcfg') > -1:
        env.PrintDebugInfo('MCFG MBN Builder','mcfg_mbn_scanner: parsing "%s"' % node_path)
        #print "parse: '%s'" % node_path
        try:
            xml_tree = ET.parse(node_path)
        except:
            print "Could not parse XML file: \n\t", node_path
            raise
      
        root = xml_tree.getroot()
        #for each node in xml tree
        for child in root:
            if child.tag == 'GroupFile' or child.tag == 'NvEfsFile':
                #import pdb; pdb.set_trace()
                fpath = child.attrib.get('buildPath')
                #print "new dep: '%s'" % fpath
                abs_fpath = env.RealPath("${TARGET_ROOT}" + os.sep + fpath)
                abs_fpath = use_alias_path_if_present(env,abs_fpath)
                env.PrintDebugInfo('mcfg_info', "mcfg_mbn_scanner() adding following dependency: '%s'" % 
                    (abs_fpath))
                node_dependencies.append(abs_fpath)
  
    return env.File(node_dependencies)


def mcfg_mbn_builder(target, source, env):
    mcfg_config_xml_file = str(source[0]).replace("\\","/")
    env.PrintDebugInfo('mcfg_info','mcfg_mbn_builder(): building MCFG MBN from source "%s"' % mcfg_config_xml_file)
    filename = mcfg_config_xml_file.split("/")[-1]
    env.PrintDebugInfo('mcfg_info','mcfg_mbn_builder(): source filename "%s"' % filename)
    filename_split = filename.split("_")
    config = filename_split[0] + "_" + filename_split[1] + ":" + filename.split("gen_")[1].replace(".xml","")
    dirname= mcfg_config_xml_file.split("mcfg_gen/")[1].split(filename)[0]
    cmd = "perl "+ env.RealPath("${BUILD_ROOT}/mcfg/build/build_mcfgs.pl",posix =True) + " --configs=" + config + " --force-rebuild --source-dir=" + dirname + " --flavor=${SHORT_BUILDPATH} "  + " -xml"
    au_aliases = env.StringifyAuAliases()
    if au_aliases:
      cmd += " --au_aliases='%s' " % au_aliases
    cmd = env.subst(cmd)
    env.PrintDebugInfo('mcfg_info','build_command: ' + cmd)
    print cmd
    retval = env.ExecCmds(cmd, dir=env.RealPath('${BUILD_ROOT}/mcfg/build',posix =True)) 
    if retval[2]:
      exit(retval[2])
    return None   
   
def mcfg_mbn_emitter(target, source, env):
   return (target, source) 
def get_aus_from_groups(group_xml_list):
  au_list = []
  if type(group_xml_list) is not list:
      group_xml_list = [group_xml_list]

  for group_path in group_xml_list:
    m = re.match(r".*modem_proc/([^/]+).*", group_path)
    if m:
      au_list.append(m.group(1))
  return au_list   