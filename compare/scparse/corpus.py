"""Corpus of scparse (host/recon/corpusrun.py): the cases of cparse (compare/cparse/corpus.py) with the segmented pass."""
import importlib.util
import os

_s = importlib.util.spec_from_file_location('cparse_corpus', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'cparse', 'corpus.py'))
_c = importlib.util.module_from_spec(_s)
_s.loader.exec_module(_c)

NAME = 'scparse'
ORIG = 'lib/scparse'
PROG = 'scparse'
CANDIDATES = {'wega': 'src/common/cmd/cc/cparse/build/seg/scparse', 'host': 'host/cc/cparse/scparse'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
ROOT_FILES = _c.ROOT_FILES
PREP_FILES = _c.PREP_FILES
normalize = _c.normalize
host_fixed = _c.host_fixed
SHIPPED_FIXED = _c.SHIPPED_FIXED


def generate(g):
    yield from _c.generate(g, PROG)
