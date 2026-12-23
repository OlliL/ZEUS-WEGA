"""Corpus of newgrp (host/recon/corpusrun.py): the original /bin/newgrp against the build (src/common/cmd/newgrp.c: V7 newgrp.c as WEGA
changed it, the shipped cc, libc-v12.a), on the cases of compare/newgrp/tests.txt (host/recon/casefile.py): the usage, an
unknown group, members and others, the password of a group; the shell started runs id on the terminal."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'newgrp'
ORIG = 'bin/newgrp'
PROG = 'newgrp'
CANDIDATES = {'wega': 'src/common/cmd/newgrp'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'newgrp')
