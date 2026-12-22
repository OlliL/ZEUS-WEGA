"""Corpus of cu (host/recon/corpusrun.py): the original /usr/bin/cu against the build (src/common/cmd/cu), on the cases of
compare/cu/tests.txt (host/recon/casefile.py): the man page (cu.1) and every message and option of the source (Plexus cu.c with the changes of WEGA (3.6), -Dddt, the shipped cc, libc-v15)."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'cu'
ORIG = 'usr/bin/cu'
PROG = 'cu'
CANDIDATES = {'wega': 'src/common/cmd/cu'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 90
ROOT_WRITES = ['usr/lib/uucp/', 'usr/spool/uucp/']


def mixed(text, start, end, after=0):
    """the characters from behind START (its last occurrence when after, the line of it left as it is) to END in the order of the alphabet"""
    i = text.rfind(start) if after else text.find(start)
    if i < 0:
        return text
    i = text.find('\n', i) + 1 or len(text)
    j = text.find(end, i) if end else len(text)
    if j < 0:
        return text
    return text[:i] + ''.join(sorted(text[i:j])).strip() + '\n' + text[j:]


def after_step(argv, rc, out, err, rd):
    """-d: two processes write to the terminal at the same time, a character at a time: the two sides of a connection when they start
    (behind "Connected"), and the process that ends with its child that removes the lock file (behind the last call of die): there
    only the characters are compared, not their order. "after N bytes": N is no number of the program (an int for a long: KNOWLEDGE.md),
    another one in another build"""
    out, err = [re.sub(r'after \d+ bytes', 'after N bytes', t) for t in (out, err)]
    if '-d' in argv:
        out, err = [mixed(mixed(t, 'Connected', 'login: '), 'call die(', '', 1) for t in (out, err)]
    return out, err


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'cu', prefix=['machine: pace 10 4'])
