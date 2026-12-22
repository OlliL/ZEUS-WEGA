"""Configuration of the recon toolkit (host/recon/progcfg.py) for cas (segmented, built by an older scc we do not have).

The corpus: compare/cas/corpus.py.
"""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'cas'
ORIG = 'bin/cas'
OWN_LIM = 0x9694    # the own code of /bin/cas ends here (listing.c); the members of slibc follow
ORIG_LIM = 0x10000  # the original is stripped
SEG = True
CC = '/bin/scc'
MODULES = ['ifile', 'instr', 'scanner', 'main', 'nodes', 'parser', 'pst', 'subr', 'symbols', 'ssymtab', 'table1', 'table2', 'locntr',
           'expr', 'p2loop', 'ofile', 'gen', 'assemble', 'getops', 'error', 'pstab', 'jpr', 'jpr2', 'optim', 'listing', 'stable', 'itable', 'ntable']
NOOPT = ('parser', 'assemble')
EXTRA_FUNCS = {'yyparse': {'file': 'parser.y', 'orig': '0x1ff6', 'status': 'open'}}    # not listed by check.sh
