"""Configuration of the recon toolkit (host/recon/progcfg.py) for cparse (/lib/cparse of ZEUS 3.21: segmented E611, separate
I and D, stripped; the tools with WEGA_ROOT=$ZEUS_ROOT, compiled by sccvz: FNC_ROOT=$OLDROOT FNC_CC=/bin/sccvz).

cparse is pass 1 of cc (PCC front end): it reads the cpp output from stdin and writes base.I (intermediate text for
codgen), base.D (data and string literals as cas text) and base.S (symbol table) for `cparse -E base`. WEGA 3.1's was a
nonsegmented program built by ccv0p (tag v3.1-wega); ZEUS built it segmented with its scc (increment 210).
"""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../host/tools')); import paths

NAME = 'cparse'
ORIG = 'lib/cparse'
OWN_LIM = 0xc930    # the own code ends here (segment 0); fltioc of the slibc follows
ORIG_LIM = 0x10000  # the original is stripped
SEG = True
OWN_OBJ = r'^(scrt0|cgram1|xdefs1|scan1|pftn1|trees1|optim1|code1|local1|comm1|vinit1|sym1|sym2)'
CC = '/bin/sccvz'
# modules in the order of their SCCS stamps in the data of /lib/cparse (optim and common are files included by
# optim1.c and comm1.c, guess from PCC; cgram1.y is made into cgram1.c by yacc)
MODULES = ['cgram1', 'xdefs1', 'scan1', 'pftn1', 'trees1', 'optim1', 'code1', 'local1', 'comm1', 'vinit1', 'sym1', 'sym2']
TABLES = []

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
