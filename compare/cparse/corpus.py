"""Corpus of cparse (host/recon/corpusrun.py): every C source of src/common/cmd and src/common/lib and the cases of cases/, made into t.i by
the original cpp, and the small sources of errors.txt, then `cparse -E t` < t.i (t.I, t.D, t.S are compared); the original against the shipped build and the host
build. scparse (compare/scparse/corpus.py) is the same with the segmented pass. The settings of the reconstruction tools stay
in progcfg.py."""
import functools
import glob
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import corpusc  # noqa: E402

NAME = 'cparse'
ORIG = 'lib/cparse'
PROG = 'cparse'
CANDIDATES = {'wega': 'src/common/cmd/cc/cparse/build/nonseg/cparse', 'host': 'host/cc/cparse/cparse'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
ROOT_FILES = ['usr/include']
PREP_FILES = ['lib/cpp', 'usr/include']
EXPECT = {'src/common/lib/libc/common/gen/abs.c': 'expect: exit 0\nexpect: file t.I contains abs\n'}

UNDEF_TAG = (10, 12, 15)	# STNAME, UNAME, ENAME (cc/mip/manifest)


def normalize(what, data):
    """the .S file without the register byte (+5) of the symbols that are no register variable and no field: cparse sets
    it only for these, else the byte is what the heap held before (issue #180); it differs in a
    build with another data layout; and without the tag number (+18) of a structure, union or enumeration that is never
    defined (size 0): the original leaves it undefined (issue #154)"""
    if isinstance(data, str) or not what.endswith('.S'):
        return data
    d = bytearray(data)
    pos = 4
    while pos + 14 <= len(d):
        ns, na = struct.unpack('>II', bytes(d[pos + 2:pos + 10]))
        nn, nm = struct.unpack('>HH', bytes(d[pos + 10:pos + 14]))
        for k in range(pos + 14, pos + 14 + ns, 22):
            if k + 5 < len(d) and d[k + 4] != 4 and d[k + 4] < 0x40:
                d[k + 5] = 0
            if k + 22 <= len(d) and d[k + 4] in UNDEF_TAG and not any(d[k + 12:k + 16]):
                d[k + 18:k + 20] = b'\0\0'
        pos += 14 + ns + na + nn + nm
    return bytes(d)


SHIPPED_FIXED = ('wega',)	# instk has the fix under -DSHIPPED too


def host_fixed(name, orig, host, kept, d):
    """the original dies (signal 11): instk takes dimtab[-1] for a member when a structure that is never defined is initialized (issue
    #154), the host program and the shipped build say so, behind the same messages; without -E it writes to a file it never opened, the host program stops"""
    o, h = orig['steps'][0], host['steps'][0]
    if len(orig['steps']) != 1 or 'exit=-11' not in o or 'exit=3' not in h:
        return None
    if name == 'option00' and "can't access intermediate file" in h:
        return 'no -E'
    om, hm = ([x for x in t.split('\n')[1:] if x and x != '-- stderr'] for t in (o, h))
    if len(hm) != len(om) + 1 or hm[:-1] != om:
        return None
    return 'undefined-struct' if hm[-1].endswith(('cannot recover from earlier errors', 'insane structure member list')) else None


def fixed_void(prog):
    """void f() { return 1; }: the message gets the offset of the name in place of the name; the segmented pass of ZEUS takes it
    for an address and dies, the files stay empty (issue #501). What the fixed pass writes; 14/13: the line of the return"""
    t_i = '{1\t00000\t0000\t0\t\n.0\t\n119\t0\t40\t\n2\t0\t1\t40\t\n[0\t%d\t23\t\nB11\t\n]\nL11\t\n}\n' % (14 if prog == 'cparse' else 13)
    t_s = bytes.fromhex('00000018000100000000000000000000000600000000000000000000001600000002000000000000'
                        '002005000001000000' '0a00000000001000' '00ffff6600')
    new = {'t.D': '0000000\t\n' * 3, 't.I': t_i, 't.S': normalize('t.S', t_s).decode('latin-1')}
    esc = {f: ''.join(c if ' ' < c < '\x7f' and c not in "\\'" else '\\x%02x' % ord(c) for c in v) for f, v in new.items()}
    return ("fixed: output '%s: exit=-11\\n-- stderr\\n:0: void function ' '%s: exit=1\\n-- stderr\\n:0: void function f cannot return value\\n"
            ":0: operands of RETURN have incompatible types \\n'\n" % (prog, prog)) + ''.join("fixed: file %s '' '%s'\n" % (f, v) for f, v in esc.items())


def sources(g):
    cases = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'cparse', 'cases')
    fixed = sorted(glob.glob(os.path.join(cases, '*.c'))) + [os.path.join(cases, 'yacc', 'cpy.c')]
    # owner 2026-11-19: src/common/cmd/cc/gopt/alias2.c is left out (the original cparse and our build differ on it, the .S file)
    # text/roffv7.d/t6.c: the cparse of the update never ends on it without -DSHIPPED (issue #761)
    srcs = [f for f in g.c_sources() if not f.replace(os.sep, '/').endswith(('src/common/cmd/cc/gopt/alias2.c', 'src/common/cmd/text/roffv7.d/t6.c'))]
    return srcs + [os.path.normpath(f) for f in fixed]


def prepare_error(src, work, text):
    with open(os.path.join(work, 't.i'), 'w', encoding='latin-1') as f:
        f.write(text + '\n')
    return 't'


def generate(g, prog=PROG):
    step = 'step: %s -E t\nstdin: t.i\n' % prog
    for src in sources(g):
        yield g.case(src, corpusc.prepare_i, step + EXPECT.get(g.name(src), ''), prep_files=PREP_FILES)
    # errors.txt: small sources with the messages of the pass, an empty line between them (increment 175)
    with open(os.path.join(HERE, 'errors.txt'), encoding='latin-1') as f:
        for k, t in enumerate(f.read().rstrip('\n').split('\n\n')):
            yield g.case(None, functools.partial(prepare_error, text=t), step + (fixed_void(prog) if t == 'void f() { return 1; }' else ''), name='e%03d' % k)
    # the options (cgram, code1.c: main, openfiles, fnfile) and files that cannot be made
    src = corpusc.pass_cases()[0]
    for k, opt in enumerate(('', '-l -E t', '-p -E t', '-L -E t', '-O -E t', '-F names -E t', '-x -E t', 'word -E t', '-E /nodir/t', '-F /nodir/t -E t', '-p -l -L -O -F names -E t')):
        yield g.case(src, corpusc.prepare_i, 'step: %s %s\nstdin: t.i\n' % (prog, opt), prep_files=PREP_FILES, name='option%02d' % k)
