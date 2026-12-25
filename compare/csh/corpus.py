"""Corpus of csh (host/recon/corpusrun.py): the original /bin/csh against the build. The cases are the blocks of
compare/csh/tests.txt (host/recon/casefile.py: the format; the default step is csh t.in: a script). They cover WEGA's
changes (echo escapes and -n, the environment as shell variables, if( and while(, unsetenv, ignoreexit, nice, the
type of a script by its first line, exportpath) and the Berkeley builtins, expressions, globbing, history, aliases and
the errors. The cases tty-* run on the kernel's terminal, each line typed behind the prompt
(an error throws away what is typed ahead): history, the errors, jobs, mail. Every case
has an expectation on the original, written from the source."""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
NAME = 'csh'
ORIG = 'bin/csh'
PROG = 'csh'
CANDIDATES = {'wega': 'src/common/cmd/csh/csh'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INSTALLED = True	# it starts itself for scripts and here documents (/bin/csh)
TIMEOUT = 40
TESTS = os.path.join(HERE, 'tests.txt')


def generate(g):
    return casefile.generate(g, TESTS, 'csh t.in')


def after_step(argv, rc, out, err, rd):
    """the line of `time` (and of `time -v`): its numbers are those of the host"""
    return tuple(re.sub(r'\d+\.\d user-sec\., \d+\.\d system-sec\., \d+:\d+ real-time, \d+% of', '0.0 user-sec., 0.0 system-sec., 0:00 real-time, 0% of',
                        re.sub(r'\d+\.\du \d+\.\ds \d+:\d+ \d+%', '0.0u 0.0s 0:00 0%', t)) for t in (out, err))
