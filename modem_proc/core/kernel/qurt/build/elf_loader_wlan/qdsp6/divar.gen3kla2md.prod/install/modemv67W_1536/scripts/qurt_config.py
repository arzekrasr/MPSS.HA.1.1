#=============================================================================
#
#                                    qurt_config.py
#
# GENERAL DESCRIPTION
#
# EXTERNAL FUNCTIONS
#        None.
#
# INITIALIZATION AND SEQUENCING REQUIREMENTS
#        None.
#
#             Copyright (c) 2013  by Qualcomm Technologies, Inc.  All Rights Reserved.
#=============================================================================
#!/usr/bin/env python

class qurt_config:
    def genheader_subcommand(self, arglist):
        from lib.genheader import genheader_cmd
        return genheader_cmd(arglist)
    def genkernel_subcommand(self, arglist):
        from lib.genkernel import genkernel_cmd
        return genkernel_cmd(arglist)
    def update_subcommand(self, arglist):
        from lib.merge import merge_cmd
        return merge_cmd(arglist)
    def dump_subcommand(self, arglist):
        from lib.merge import dump_cmd
        return dump_cmd(arglist)
    def usage(self):
        cmds = sorted([z.rsplit('_',1)[0] for z in dir(self) if z.endswith('_subcommand')])
        str = 'First argument must be one of:\n  ' + ', '.join(cmds)
        raise Exception(str)
    def run_command(self, argv):
        from traceback import format_exc as tbstr
        progname = argv[0]
        try:
            print ' '.join(argv)
            raw_args = argv[1:]
            args = [s for s in raw_args if not s == '--traceback']
            if args == raw_args:
                tbstr = None
            try:
                subfunc = getattr(self, '%s_subcommand' % args[0])
            except StandardError:
                self.usage()
            return subfunc(args[1:])
        except (SystemExit, KeyboardInterrupt):
            raise
        except Exception, err:
            import sys
            if tbstr:
                print >> sys.stderr, tbstr()
            print >> sys.stderr, '%s: Error:\n*** %s' % (progname, err)
        except:
            raise
        return 1
    def main(self):
        import sys
        sys.exit(self.run_command(sys.argv))

def attach_config_vars(cfg):
    #
    #  This function is called by the kernel build procedure
    #   to get access to the configuration variable database.
    #
    import os
    import imp
    lib = imp.load_module('lib',*imp.find_module('lib',[os.path.dirname(__file__)]))
    from lib.genkernel import QurtVars
    QurtVars(cfg)

if __name__ == '__main__':
    qurt_config().main()    # Never returns

# Signatures of the files that this depends on
# 5a598cbf003ff5ef84844582e5da6faa /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/cust_config_template.c
# be09472bc764a961339ced459606d334 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/default_build_config.def
# 07dfcadf69d3c99e199580600069c73b /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/static_build_config.def
# 5bdb8cd95cf82507b4b103ed57bad354 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/qurt_tlb_unlock.xml
# 9bce273dd40d97cd28da88b56dad096d /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/qurt_default.lcs
# 686de766638aa886234d804bfc5fa393 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/qurt_whitelist.txt
# ea706f2613f4343bac4875af4b5850c5 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/qdi_init_template.c
# 82fc44b8836571a8c447b8f56aec59d9 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/__init__.py
# df95cfea7f7213272a0c81d88cce6d91 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/basefile.py
# a6dc1dcc25d743305e9d69b1142de2e7 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/build_qurt_config.py
# 55dbbf6bfbb4d869adbf951edf632611 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/build_xml.py
# 85e859bda2fdff771c632babdb0959ca /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/cfgvars.py
# e036c955c0668336bd2c2b5fee34dc37 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/elf_info_patch.py
# d4c642fd3075eb4088d0703f4f10a0ea /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/ezxml.py
# 9abba5ff04b9d874acb683fe26123b2b /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/genheader.py
# 91ae95ca59bbeed778dac0d1bc807240 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/genkernel.py
# c083132b08dbc9fe4f0e2ad37e4cab81 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/interrupt_xml.py
# 32d6bd5cfb04dfc0878857d4ad3f3fba /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/ecc_xml.py
# 562783b078197a6b6a4fee2ea8fd4c8f /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/kernel_xml.py
# f25b832c996f766f5c536d582879add2 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/l2cfg_xml.py
# 3a0aef55a15908c26836df158932971c /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/machine_xml.py
# 5c080a7e22ce10d07f7b664bf939abc7 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/merge.py
# 3d5008ec9d0bc9b925dc044210fbdc25 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/parse_build_params.py
# 686ffcbee7ba7be53a67cb70ebcfb768 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/parse_spec.py
# baf42f087ff24df6851cc43c00894cda /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/physpool_xml.py
# 1ec90f5d49dba7bdb3eac82991bf7894 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/process_class.py
# 2f2fedcdb4b3cc21953ec80c5d149443 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/program_xml.py
# ca6baa8f299f113b3f93a8cb4c1f45ec /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/qiblog.py
# b4442bb994d14577e57fff15eb04bab6 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/qurt.py
# e71c9b3c76488ecfee06a27e40f1c657 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/StaticSyscfgComposer.py
# 879b609824b7539b2c49ba416678f4b6 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/build_params.txt
# 5a598cbf003ff5ef84844582e5da6faa /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/Input/cust_config.c
# 806371b2e4182848084700038a9ac190 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/qurt-image-build.py
# 6fbc54ade5448e17da47610bda8a2507 /local/mnt/workspace/CRMBuilds/MPSS.HA.1.1-00413-DIVAR_GENSP_PACK-1_20230710_005621/b/modem_proc/core/kernel/qurt/build/elf_loader_wlan/qdsp6/divar.gen3kla2md.prod/install/modemv67W_1536/scripts/lib/qurt_consts.py
