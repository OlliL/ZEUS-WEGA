"""Corpus of the driver cc (host/recon/corpusrun.py): the command lines of cmdlines.txt, run with -:n -:z (nothing is
executed: compared are the command lines the driver builds, its messages, its exit status and the files afterwards); the
original against the shipped build and the host build. scc (compare/scc/corpus.py) uses the same lines."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'host', 'tools'))
import paths  # noqa: E402

NAME = 'cc'
ORIG = 'bin/cc'
PROG = 'cc'
CANDIDATES = {'wega': 'src/common/cmd/cc/build/nonseg/cc', 'host': 'host/cc/cc'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
# pass paths that exist in both worlds, so that the access() tests agree
PASSES = '-TO/bin/sh'    # /bin/ld does not exist on macOS
FPASSES = PASSES + ' -TP/bin/sh'    # with -F


# the passes of the host driver (next to it, host/cc) and their names on WEGA
HOSTPASSES = [('cpp/cpp', '/lib/cpp'), ('cparse/cparse', '/lib/cparse'), ('cparse/scparse', '/lib/scparse'), ('gopt/gopt', '/lib/gopt'),
              ('codgen/codgen', '/lib/codgen'), ('codgen/scodgen', '/lib/scodgen'), ('popt/popt', '/lib/popt'),
              ('popt/spopt', '/lib/spopt'), ('../cas/cas', '/bin/cas'), ('../ld/ld', '/bin/ld'), ('../ld/sld', '/bin/sld')]


def normalize(what, data):
    """the process id in the names of the temporary files (cc.<pid>.<x>); the passes and the files of the host driver as on WEGA"""
    if isinstance(data, str):
        h = os.path.realpath(os.path.join(REPO, 'host', 'cc'))
        for rel, name in HOSTPASSES:
            data = data.replace(h + '/' + rel, name)
        for root in (paths.ZEUS_ROOT, os.environ.get('WEGA_ROOT')):     # crt0 and libc of the host driver below the tree it runs on (SYSTEM)
            if root:
                data = data.replace(root.rstrip('/') + '/lib/', '/lib/').replace(root.rstrip('/') + '/z/', '/z/')
        data = re.sub(r'(Termination code : )20?(?=\d+ )', r'\1', data)	# the host writes a core, the emulator does not
        data = re.sub(r'(?m)^(/bin/)?mv: .*/tmp/cc\.-?[0-9]+\.o.*$', 'mv: no /tmp/cc.PID.o', data)	# the words of the host's mv
        return re.sub(r'cc\.-?[0-9]+', 'cc.PID', data)
    return data


def make_host_setup(prog, candidate):
    def host_setup(progdir):
        """the driver finds its passes next to its executable (host/cc): the candidate becomes a link to it"""
        p = os.path.join(progdir, prog)
        os.remove(p)
        os.symlink(os.path.join(REPO, candidate), p)
    return host_setup


host_setup = make_host_setup(PROG, CANDIDATES['host'])


def lines_case(prog, file='cmdlines.txt', passes=PASSES, system=None):
    """one case: the starting files, then for every line of FILE the driver, then the files"""
    t = ['system: ' + system] if system else []
    t += ["host: echo 'main(){}' > a.c; echo 'f(){}' > b.c; : > x.s; : > y.o; : > z.f"]
    for args in open(os.path.join(HERE, file)).read().split('\n'):
        if args.strip():
            t += ['host: rm -f *.o', 'step: %s -:n -:z %s %s' % (prog, passes, args), 'host: ls']
    t += ['expect: output contains /lib/cpp']
    return '\n'.join(t) + '\n'


def fpp_case(prog):
    """-F, -TP (floating point processor): ZEUS only, WEGA is built without them (#ifndef WEGA in cc.c)"""
    return lines_case(prog, 'cmdlines-fpp.txt', FPASSES, 'zeus')


def generate(g):
    yield g.case(None, None, lines_case(PROG), name='cmdlines')
    yield g.case(None, None, fpp_case(PROG), name='cmdlines-fpp')
