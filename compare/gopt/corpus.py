"""Corpus of gopt (host/recon/corpusrun.py): every C source of src/common/cmd and src/common/lib, made into x.I, x.D, x.S by the original
cc and by the original scc (`-S -:d`), then `gopt -1 -E x` ... `gopt -5 -E x` (scc: `gopt -Z -N -E x`, as cc and scc call it)
one after the other on the same files: its output and the files (gopt appends the floating constants to x.D) are compared;
the original against the shipped build and the host build. The settings of the reconstruction tools stay in progcfg.py."""
import functools
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import corpusc  # noqa: E402

NAME = 'gopt'
ORIG = 'lib/gopt'
PROG = 'gopt'
CANDIDATES = {'wega': 'src/common/cmd/cc/gopt/gopt', 'host': 'host/cc/gopt/gopt'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
# the longest corpus (942 inputs, 5 levels each): 6 jobs instead of the 2 that checkall gives (owner 2026-11-22)
JOBS = 6
TIMEOUT = 60
PASSES = {'cc': ('/bin/cc', ['bin/cc', 'lib/cpp', 'lib/cparse', 'usr/include'], ''),
          'scc': ('/bin/scc', ['bin/scc', 'lib/cpp', 'lib/scparse', 'usr/include'], '-Z ')}

# gopt follows a null pointer at a block that nothing reaches (KNOWLEDGE.md, the machine gives SIGSEGV): with a segment 0 of zeros it goes on
SEG0 = 'machine: segment0\n'


def generate(g):
    for kind, (cc, files, z) in PASSES.items():
        prep = functools.partial(corpusc.prepare_ids, cc=cc)
        text = SEG0 + ''.join('step: gopt %s-%d -E x\n' % (z, n) for n in range(1, 6))
        for src in g.c_sources():
            yield g.case(src, prep, text, prep_files=files, name=g.name(src) + '.' + kind)
        # the cases of compare/cparse/cases
        seg = 's' if kind == 'scc' else ''
        prep = functools.partial(corpusc.prepare_passes, seg=seg)
        for src in corpusc.pass_cases():
            levels = corpusc.gopt_levels(src)
            if levels:
                yield g.case(src, prep, SEG0 + ''.join('step: gopt %s-%d -E x\n' % (z, n) for n in levels),
                             prep_files=['lib/cpp', 'lib/%scparse' % seg, 'usr/include'], name=g.name(src) + '.' + kind)
