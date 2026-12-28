"""Corpus of ccrun (host/recon/corpusrun.py): what a compiled program does, not its code (that: compare/compiler, cchain). The programs of
compare/ccrun/prog, one per subject, each a row of small tests, are compiled by cc and scc at every level (none, -O1 to -O5) and run; what they print is compared
with prog/NAME.out, the output of the same program made by gcc (-std=gnu89 -fsigned-char -fwrapv), and must be the same at every level. A new test: a line
or two in the program of its subject, the names beginning with tN, a call in main() and the new .out."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'ccrun'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
TIMEOUT = 300
SRC = os.path.join(HERE, 'prog')
# levels that give a wrong result: issue #818 (increment 318)
NOLEVEL = {'nested': (3,)}


def generate(g):
    for f in sorted(os.listdir(SRC)):
        if not f.endswith('.c'):
            continue
        n = f[:-2]
        files = {x: open(os.path.join(SRC, x), encoding='latin-1').read() for x in (f, n + '.out')}
        for cc in ('cc', 'scc'):
            text = ['step: /bin/%s $V -o x %s' % (cc, f), 'expect: exit 0', "step: /bin/sh -c './x >res'", 'expect: exit 0', 'step: /bin/cmp res %s.out' % n, 'expect: exit 0', 'host: rm -f x %s.o' % n]
            yield casefile.one(g, '%s_%s' % (n, cc), files, text + ['variant:'] + ['variant: -O%d' % i for i in range(1, 6) if i not in NOLEVEL.get(n, ())])
