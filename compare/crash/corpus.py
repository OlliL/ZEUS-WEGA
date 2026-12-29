"""Corpus of crash of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/crash against the shipped build of src/zeus/cmd/crash, on the
cases of compare/crash/tests.txt (host/recon/casefile.py): the commands are the input, the arguments a small dump and its name list
(mkdump.py: files d and n of every case). WEGA has no crash."""
import functools
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import mkdump  # noqa: E402

NAME = 'crash'
ORIG = 'etc/crash'
PROG = 'crash'
CANDIDATES = {'wega': 'src/zeus/cmd/crash/crash'}
SYSTEMS = ('zeus',)
VERSION = '3.21'
TIMEOUT = 20


def prepare(prep, src, work):
    prep(src, work)
    for f, data in zip('dn', mkdump.build()):
        with open(os.path.join(work, f), 'wb') as fh:
            fh.write(data)
    return True


class Gen:
    """the cases of casefile with the dump beside their files"""
    def __init__(self, g):
        self.g = g

    def case(self, src, prep, text, **kw):
        return self.g.case(src, functools.partial(prepare, prep), text, **kw)


def generate(g):
    return casefile.generate(Gen(g), os.path.join(HERE, 'tests.txt'), 'crash d n\nstdin: t.in', prefix=['env: TZ=GMT0'])
