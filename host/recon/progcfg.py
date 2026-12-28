"""progcfg.py - the per-program configuration of the recon toolkit.

A program (codgen, popt, sld, ...) keeps a file `progcfg.py` in its directory compare/NAME with plain constants:

  NAME        program name, e.g. 'codgen'
  ORIG        path of the original below ORIG_ROOT, e.g. 'lib/codgen'
  ORIG_ROOT   the tree the original comes from (default ORIG_ROOT of host/tools/paths.sh; a path below the repository or an absolute one)
  OWN_LIM     end of the program part of the original (the C library follows), as an address
  LIBC_FROM   same, used by patterns.py of sld (usually == OWN_LIM)
  OWN_OBJ     regular expression of the object names that belong to the program (for the link map of our build)
  ORIG_BIN    original binary below ORIG_ROOT if it differs from ORIG (sld: 'bin/sld')
  ORIG_LIM    upper address limit for disassembling the original (default OWN_LIM; 0x10000 for stripped files)

Used by strictcmp, fncheck, inventory, own_table, rename (defaults in brackets):
  SEG         segmented code (False)
  CC          compiler in the emulator ('/bin/cc'; '/bin/scc' for segmented programs)
  SRCDIR      directory of our sources (src/common/cmd/NAME; src/common/cmd for a program of one file)
  LINKED      our linked program with symbols (SRCDIR/NAME, made by the Makefile)
  FINDINGS    findings.json of the program (compare/NAME)
  MODULES     C modules in link order, without .c
  D18         treat @r15 and %0000(r15) as equal in the comparisons (the original was compiled by a cc that never
              writes @r15; False)
  STRICT_INPUT  default input of strictcmp.py (LINKED)
  TABLES, DOCS  extra text files for rename.py (beside the sources, findings.json and the .md files of compare/NAME)

The directory is taken from the environment variable RECON_PROG: a program name (its compare/NAME) or a
directory; if it is not set, the current directory is used.
"""
import importlib.util
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../tools')); import paths

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(HERE, '..', 'tools')


def prog_dir():
    """the directory of the program: RECON_PROG (a directory, or a program name: compare/NAME), else the cwd"""
    p = os.environ.get('RECON_PROG') or os.getcwd()
    if '/' not in p:
        p = os.path.join(HERE, '..', '..', 'compare', p)
    return os.path.abspath(p)


def load():
    d = prog_dir()
    spec = importlib.util.spec_from_file_location('progcfg_local', os.path.join(d, 'progcfg.py'))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    m.DIR = d
    if not hasattr(m, 'ORIG_LIM'):
        m.ORIG_LIM = getattr(m, 'OWN_LIM', 0)
    if not hasattr(m, 'ORIG_BIN'):
        m.ORIG_BIN = m.ORIG
    m.ROOT = paths.WEGA_ROOT        # the system whose compiler builds
    m.ORIG_ROOT = os.path.join(paths.REPO, os.environ.get('ORIG_ROOT') or getattr(m, 'ORIG_ROOT', None) or paths.ORIG_ROOT)
    if '/bin/ccv' in getattr(m, 'CC', '') or '/bin/sccv' in getattr(m, 'CC', ''):
        m.CC = '/bin/scc' if '/bin/s' in m.CC else '/bin/cc'     # a program of 3.21: its old compiler is gone (302)
    if not hasattr(m, 'LIBC_FROM'):
        m.LIBC_FROM = getattr(m, 'OWN_LIM', 0)
    cmd = os.path.join(HERE, '..', '..', 'src', 'common', 'cmd')
    srcdir = os.path.join(cmd, m.NAME)
    if not os.path.isdir(srcdir) and os.path.isdir(os.path.join(cmd, 'cc', m.NAME)):
        srcdir = os.path.join(cmd, 'cc', m.NAME)     # the passes of the compiler (increment 155)
    defaults = {'SEG': False, 'CC': '/bin/cc', 'SRCDIR': os.path.normpath(srcdir if os.path.isdir(srcdir) else cmd),
                'MODULES': [], 'TABLES': [], 'DOCS': [], 'D18': False}
    for k, v in defaults.items():
        if not hasattr(m, k):
            setattr(m, k, v)
    if not hasattr(m, 'LINKED'):
        m.LINKED = os.path.join(m.SRCDIR, m.NAME)
    if not hasattr(m, 'STRICT_INPUT'):
        m.STRICT_INPUT = m.LINKED
    if not hasattr(m, 'FINDINGS'):
        m.FINDINGS = os.path.join(d, 'findings.json')
    m.EMU = os.environ.get('EMU', os.path.normpath(os.path.join(HERE, '..', 'z8k-emu', 'z8k-emu')))
    m.REPO = os.path.normpath(os.path.join(HERE, '..', '..'))    # the WEGA directory of the repository
    return m
