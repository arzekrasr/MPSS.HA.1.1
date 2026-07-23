#==============================================================================
# SCONS Tool for Build Component Utilities.
#
# Copyright (c) 2013-2014 by QUALCOMM Technologies, Incorporated.
# All Rights Reserved.
# QUALCOMM Proprietary/GTDR
#
# $Header: //components/rel/build.qc/1.0.c87.0.0.0.0/scripts/build_utils.py#1 $
#
#==============================================================================

'''
Contains utility scripts for the build component.

* FindConfigFiles(config_file_names)

  Returns a path to the specified config files.

  The 'config_file_names' parameter may be a single string, or a list, and
  may contain wild-card characters similar to those used by the glob function.
  The parameter should not contain any path information, just file names.

  The return value is a list of SCons file nodes, one for each config file
  found.
'''

import os


class ConfigSearchPath:

    def __init__(self, path, is_nesting_allowed, extension=None):
        self.path = self.validate_path(path)
        self.is_nesting_allowed = is_nesting_allowed
        self.extension = extension

    @staticmethod
    def validate_path(path):
        if path.startswith("$") or os.path.isabs(path):
            return path
        else:
            return os.path.join("${BUILD_ROOT}", path)


# =====================================================================
# Global data
# =====================================================================
# Search paths for find_config_files

config_search_path_list = [
    ConfigSearchPath("${BUILD_ROOT}/config/{chipset}.{flavor}.{purpose}",
                     True,
                     ["images/{image_name}", "ms", "bsp/{image_root_rel}", "."]),
    ConfigSearchPath("${BUILD_ROOT}/config/{chipset}.{flavor}",
                     True,
                     ["images/{image_name}", "ms", "bsp/{image_root_rel}", "."]),
    ConfigSearchPath("${BUILD_ROOT}/config/{purpose}",
                     True,
                     ["images/{image_name}", "ms", "bsp/{image_root_rel}", "."]),
    ConfigSearchPath("${BUILD_ROOT}/config/{flavor}",
                     True,
                     ["images/{image_name}", "ms", "bsp/{image_root_rel}", "."]),
    ConfigSearchPath("${BUILD_ROOT}/config/{chipset}",
                     True,
                     ["images/{image_name}", "ms", "bsp/{image_root_rel}", "."]),
    ConfigSearchPath("${BUILD_ROOT}/config/default",
                     True,
                     ["images/{image_name}", "ms", "bsp/{image_root_rel}", "."]),
    ConfigSearchPath("${BUILD_ROOT}/config",
                     False),
    ConfigSearchPath("${BUILD_ROOT}/build/bsp/modem_proc_img/build",
                     False),
    ConfigSearchPath("${BUILD_ROOT}/build/ms",
                     False,
                     [".", "../bsp/{image_root_rel}"])

    # Combining last two into one since for find_config_files "bsp/{image_root_rel}" is not needed
    # and it is throwing error but for find_config_paths it's needed.
    # However "${BUILD_ROOT}/build/bsp/modem_proc_img/build" will also go in both functions but it
    # is required only in find_config_files not in find_config_paths

    # ConfigSearchPath("${BUILD_ROOT}/build/ms",
    #                  False),
    # ConfigSearchPath("${BUILD_ROOT}/build/bsp/{image_root_rel}",
    #                  False)
]


# End of Global data

# =====================================================================
# generate()
# =====================================================================
def generate(env):
    env.AddMethod(find_config_files, "FindConfigFiles")
    env.AddMethod(find_config_paths, "FindConfigPaths")
    env.AddMethod(add_rcinit_playlist_params,"AddRcinitPlaylistParams")
    env.AddMethod(add_rcinit_playbook_params,"AddRcinitPlaybookParams")
    env.AddMethod(init_target_variation, "InitTargetVariation")
    env.AddMethod(append_config_paths, "AppendConfigPaths")
    env.AddMethod(prepend_config_paths, "PrependConfigPaths")


# End of generate()

# =====================================================================
# exists()
# =====================================================================
def exists(env):
    return env.Detect('build_utils')


# End of exists()

# ------------------------------------------------------------------------------
# Find the specified source files
#
def find_sources(env, sources, variant_name):

    # --------------------------------------------------------------------------
    # Legacy methods had files in the following locations:
    #
    #     build/ms
    #     build/bsp/modem_proc_img/build
    #
    # Then some of these files were moved to the config directory, and
    # sometimes in various subdirectories of the config directory, and
    # then copied to build/ms or build/bsp/modem_proc_img/build.
    #
    # Now we simply want to return the location of these files and access
    # the files directly from their current locations, which could be any
    # of the above.
    #
    # The search order in this script emulates the search order of the
    # copy algorithm, but we must first look in the legacy build/ms
    # and build/bsp/modem_proc_img/build directories to find files that
    # were never moved to the config directory.
    #
    # The copy algorithm also had two phases.  In the first phase, config
    # files were in flat directories.  In the "new_config" phase, these
    # directories could be nested in a structure that would allow
    # "overlaying" the directory tree on top of the build component.  I.e.
    # the location of a file within this directory tree showed where the
    # file should be copied to in the build directory tree.
    #
    # Since we no longer copy the files, we don't care what this directory
    # structure is, but we still need to locate files within this directory
    # structure.
    #
    # We know to use the "new_config" model if the config/default directory
    # is present.
    #
    # The search order is:
    #
    #     Never nested:
    #
    #         build/ms
    #         build/bsp/modem_proc_img/build
    #         config
    #
    #     Nested if new_config:
    #
    #         config/default
    #         config/<chipset>
    #         config/<flavor>
    #         config/<purpose>
    #         config/<chipset>.<flavor>
    #         config/<chipset>.<flavor>.<purpose>
    #
    # The last instance of a file found is the one that we return.
    # --------------------------------------------------------------------------

    # Search paths
    global config_search_path_list

    def srch_dir(env, src_dict, src_dir, sources):
        # 'wc' means the string can have wildcards in it.

        # can't remove a source once it's been found, since it can contain wildcards in it
        # and some files can be found at some other location.
        for src_wc in sources:
            for src in env.GlobFiles(os.path.join(src_dir, src_wc)):
                # A dictionary is used so that files which are found first in the config search path list
                # can't be replaced by files of the same name deeper in the path list
                config_file = os.path.basename(src)
                if config_file not in src_dict.keys():
                    src_dict[config_file] = src

    # End of srch_dir()

    if env.get('ALLOW_CONFIG_OVERRIDE'):
        append_path_list = ['${BUILD_ROOT}/scripts/bsp/root_pd_img/build/${VARIANT}/',
                            '${ARTIFACTS}/scripts/bsp/root_pd_img/build/${VARIANT}/']
        append_config_paths(env, append_path_list)

    # A dictionary is used so that files which are found first in the config search path list
    # can't be replaced by files of the same name deeper in the path list
    src_dict = {}

    # Do we use the "new_config" algorithm (i.e. nested directories)?.

    do_nested_searches = env.PathExists("${BUILD_ROOT}/config/default/ms")

    # Split variant name into it constituent parts
    chipset, flavor, purpose = variant_name.split('.')

    # Find the image name for per-image config files
    image_name = ''
    if 'IMAGE_NAME' in env:
        image_name = env['IMAGE_NAME'].lower()
    else:
        env.PrintInfo("IMAGE_NAME not in env")

    # Now search possibly nested directories
    for config_search_path in config_search_path_list:
        directory = env.subst(config_search_path.path)
        search_dir = env.subst(directory.format(chipset=chipset,
                                                flavor=flavor,
                                                purpose=purpose,
                                                image_name=image_name))
        search_dir = os.path.normpath(search_dir)
        if do_nested_searches and config_search_path.is_nesting_allowed:
            for root, dirs, files in os.walk(search_dir):
                srch_dir(env, src_dict, root, sources)
        else:
            srch_dir(env, src_dict, search_dir, sources)

    return src_dict.values()

# End of find_sources()


#-------------------------------------------------------------------------------
# Find the specified Config files
#
def find_config_files(env, config_file_names, variant_name=None):

    if type(config_file_names) is not list:
        config_file_names = [config_file_names]

    if variant_name is None:
        # Variant name is used to find the specific config files for the
        # specified variant.
        variant_name = os.environ.get('VARIANT_NAME', '')

        if len(variant_name) == 0:
            raise Exception("VARIANT_NAME must be defined in the environment.")

    # Find the list of source files to copy

    src_list = find_sources(env, config_file_names, variant_name)

    src_list = [x.replace('\\', '/') for x in src_list]

    env.PrintInfo("env.FindConfigFiles() returning: " + ' '.join(src_list))

    return src_list

# End of find_config_files


# ------------------------------------------------------------------------------
# Return a list of search paths in which config files might be located
#
def find_config_paths(env, variant_name=None):

    if variant_name is None:
        # Variant name is used to find the specific config files for the
        # specified variant.
        variant_name = os.environ.get('VARIANT_NAME', '')

        if len(variant_name) == 0:
            raise Exception("VARIANT_NAME must be defined in the environment.")

    # Wild-card search paths are derived from config_search_path_list and it's extensions
    # first path found wins.
    global config_search_path_list

    if env.get('ALLOW_CONFIG_OVERRIDE'):
        override_list = [
            '${ARTIFACTS}/scripts/bsp/root_pd_img/build/${VARIANT}/',
            '${BUILD_ROOT}/scripts/bsp/root_pd_img/build/${VARIANT}/',
        ]
        prepend_config_paths(env, override_list)

    # Split variant name into it constituent parts
    chipset, flavor, purpose = variant_name.split('.')

    # Get the image root relative path
    image_root_rel = os.path.relpath(env['IMAGE_ROOT'],
                                     os.path.join(env['BUILD_ROOT'],
                                                  'build/bsp'))

    # Find the image name for per-image config files
    image_name = ''
    if 'IMAGE_NAME' in env:
        image_name = env['IMAGE_NAME'].lower()
    else:
        env.PrintInfo("IMAGE_NAME not in env")

    # Build list of interpolated search paths
    search_paths = []

    for config_search_path in config_search_path_list:
        wc_search_paths = []
        if config_search_path.extension is None:
            wc_search_paths = [config_search_path.path]
        else:
            for ext in config_search_path.extension:
                new_path = os.path.join(config_search_path.path, ext)
                wc_search_paths.append(new_path)

        for directory in wc_search_paths:
            directory = env.subst(directory)
            directory = directory.format(chipset=chipset,
                                         flavor=flavor,
                                         purpose=purpose,
                                         image_name=image_name,
                                         image_root_rel=image_root_rel)
            directory = directory.replace('\\', '/')
            directory = os.path.normpath(directory)
            if os.path.exists(directory):
                search_paths.append(directory)

    env.PrintInfo("env.FindConfigPaths() returning: " + ' '.join(search_paths))

    return search_paths


# End of find_config_paths

def add_rcinit_playlist_params(env, build_tags, image_units):
    # FOR SCONS TOOL EMITTERS TO PLACE OUTPUT PROPERLY
    if not os.path.exists(env.RealPath('${SHORT_BUILDPATH}')):
        if os.makedirs(env.RealPath('${SHORT_BUILDPATH}')):
            raise
    
    # NEVER POLLUTE ENV CONSTRUCTION ENVIRONMENT WHICH GETS INHERITED
    playlist_env = env.Clone()

    # PLAYLIST OUTPUT THIS LIBRARY
    rcinit_out_rcpl = playlist_env.RealPath('${SHORT_BUILDPATH}/rcinit.rcpl')
    playlist_env.AddRCInitPlaylist(build_tags, rcinit_out_rcpl)
    playlist_env.AddArtifact(build_tags, rcinit_out_rcpl)
    # Manage explicit detail outside of AU
    playlist_env.Depends(build_tags, rcinit_out_rcpl)
    # Manage explicit detail outside of AU
    image_units.append(rcinit_out_rcpl)

    # PLAYBOOK TXT OUTPUT THIS LIBRARY
    rcinit_out_txt = playlist_env.RealPath('${SHORT_BUILDPATH}/rcinit_output_log.txt')
    playlist_env.AddRCInitPlaybook(build_tags, rcinit_out_txt, None)
    playlist_env.AddArtifact(build_tags, rcinit_out_txt)
    # Manage explicit detail outside of AU
    playlist_env.Depends(rcinit_out_txt, rcinit_out_rcpl)
    # Manage explicit detail outside of AU
    image_units.append(rcinit_out_txt)
# End of add_rcinit_playlist_params


def add_rcinit_playbook_params(env, build_tags, image_units, image_objs, rcinit_playlist):
    # FOR SCONS TOOL EMITTERS TO PLACE OUTPUT PROPERLY
    if not os.path.exists(env.RealPath('${SHORT_BUILDPATH}')):
        if os.makedirs(env.RealPath('${SHORT_BUILDPATH}')):
            raise
    
    # Required for Compilation of Playbook
    env.RequirePublicApi(['DEBUGTOOLS', 'DAL', 'KERNEL', 'SERVICES'])
    env.RequireRestrictedApi(['DEBUGTOOLS', 'TMS_RESTRICTED'])
    
    # NEVER POLLUTE ENV CONSTRUCTION ENVIRONMENT WHICH GETS INHERITED
    playbook_env = env.Clone()
    
    # PLAYBOOK OUTPUT, IMAGE BUILD DIRECTORY
    rcinit_out_c = playbook_env.RealPath('${SHORT_BUILDPATH}/rcinit_autogen.c')
    # FROM INTERMEDIATES
    playbook_env.AddRCInitPlaybook(build_tags, rcinit_out_c, rcinit_playlist)
    rcinit_objs = env.AddObject(build_tags, rcinit_out_c)
    playbook_env.Depends(rcinit_out_c, rcinit_playlist)
    image_objs.append(rcinit_objs) # ADD PLAYBOOK AS AN IMAGE UNIT

    # PLAYBOOK OUTPUT, RCINIT_OUTPUT_LOG.TXT
    rcinit_out_txt = playbook_env.RealPath('${SHORT_BUILDPATH}/rcinit_output_log.txt')
    playbook_env.AddRCInitPlaybook(build_tags, rcinit_out_txt, None)
    playbook_env.AddArtifact(build_tags, rcinit_out_txt)
    playbook_env.Depends(build_tags, rcinit_out_txt)
    playbook_env.Depends(rcinit_out_txt, rcinit_out_c)
    image_units += [rcinit_out_txt] # ADD PLAYBOOK AS AN IMAGE UNIT


# End of add_rcinit_playbook_params

def init_target_variation(env):
   if 'BUILD_SCRIPTS_XML_ROOT' in env:
       xml_config = env['BUILD_SCRIPTS_XML_ROOT'] + "/xml_config.py"
       xml_variation = env['BUILD_ROOT'] + "/config/default/target_variation.xml"
       if env.PathExists(xml_config) and env.PathExists(xml_variation):
          env['TARGET_CONFIGURATOR'] = env['BUILD_SCRIPTS_XML_ROOT'] + '/xml_config.py'


# -------------------------------------------------------------------------------
# Append new search config paths
#
def append_config_paths(env, new_paths):
    global config_search_path_list
    if type(new_paths) is not list:
        new_paths = [new_paths]
    for new_path in new_paths:
        config_search_path_list.append(ConfigSearchPath(new_path, False))


# End of append_config_path

# -------------------------------------------------------------------------------
# Prepend new search config paths
#
def prepend_config_paths(env, new_paths):
    global config_search_path_list
    if type(new_paths) is not list:
        new_paths = [new_paths]
    pos = 0
    for new_path in new_paths:
        config_search_path_list.insert(pos, ConfigSearchPath(new_path, False))
        pos += 1

# End of prepend_config_path
