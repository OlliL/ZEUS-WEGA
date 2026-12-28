"""Corpus of scchain (host/recon/corpusrun.py): scc with all its passes, compiled (-c, -O, -S) and linked: the programs of compare/cchain/link and those of
compare/objects/prog, with the checked in start-up file and library in the place of the system's. The passes one by one: compare/compiler."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'scchain'
ORIG = 'bin/scc'
PROG = 'scc'
CANDIDATES = {'host': 'host/cc/scc'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each
VERSION = '3.21'
TIMEOUT = 120
LIBS = {'lib/scrt0.o': 'seg/crt0.o', 'lib/slibc.a': 'seg/slibc.a'}
LINK = os.path.join(HERE, '..', 'cchain', 'link')


def host_setup(progdir):
    """the driver finds its passes next to its executable (host/cc): the program of the case becomes a link to it"""
    p = os.path.join(progdir, PROG)
    os.remove(p)
    os.symlink(os.path.realpath(os.path.join(HERE, '..', '..', CANDIDATES['host'])), p)


TMPNAME = re.compile(rb'cc\.[0-9][0-9.o\0]{4}')


def programs(d):
    """the files of the case; the number of the process in the name of the object file (cc.100.o), which ld keeps in the symbol table, blanked"""
    return {n: TMPNAME.sub(b'cc.#####', open(os.path.join(d, n), 'rb').read()) for n in os.listdir(d) if os.path.isfile(os.path.join(d, n))}


host_keep = programs


def host_fixed(name, native, host, kept, d):
    """only the number of the process differs"""
    return 'pid' if native['steps'] == host['steps'] and kept == programs(d) else None


def generate(g):
    pre = ('machine: pids', 'host: mv lib $Z8K_OVERLAY/lib')
    for f in sorted(os.listdir(LINK)):
        if f.endswith('.c'):
            n = f[:-2]
            files = dict(casefile.objects(LIBS), **{f: open(os.path.join(LINK, f), encoding='latin-1').read()})
            text = 'step: {p} -c $V {n}.c\nstep: {p} $V -o {n}.out {n}.o\nstep: {p} -s $V -o {n}.s.out {n}.c\n'.format(p=PROG, n=n)
            yield casefile.one(g, 'link_' + n, files, list(pre) + text.split('\n')[:-1] + ['host: rm -r $Z8K_OVERLAY/lib', 'variant:', 'variant: -O'])
    for n, src in (('calc', ('calc.c', 'calc2.c')), ('words', ('words.c',)), ('eco', ('eco.c',)), ('tab', ('tab.c',)), ('fac', ('fac.c',))):
        files = casefile.objects(dict(LIBS, **{s: 'prog/' + s for s in src + (('calc.h',) if n == 'calc' else ())}))
        yield casefile.one(g, n, files, list(pre) + ['step: %s $V -S %s' % (PROG, ' '.join(src)), 'step: %s $V -o %s %s' % (PROG, n, ' '.join(src)),
                                                    'host: rm -r $Z8K_OVERLAY/lib', 'variant:', 'variant: -O', 'variant: -O -i'])
