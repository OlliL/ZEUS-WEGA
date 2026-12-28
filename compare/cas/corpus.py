"""Corpus of cas (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py) and the cases of tests.txt."""
import glob
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import casefile  # noqa: E402
import passes  # noqa: E402

NAME = 'cas'
ORIG = 'bin/cas'
PROG = 'cas'
CANDIDATES = {'host': 'host/cas/cas'}
HOST_KNOWN = {'syntax-3': 'issue #59', 'syntax-4': 'issue #59', 'he_0459_s': 'issue #60', 'expr-reloc-3_f16_s': 'issue #60', 'short-0_f2[07]_s': 'issue #60'}
NATIVE_NA = ['space', 'signal-tty', '*-segv']	# not for a native program
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120


def after_step(argv, rc, out, err, rd):
    src = [w for w in argv if w.endswith('.s')]
    if rc != 0:
        err = ''.join(l for l in err.splitlines(True) if not l.startswith('Warning'))
        for b in src:
            b = b[:-2]
            for f in [b + '.o', b + '.i'] + glob.glob(os.path.join(rd, glob.escape(b) + '.l*')):
                f = os.path.join(rd, f)
                if os.path.exists(f):
                    os.remove(f)
    return out, err


def normalize(what, data):
    if what.endswith('.i') and isinstance(data, bytes):
        return bytes(len(data))
    return data


def generate(g):
    yield from passes.generate(g, PROG, 'machine: segment0\n')
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'cas')
