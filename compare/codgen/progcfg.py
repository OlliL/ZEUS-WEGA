"""Configuration of the recon toolkit (host/recon/progcfg.py) for codgen."""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'codgen'
ORIG = 'lib/codgen'
OWN_LIM = 0xbbc4   # the program part of the original ends here (the C library follows)
OWN_OBJ = (r'^(crt0|reader3|rdr3|local3|order3|match3|allo3|regallo3|comm3|table3_c|wrt3|regs3|lcl3|tr3|optim3)')
ORIG_LIM = 0x10000  # the original is stripped

MODULES = ['reader3', 'rdr3', 'local3', 'order3', 'match3', 'allo3', 'regallo3', 'comm3', 'table3', 'wrt3', 'regs3', 'lcl3', 'tr3', 'optim3']
TABLES = []
D18 = True          # the old cc writes 0(fp) for @fp (v0, OLD_D18)
