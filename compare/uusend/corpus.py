"""Corpus of uusend (host/recon/corpusrun.py): /bin/uusend. The cases are the blocks of
compare/uusend/tests.txt (host/recon/casefile.py: the format; the default step is uusend): the local copies (a file, stdin,
-m, -f into a directory), the usage and the errors. A remote destination (sys!file) runs uux, ~user writes below the
home or the public directory of the tree: not in the corpus. Every case has an expectation on the original, written from
the source."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'uusend'
ORIG = 'bin/uusend'
PROG = 'uusend'
SYSTEMS = ('wega',)	# ZEUS does not have it
ROOT_WRITES = ['usr/spool/uucppublic/', 'usr/man/', 'tmp/']	# the public directory, ~user
TESTS = os.path.join(HERE, 'tests.txt')


def generate(g):
    return casefile.generate(g, TESTS, 'uusend', prefix=['host: mkdir -p $Z8K_OVERLAY/etc && cp $CORPUS_OBJECTS/etc/passwd $Z8K_OVERLAY/etc/passwd'])
