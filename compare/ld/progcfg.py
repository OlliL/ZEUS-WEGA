"""Configuration of the recon toolkit (host/recon/progcfg.py) for ld (nonsegmented, stripped)."""
import atexit
import importlib.util
import json
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths
import shlex
import shutil
import tempfile
import threading

NAME = 'ld'
ORIG = 'bin/ld'
OWN_LIM = 0x2c4c    # the own code of /bin/ld ends here; shipped libc members follow (host/recon/libc.py members)
ORIG_LIM = 0x10000  # the original is stripped
OWN_OBJ = r'^(crt0|copyname|printname|symbols|ld)'
CC = '/bin/cc'
MODULES = ['ld', 'copyname', 'printname', 'symbols']   # link order of the own modules
TABLES = []

REPO_ = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))


