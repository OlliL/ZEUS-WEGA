"""Corpus of the tar of ZEUS 3.21 (host/recon/corpusrun.py): /bin/tar (src/zeus/cmd/tar.c), on the
cases of compare/tarzeus/tests.txt (host/recon/casefile.py). WEGA has a tar of its own (compare/tar, src/wega/cmd/tar.c); the cases both
have go back to it, with what the tar of ZEUS says and does. The cases run in the guest /tmp (IN_TMP), so that pwd finds /tmp/CASE; every
file has the time 1988-03-04 05:06:07 UTC before the case starts."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'tarzeus'
ORIG = 'bin/tar'
PROG = 'tar'
SYSTEMS = ('zeus',)	# the tar of WEGA is another program: compare/tar
VERSION = '3.21'
TIMEOUT = 60
IN_TMP = True
TOUCH = "host: find . -exec touch -h -d '1988-03-04 05:06:07 UTC' {} +"


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'tar tf t.in', prefix=[TOUCH])
