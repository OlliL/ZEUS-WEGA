"""Configuration of the recon toolkit (host/recon/progcfg.py) for cpp (/lib/cpp of ZEUS 3.21: tools with WEGA=$ZEUS_ROOT),
built with ccvz and libc-v15 (increment 210; WEGA 3.1's by ccv0p, -H and libc-v2: tag v3.1-wega)."""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'cpp'
ORIG = 'lib/cpp'
OWN_LIM = 0x2286    # the own code ends here (the last ret of yyparse); fopen of the libc follows (ZEUS 3.21)
ORIG_LIM = 0x10000  # the original is stripped
OWN_OBJ = r'^(crt0|cpp|cpy)'
MODULES = ['cpp', 'cpy']
TABLES = []
D18 = True
COMBINED = True    # code and data together (strictcmp.py)


