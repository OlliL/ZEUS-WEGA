"""Corpus of plz (host/recon/corpusrun.py): the original /usr/bin/plz against the build (src/common/cmd/plz/nplz.c written from
the binary, ccv0 without -O), on the cases of compare/plz/tests.txt (host/recon/casefile.py): the driver over the original
cpp, plzsys, plzcg, uimage, as and ld of the tree: compile, link, -v, -c, -z, -t, -L, -E, -P, -D, -I, -U, -l, -e, -o, .s, .z,
.t and capital suffixes, and its messages."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
sys.path.insert(0, os.path.join(HERE, '..', 'plzsys'))
import plzhost  # noqa: E402

NAME = 'plz'
ORIG = 'usr/bin/plz'
PROG = 'plz'
CANDIDATES = {'wega': 'src/common/cmd/plz/plz', 'host': 'host/plzdriver/plz'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 60


# the passes of the host driver (next to it, host/plzdriver) and their names on WEGA
HOSTPASSES = [('../cc/cpp/cpp', '/lib/cpp', 'cpp'), ('../PLZ/sys/plzsys', '/usr/bin/plzsys', 'plzsys'),
              ('../PLZ/z8000/plzasm/plzasmz8000', '/bin/as', 'as'), ('../PLZ/z8000/plzcg/plzcgz8000', '/usr/bin/plzcg', 'plzcg'),
              ('uimage', '/usr/bin/uimage', 'uimage'), ('../ld/ld', '/bin/ld', 'ld')]


def HOST_ENV(root):
    """the files of the tree (crt0, libp, libc: ld finds them) below WEGA_ROOT; the date of the listing of the host plzcg (UTC
    of SOURCE_DATE_EPOCH) as the original's of the case listing (machine: time 605545021; ctime of the original plzcg, V7, takes
    the zone of the kernel, MET, not TZ: compare/plzcg/corpus.py)"""
    return {'WEGA_ROOT': root, 'SOURCE_DATE_EPOCH': str(605545021 + 3600)}


def host_setup(progdir):
    """the driver finds its passes next to its executable (host/plzdriver): the candidate becomes a link to it"""
    p = os.path.join(progdir, PROG)
    os.remove(p)
    os.symlink(os.path.join(REPO, CANDIDATES['host']), p)


def normalize(what, data):
    """the passes of the host driver (-v, its messages) as on WEGA"""
    if isinstance(data, str):
        h = os.path.realpath(os.path.join(REPO, 'host', 'plzdriver'))
        for rel, name, short in HOSTPASSES:
            data = data.replace(h + '/' + rel, name)
            data = data.replace(' in ' + os.path.basename(rel) + '\n', ' in ' + short + '\n')
            data = data.replace("can't find " + os.path.basename(rel) + '\n', "can't find " + short + '\n')
    return data


DEPENDS = {'host': ['compare/plzsys/plzhost.py']}	# the rules belong to the key of the stored results
host_keep = plzhost.keep


def host_fixed(name, orig, host, kept, d):
    """the fixes of the host plzsys and plzcg (compare/plzsys/plzhost.py): the mode of the files they write, the column of ^
    in the errors of plzsys, the names sll and srl in the listing of plzcg"""
    def text(a, b):
        return 'column' if plzhost.column(a, b) else None

    def binary(n, a, b):
        if n.endswith('.l'):
            return 'shift' if plzhost.shifts(a, b) else 'column' if plzhost.column(a, b) else None
        return None
    return plzhost.reason(plzhost.compare(orig, host, kept, d, text, binary))


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'plz')
