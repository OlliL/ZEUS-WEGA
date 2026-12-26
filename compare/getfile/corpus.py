"""Corpus of getfile (host/recon/corpusrun.py): the original /bin/getfile against the build (src/common/cmd/remote/getfile.c: getfile.c of ZEUS set back to
1.6, ccvm and libc), on the cases of compare/getfile/tests.txt (host/recon/casefile.py): the summary
without files, the options, a transfer whose partner answers from the standard input (none, a refusal, a file)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'getfile'
ORIG = 'bin/getfile'
PROG = 'getfile'
INSTALLED = True	# the steps through sh -c must find the candidate
CANDIDATES = {'wega': 'src/common/cmd/remote/getfile'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 90


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'getfile', prefix=['machine: pace 10 10', 'machine: time 600000000'])	# ls -l shows the times of the files
