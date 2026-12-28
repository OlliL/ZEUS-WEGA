"""Corpus of libdm (host/recon/corpusrun.py): the members of /usr/lib/libdm.a, /usr/lib/slibdm.a that run in a program of the system: abs atoi cnvt decimal length swab swap
goodmagic readsym symscan, taken out of the library and linked by name; the terminal (read, getchar, drivers) with a monitor of the test; a program for the bare machine is
only linked: the others (startup, exit, io, chario, proto and what calls them) run on the machine alone, with the monitor of its PROM and a host behind its lines."""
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
