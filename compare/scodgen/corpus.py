"""Corpus of scodgen (host/recon/corpusrun.py): every C source of src/common/cmd and src/common/lib, made into x.I, x.D, x.S by the original
scc (`-S -:d`), then `scodgen -E x` < x.I (its assembler output is compared); the original against the shipped build and the
host build. The settings of the reconstruction tools stay in progcfg.py."""
import functools
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import corpusc  # noqa: E402

NAME = 'scodgen'
ORIG = 'lib/scodgen'
PROG = 'scodgen'
CANDIDATES = {'wega': 'src/common/cmd/cc/codgen/build/seg/scodgen', 'host': 'host/cc/codgen/scodgen'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
PREP_FILES = ['bin/scc', 'lib/cpp', 'lib/scparse', 'usr/include']
EXPECT = {'src/common/lib/libc/common/gen/abs.c': 'expect: exit 0\nexpect: output contains _abs\n'}


def generate(g):
    prep = functools.partial(corpusc.prepare_ids, cc='/bin/scc')
    for src in g.c_sources():
        yield g.case(src, prep, 'step: scodgen -E x\nstdin: x.I\n' + EXPECT.get(g.name(src), ''), prep_files=PREP_FILES)
    # the cases of compare/cparse/cases, plain and through gopt (-O3, -O5: its register records, codgen -R), and the options
    files = ['lib/cpp', 'lib/scparse', 'lib/gopt', 'usr/include']
    for src in corpusc.pass_cases():
        for level in corpusc.pass_levels(src):
            prep = functools.partial(corpusc.prepare_passes, seg='s', level=level)
            yield g.case(src, prep, 'step: scodgen %s-E x\nstdin: x.I\n' % ('-R ' if level in (3, 5) else ''), prep_files=files, name='%s.O%d' % (g.name(src), level))
    prep = functools.partial(corpusc.prepare_passes, seg='s')
    for k, opt in enumerate(('-l', '-p', '-R', '-M x', '-afor', '-q', '-e', '-O', '-l -p')):
        yield g.case(corpusc.pass_cases()[0], prep, 'step: scodgen %s -E x\nstdin: x.I\n' % opt, prep_files=files, name='option%d' % k)
    yield g.case(corpusc.pass_cases()[0], prep, 'step: scodgen -E x\nstdin: x.S\nstep: scodgen -E x\nstdin: x.D\n', prep_files=files, name='badfile')
