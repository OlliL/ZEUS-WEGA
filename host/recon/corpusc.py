"""corpusc.py - the inputs of the corpus tests of the compiler passes (the CORPUS_* functions of a progcfg.py).

The inputs are the C sources of src/common/cmd and src/common/lib (the files known to git; in a copy without git every .c outside the
build, old and tools directories). The input of a pass is made from a source by the original earlier passes:
  prepare_cpp(src, work)            the source and the headers of its directory; returns the source's name (cpp)
  prepare_i(src, work)              t.i, the original /lib/cpp on it (cparse, scparse); returns 't'
  prepare_ids(src, work, cc)        x.I, x.D, x.S, kept by the original `cc -S -:d` (codgen: /bin/cc, scodgen: /bin/scc)
  prepare_s(src, work, cc[, opts])  in.s, the original `cc -S` (without -O: the input of popt, spopt: /bin/scc; cas: -O)
  prepare_passes(src, work[, seg, level])  the same by cparse (seg 's': scparse) itself, with level 1 to 5 through gopt
Each returns None when the original cannot make the input; the case is skipped then.
"""
import glob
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


def tree_files(d):
    """the files of the tree below the directory d (absolute), relative to REPO: the list .files of a checkall snapshot, or
    what git knows (tracked and untracked, not ignored); None without either"""
    rel = os.path.relpath(d, REPO)
    if rel.startswith('..'):
        return None
    pre = '' if rel == '.' else rel + '/'
    lst = os.path.join(REPO, '.files')
    if os.path.exists(lst):
        return [f for f in open(lst).read().split('\n') if f and f.startswith(pre)]
    r = subprocess.run(['git', '-C', REPO, 'ls-files', '-co', '--exclude-standard', '--', rel], capture_output=True, text=True)
    if r.returncode == 0 and r.stdout:
        return [f for f in r.stdout.split('\n') if f]
    return None


# sources the compiler corpora leave out (owner 2026-11-18), with the reason
EXCLUDE = {
    'src/common/lib/libu8000/disasm.c': 'scc -O of the original does not end; the original spopt stops with "C2: can\'t find 2,_word" '
                                 '(the member is built without -O)',
    'src/wega/cmd/fse/fsetermcap.c': 'no compile unit: a fragment of a function body, included by fsemain.c (alone the original '
                                'cparse stops with errors; the rebuilt one differs in its error recovery: host segmentation '
                                'violation, wega an extra "illegal initialization")',
}


def c_sources():
    """the C sources of src/common/cmd and src/common/lib, sorted, without EXCLUDE"""
    fs = None
    if tree_files(os.path.join(REPO, 'src')) is not None:
        fs = [os.path.join(REPO, f) for t in ('src/common/cmd', 'src/common/lib') for f in tree_files(os.path.join(REPO, t)) or [] if f.endswith('.c')]
    if fs is None:
        fs = []
        for top in ('src/common/cmd', 'src/common/lib'):
            for d, dirs, names in os.walk(os.path.join(REPO, top)):
                dirs[:] = [x for x in dirs if x not in ('build', 'old')]
                fs += [os.path.join(d, f) for f in names if f.endswith('.c')]
    rel = lambda f: '/' + os.path.relpath(f, REPO)
    return sorted(f for f in fs if '/compare/' not in rel(f) and '/shipped/' not in rel(f) and rel(f)[1:] not in EXCLUDE)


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


_GITFILES = {}


def dir_names(d):
    """the names of the files of the tree directly in the directory d (tree_files), None when unknown"""
    d = os.path.abspath(d)
    if d not in _GITFILES:
        fs = tree_files(d)
        n = len(os.path.relpath(d, REPO)) + 1
        _GITFILES[d] = None if fs is None else set(f[n:] for f in fs if '/' not in f[n:])
    return _GITFILES[d]


def copy_dir(src, work):
    """the source and the other files of its directory (headers, included .c files): the files git knows there (tracked or
    not ignored, as the copy of checkall.sh), not what a build has left (objects, programs: they would make the inputs depend
    on the state of the tree when the tar was made)"""
    d = os.path.dirname(src)
    keep = dir_names(d)
    for f in os.listdir(d):
        p = os.path.join(d, f)
        if os.path.isfile(p) and (keep is None or f in keep):
            shutil.copy(p, work)


def prepare_cpp(src, work):
    copy_dir(src, work)
    return os.path.basename(src)


def prepare_i(src, work):
    copy_dir(src, work)
    r = run(['/lib/cpp', '-I.', os.path.basename(src), 't.i'], work)
    if r.returncode != 0 or not os.path.exists(os.path.join(work, 't.i')):
        return None
    return 't'


def prepare_ids(src, work, cc):
    copy_dir(src, work)
    try:
        r = run([cc, '-S', '-:d', '-I.', os.path.basename(src)], work, 60)
    except subprocess.TimeoutExpired:
        return None
    base = [f[:-2] for f in os.listdir(work) if f.startswith('cc.') and f.endswith('.I')]
    if r.returncode != 0 or len(base) != 1:
        return None
    for ext in ('I', 'D', 'S'):
        p = os.path.join(work, base[0] + '.' + ext)
        if not os.path.exists(p):
            return None
        os.rename(p, os.path.join(work, 'x.' + ext))
    # the other files the compiler left (cc.PID.p): named by the host pid, the same in every run under x
    for f in os.listdir(work):
        if f.startswith(base[0] + '.'):
            os.rename(os.path.join(work, f), os.path.join(work, 'x' + f[len(base[0]):]))
    return 'x'


def pass_cases():
    """the C sources compare/cparse/cases/*.c, written for what the sources of the tree do not use (increment 175)"""
    return sorted(glob.glob(os.path.join(REPO, 'compare', 'cparse', 'cases', '*.c')))


# the cases through gopt that codgen and scodgen leave undefined (KNOWLEDGE.md, quirks of /lib/codgen): a char in a register from r8 on (a
# name behind the table rlnames), and an expression that it goes round in until its stack is full
PASS_UNDEF = {'r_02': (3, 5), 'r_11': (3, 5), 'r_13': (1, 3), 'r_14': (3, 5), 'r_16': (3, 5), 'r_20': (3, 5), 'r_24': (3,), 'r_30': (3, 5),
              'r_34': (3,), 'r_38': (3,)}


# the highest level at which gopt ends with a case (all end in less than 2 s; these had no end after 15 s, tried ones after 7 minutes); r_21: -1 writes
# the address of a freed node
GOPT_ENDS = {'g_self': 0, 'r_00': 2, 'r_01': 2, 'r_05': 2, 'r_15': 2, 'r_21': 0, 'r_22': 2, 'r_31': 2, 'r_33': 0, 'r_37': 2, 'r_39': 2}


def gopt_levels(src):
    return range(1, GOPT_ENDS.get(os.path.basename(src)[:-2], 5) + 1)


def pass_levels(src):
    return [n for n in (0, 1, 3, 5) if n not in PASS_UNDEF.get(os.path.basename(src)[:-2], ()) and (n == 0 or n in gopt_levels(src))]


def prepare_passes(src, work, seg='', level=0):
    """x.I, x.D, x.S of one C source by the passes themselves (seg 's': the segmented ones); level 1 to 5: x.I through gopt"""
    if prepare_i(src, work) is None:
        return None
    with open(os.path.join(work, 't.i'), 'rb') as f:
        r = run(['/lib/%scparse' % seg, '-E', 'x'], work, stdin=f.read())
    if r.returncode != 0:
        return None
    if level:
        r = run(['/lib/gopt'] + (['-Z'] if seg else []) + ['-%d' % level, '-E', 'x'], work, machine='segment0\n')	# as compare/gopt
        if r.returncode != 0:
            return None
        with open(os.path.join(work, 'x.I'), 'wb') as f:
            f.write(r.stdout)
    return 'x'


def prepare_s(src, work, cc, opts=()):
    copy_dir(src, work)
    b = os.path.basename(src)[:-2]
    try:
        r = run([cc, '-S'] + list(opts) + ['-I.', b + '.c'], work, 60)
    except subprocess.TimeoutExpired:
        return None
    if r.returncode != 0 or not os.path.exists(os.path.join(work, b + '.s')):
        return None
    os.rename(os.path.join(work, b + '.s'), os.path.join(work, 'in.s'))
    return 'in'
