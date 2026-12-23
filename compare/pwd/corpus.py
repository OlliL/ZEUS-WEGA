"""Corpus of pwd (host/recon/corpusrun.py): the original /bin/pwd against the build (src/common/cmd/pwd, pwd.c of System III with
the WEGA sccsid and the order of its globals, ccv0, libc-v1.a), on the cases of compare/pwd/tests.txt
(host/recon/casefile.py): directories below the root of the emulator the directory of a case (outside the root of the emulator the guest
sees the path of the host; after_step writes the directory of the case as CASEDIR). Not in the corpus: the messages
(a directory without permission or a removed one)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'pwd'
ORIG = 'bin/pwd'
PROG = 'pwd'
CANDIDATES = {'wega': 'src/common/cmd/pwd'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True	# called by its path from a shell
TIMEOUT = 60


def after_step(argv, rc, out, err, rd):
    """the directory of the case depends on the run; a name of the host path longer than 14 characters comes back cut to
    14 (DIRSIZ: pwd reads the names of the directories)"""
    for d in (os.path.realpath(rd), rd):
        out = out.replace(d, 'CASEDIR').replace('/'.join(c[:14] for c in d.split('/')), 'CASEDIR')
    return out, err


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'pwd')
