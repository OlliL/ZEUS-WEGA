"""Corpus of learn (host/recon/corpusrun.py): the cases of compare/learn/tests.txt; WEGA's speaks German: every system has its own results."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'learn'
ORIG = {'zeus': 'usr/bin/learn', 'wega': 'z/bin/learn'}
PROG = 'learn'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.21'
TIMEOUT = 60


# ls -l in a lesson: the owner is the user of the host, the date that of the run
LS = re.compile(r'(?m)^(-[rwx-]{9} +\d+) \S+ +\S+( +\d+) [A-Z][a-z][a-z] [ \d]\d [ \d]\d[:\d]\d\d ')


def after_step(argv, rc, out, err, rd):
    out, err = (LS.sub(r'\1 owner group\2 date ', t.decode('latin-1')).encode('latin-1') if isinstance(t, bytes) else LS.sub(r'\1 owner group\2 date ', t) for t in (out, err))
    nl = '\r\n' if isinstance(out, str) else b'\r\n'
    key = 'laeuft' if isinstance(out, str) else b'laeuft'
    out = out.replace(key + nl + nl, key + nl)	# the new line of the shell behind the interrupt key: under load it is not always there (case interrupt)
    if rc == -13:	# SIGPIPE: how far the last message came before the signal depends on the load
        err = err.rstrip(b'\n' if isinstance(err, bytes) else '\n')
    return out, err


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'learn -. sub')
