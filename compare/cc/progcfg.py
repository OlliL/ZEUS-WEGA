"""Configuration of the recon toolkit (host/recon/progcfg.py) for the driver cc, scc (/bin/cc of ZEUS 3.21, driver.c 1.4: one
program, scc by its name; tools with WEGA=$ZEUS_ROOT), libc-v15 (increment 210; WEGA 3.1's two by ccvw and libc-v8: tag v3.1-wega)."""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'cc'
ORIG = 'bin/cc'
OWN_LIM = 0x1792    # the own code ends here; the libc follows
ORIG_LIM = 0x10000  # the original is stripped
OWN_OBJ = r'^(crt0|cc)'
MODULES = ['cc']
TABLES = []
D18 = True
