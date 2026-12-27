"""Corpus of the C compiler chain (host/recon/corpusrun.py): the driver cc compiles every C source of src/common/cmd and src/common/lib
(-c, without and with -O) and links the small programs of link/ (three steps: -c, the link, -s from the source); the original
/bin/cc with the original passes under the emulator against the host driver with the host passes (found next to the driver,
the files of the tree below WEGA_ROOT). scchain (compare/scchain/corpus.py) is the same with scc and the segmented passes."""
import os
import re
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'host', 'recon'))
sys.path.insert(0, os.path.join(REPO, 'host', 'tools'))
import corpusc  # noqa: E402
import paths  # noqa: E402

NAME = 'cchain'
ORIG = 'bin/cc'
PROG = 'cc'
# the passes of the chain: the host binary (relative to the WEGA directory) and the original in the tree
PASSES = {'cpp': ('host/cc/cpp/cpp', 'lib/cpp'), 'cparse': ('host/cc/cparse/cparse', 'lib/cparse'), 'codgen': ('host/cc/codgen/codgen', 'lib/codgen'),
          'popt': ('host/cc/popt/popt', 'lib/popt'), 'cas': ('host/cas/cas', 'bin/cas'), 'ld': ('host/ld/ld', 'bin/ld')}
CRT0, LIBC = 'lib/crt0.o', 'lib/libc.a'
CANDIDATES = {'host': 'host/cc/cc'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'


# the passes that are ZEUS 3.21's (increment 210), all of them with cas and ld: the original driver (ZEUS's too) runs them from ZEUS_ROOT, laid
# over the tree of WEGA; the start-up file and the library are WEGA's
ZEUS = tuple(PASSES)


def derived(passes, crt0, libc, zeus, driver):
    """DEPENDS, ROOT_FILES, COMPANIONS that follow from the passes, those of ZEUS and the start-up file and library (also for
    scchain); the driver is ZEUS's too; ZEUS's passes stand in ROOT_FILES with their whole path: they are part of the key of the original's results"""
    z = {passes[p][1]: os.path.join(paths.ZEUS_ROOT, passes[p][1]) for p in zeus}
    z[driver] = os.path.join(paths.ZEUS_ROOT, driver)
    return ({'host': [v[0] for v in passes.values()]},
            ['usr/include', 'bin/mv', crt0, libc, z[driver]] + [z.get(v[1], v[1]) for v in passes.values()], {'orig': z})


DEPENDS, ROOT_FILES, COMPANIONS = derived(PASSES, CRT0, LIBC, ZEUS, ORIG)


def HOST_ENV(root):
    """the files of the tree (crt0, libc) and its headers (the host cpp) below WEGA_ROOT"""
    return {'WEGA_ROOT': root}


def make_host_setup(prog, candidate):
    def host_setup(progdir):
        """the driver finds its passes next to its executable (host/cc): the candidate becomes a link to it"""
        p = os.path.join(progdir, prog)
        os.remove(p)
        os.symlink(os.path.join(REPO, candidate), p)
    return host_setup


host_setup = make_host_setup(PROG, CANDIDATES['host'])


def normalize(what, data):
    """the process id in the names of the temporary files (cc.<pid>.<x>); the include directory of the host cpp"""
    if not isinstance(data, str):
        return data
    for root in (corpusc.root(), paths.ZEUS_ROOT):
        data = data.replace(os.path.join(root, 'usr', 'include'), '/usr/include')
    return re.sub(r'cc\.-?[0-9]+', 'cc.PID', data)


def host_fixed(name, orig, host, kept, d):
    """the original cparse (scparse) dies when a structure that is never defined is initialized, the host program stops with a message
    (issue #154; the same in compare/cparse/corpus.py)"""
    o, h = ''.join(orig['steps']), ''.join(host['steps'])
    if 'Termination code : 13 in /lib/' in o and 'parse' in o and ('cannot recover from earlier errors' in h or 'insane structure member list' in h):
        return 'undefined-struct'
    return None


def prepare_link(src, work):
    shutil.copy(src, os.path.join(work, 'lk_' + os.path.basename(src)))
    return 'lk'


def generate_for(g, prog):
    for src in g.c_sources():
        if src.replace(os.sep, '/').endswith('src/common/cmd/text/roffv7.d/t6.c'):	# the cparse of the update never ends on it without -DSHIPPED (issue #761)
            continue
        b = os.path.basename(src)
        yield g.case(src, corpusc.prepare_cpp, 'step: %s -c $V -I. %s\nvariant:\nvariant: -O\n' % (prog, b))
    for f in sorted(os.listdir(os.path.join(HERE, 'link'))):
        if f.endswith('.c'):
            n = 'lk_' + f[:-2]
            text = ('step: {p} -c $V {n}.c\nstep: {p} $V -o {n}.out {n}.o\nstep: {p} -s $V -o {n}.s.out {n}.c\n'
                    'variant:\nvariant: -O\n').format(p=prog, n=n)
            if f == 'hello.c':
                text += 'expect: file lk_hello.out contains hello\n'
            yield g.case(os.path.join(HERE, 'link', f), prepare_link, text, name='link/' + f)


def generate(g):
    return generate_for(g, PROG)
