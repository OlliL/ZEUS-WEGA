"""Corpus of plzsys (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py) and the cases of tests.txt."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import casefile  # noqa: E402
import passes  # noqa: E402
sys.path.insert(0, os.path.join(HERE, '..', 'plzsys'))
import plzhost  # noqa: E402

NAME = 'plzsys'
ORIG = 'usr/bin/plzsys'
PROG = 'plzsys'
CANDIDATES = {'host': 'host/PLZ/sys/plzsys'}
HOST_KNOWN = {x + '_p': 'the fixes of the port, more of them in one source than plzhost.py explains (host/PLZ/sys/README.md)' for x in (
    'z1_124', 'z1_153', 'z1_211', 'z1_235', 'z1_23', 'z1_245', 'z1_285', 'z1_291', 'z1_30', 'z1_323', 'z1_32', 'z1_480', 'z1_732', 'z1_788', 'z1_7', 'z1_859', 'p_call_res', 'p_const_misc', 'p_expr_l_sub')}
NATIVE_NA = ['target-u80', 'cat_arith_u80']	# not for a native program
host_keep = plzhost.keep	# the C99 port has fixes the native one does not have: which differences are theirs
host_fixed = plzhost.sys_fixed
SYSTEMS = ('wega',)	# ZEUS does not have it
TIMEOUT = 120


def generate(g):
    yield from passes.generate(g, PROG)
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'plzsys -l -e t.p', first='t.p')
