"""Corpus of the driver scc (host/recon/corpusrun.py): the command lines of compare/cc/cmdlines.txt (see compare/cc/corpus.py)."""
import importlib.util
import os

_s = importlib.util.spec_from_file_location('cc_corpus', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'cc', 'corpus.py'))
_c = importlib.util.module_from_spec(_s)
_s.loader.exec_module(_c)

NAME = 'scc'
ORIG = 'bin/scc'
PROG = 'scc'
CANDIDATES = {'wega': 'src/common/cmd/cc/build/nonseg/cc', 'host': 'host/cc/scc'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
normalize = _c.normalize
host_setup = _c.make_host_setup(PROG, CANDIDATES['host'])


def generate(g):
    yield g.case(None, None, _c.lines_case(PROG), name='cmdlines')
    yield g.case(None, None, _c.fpp_case(PROG), name='cmdlines-fpp')
