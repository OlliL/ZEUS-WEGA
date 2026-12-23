"""Corpus of putfile (host/recon/corpusrun.py): the original /bin/putfile against the build (src/common/cmd/remote/putfile.c: putfile.c of ZEUS set back to
1.5, ccvm and libc), on the cases of compare/putfile/tests.txt (host/recon/casefile.py): the summary,
the options, a missing and an empty file, a transfer whose partner answers from the standard input."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'putfile'
ORIG = 'bin/putfile'
PROG = 'putfile'
CANDIDATES = {'wega': 'src/common/cmd/remote/putfile'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 30


def normalize(name, data):
    """a directory sent as a file: the i-numbers of . and .. are those of the host, and with them the check sum in front of the last byte"""
    if not isinstance(data, str) or not re.search(r'\.\0{13}', data):
        return data
    data = re.sub(r'(?s)..\.\0{13}..\.\.\0{12}', '(. and ..)', data)
    return re.sub(r'(?s)(\x03).(\x18)', r'\1s\2', data)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'putfile')
