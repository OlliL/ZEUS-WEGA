"""Corpus of the segmented C compiler chain (host/recon/corpusrun.py): as compare/cchain with scc and the segmented passes."""
import importlib.util
import os

_s = importlib.util.spec_from_file_location('cchain_corpus', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'cchain', 'corpus.py'))
_c = importlib.util.module_from_spec(_s)
_s.loader.exec_module(_c)

NAME = 'scchain'
ORIG = 'bin/scc'
PROG = 'scc'
PASSES = {'cpp': ('host/cc/cpp/cpp', 'lib/cpp'), 'cparse': ('host/cc/cparse/scparse', 'lib/scparse'), 'codgen': ('host/cc/codgen/scodgen', 'lib/scodgen'),
          'popt': ('host/cc/popt/spopt', 'lib/spopt'), 'cas': ('host/cas/cas', 'bin/cas'), 'ld': ('host/ld/sld', 'bin/sld')}
CRT0, LIBC = 'lib/scrt0.o', 'lib/slibc.a'
CANDIDATES = {'host': 'host/cc/scc'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
ZEUS = tuple(PASSES)	# the passes that are ZEUS 3.21's: all (compare/cchain/corpus.py)
DEPENDS, ROOT_FILES, COMPANIONS = _c.derived(PASSES, CRT0, LIBC, ZEUS, ORIG)
HOST_ENV = _c.HOST_ENV
host_setup = _c.make_host_setup(PROG, CANDIDATES['host'])
normalize = _c.normalize
host_fixed = _c.host_fixed


def generate(g):
    return _c.generate_for(g, PROG)
