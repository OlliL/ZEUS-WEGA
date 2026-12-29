"""Configuration of the recon toolkit (host/recon/progcfg.py) for popt."""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'popt'
ORIG = 'lib/popt'
OWN_LIM = 0x4422   # the program part of /lib/popt ends here (markregs, the last function of z23.c); the libc follows
ORIG_LIM = 0x10000  # the original is stripped
OWN_OBJ = r'^(crt0|bss|z20|z21|z22|z23|crt0-popt)'

MODULES = ['z20', 'z21', 'z22', 'z23']
TABLES = []
D18 = True          # the old cc writes 0(fp) for @fp (v0, OLD_D18)
