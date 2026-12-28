"""Corpus of libdm (host/recon/corpusrun.py): the members of /usr/lib/libdm.a, /usr/lib/slibdm.a that run in a program of the system: abs atoi cnvt decimal length swab swap
goodmagic readsym symscan, taken out of the library and linked by name, on the cases of compare/libdm/tests.txt. The others (startup, exit, tabs, defs, io, chario, drivers,
proto and what calls them: read write open lseek close getc putc printf) are for a program that runs on the machine alone, with the terminal and a host behind its lines:
they cannot be tested here, and nothing links with them (issue #605)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'libdm'
ORIG = 'bin/cc'
PROG = 'cc'
SYSTEMS = ('zeus', 'wega')
VERSION = '3.3'
TIMEOUT = 30


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'cc')
