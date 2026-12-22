"""Configuration of the recon toolkit (host/recon/progcfg.py) for codgen (/lib/codgen of ZEUS 3.21: tools with WEGA_ROOT=$ZEUS_ROOT;
compiled by ccvz: FNC_ROOT=$OLDROOT FNC_CC=/bin/ccvz; WEGA 3.1's by ccv0p: tag v3.1-wega)."""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'codgen'
ORIG = 'lib/codgen'
OWN_LIM = 0xb932   # the program part of the original ends here (fseek of libc-v15 follows: libc.py walk; ZEUS 3.21)
OWN_OBJ = (r'^(crt0|reader3|rdr3|local3|order3|match3|allo3|regallo3|comm3|table3_c|wrt3|regs3|lcl3|tr3|optim3)')
ORIG_LIM = 0x10000  # the original is stripped

MODULES = ['reader3', 'rdr3', 'local3', 'order3', 'match3', 'allo3', 'regallo3', 'comm3', 'table3', 'wrt3', 'regs3', 'lcl3', 'tr3', 'optim3']
TABLES = []
CC = '/bin/ccvz'
