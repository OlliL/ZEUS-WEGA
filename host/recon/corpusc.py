"""corpusc.py - runs a program of the root under the emulator for the generators of the test objects (compare/objects)."""
import os
import sys as _psys; _psys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../tools')); import paths
import shutil
import subprocess
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))     # the WEGA directory of the repository


def root():
    return paths.WEGA_ROOT


def emu():
    return os.environ.get('EMU', os.path.join(REPO, 'host', 'z8k-emu', 'z8k-emu'))


CLOCK = 600000000	# the time of what a preparation makes


def run(argv, work, timeout=120, base=None, stdin=None, machine=''):
    """a program of the original tree under the emulator. Archives get a fixed time, so that they are the same in every run: ar writes the
    times of the files into them, ranlib the clock (the machine of the run: time); the archive itself gets it too, ld compares it with the table.
    base: the emulator and its options (default emu(), root()); machine: the text of the file of the machine (other programs)"""
    base = base or [emu(), '-r', root()]
    if os.path.basename(argv[0]) not in ('ar', 'ranlib'):
        with tempfile.TemporaryDirectory(prefix='corpus_machine_') as md:
            env = dict(os.environ)
            if machine:
                with open(os.path.join(md, 'machine'), 'w') as f:
                    f.write(machine)
                env['Z8K_MACHINE'] = md
            return subprocess.run(base + argv, cwd=work, capture_output=True, timeout=timeout, input=stdin, env=env)
    def clock():
        for w in argv[1:]:
            p = os.path.join(work, w)
            if not w.startswith('/') and os.path.isfile(p):
                os.utime(p, (CLOCK, CLOCK))
    clock()
    with tempfile.TemporaryDirectory(prefix='corpus_machine_') as md:
        with open(os.path.join(md, 'machine'), 'w') as f:
            f.write('time %d\n' % CLOCK)
        r = subprocess.run(base + argv, cwd=work, capture_output=True, timeout=timeout, env=dict(os.environ, Z8K_MACHINE=md))
    clock()
    return r

