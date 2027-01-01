"""the directory of the corpora of size, nm, strip and ranlib: objects, programs and libraries, copies with swapped bytes, damaged files, archives that are
swapped, stripped, mixed or with too many symbols (mktrees.py; from compare/binutils/tree.py)"""
import glob
import os
import shutil


def swab(b):
    b = bytearray(b)
    for i in range(0, len(b) - 1, 2):
        b[i], b[i + 1] = b[i + 1], b[i]
    return bytes(b)


def many(src, dst, n=90, width=95, pre='_f', typ=0x20):
    """dst: the header and the code of the object src with a symbol table of n names (undefined: typ 0x20) of width + 5 characters
    (the long names of s.out.h: the first byte 0x80 | the length + 1, the characters run on into the following entries);
    the original cc takes too long on so many long names"""
    d = open(src, 'rb').read()
    segt = int.from_bytes(d[10:12], 'big')
    im = int.from_bytes(d[2:6], 'big')
    flag = int.from_bytes(d[18:20], 'big')
    so = 24 + segt + im * (1 if flag & 1 else 2)
    syms = b''
    for i in range(n):
        name = ('%s%03d_' % (pre, i) + 'x' * width)[:width + 5].encode()
        e = bytes(4) + bytes([typ, 0]) + bytes([0x80 | (len(name) + 1)]) + name
        syms += e + bytes(-len(e) % 14)
    h = bytearray(d[:24])
    h[12:14] = len(syms).to_bytes(2, 'big')
    h[22:24] = bytes(2)
    open(dst, 'wb').write(bytes(h) + d[24:so] + syms)


def build(dest, NS, SEG, orig):
    """the tree in dest, of the libraries and programs of NS and SEG (make.sh); orig(argv, cwd) runs a native tool"""
    shutil.rmtree(dest, ignore_errors=True)
    for d in 'osbwajx':
        os.makedirs(os.path.join(dest, d))

    # objects: the members of libc.a and slibc.a, binaries, libraries
    orig(['/bin/ar', 'x', '/lib/libc.a'], os.path.join(dest, 'o'))
    orig(['/bin/ar', 'x', '/lib/slibc.a'], os.path.join(dest, 's'))
    for d in 'os':
        try:
            os.remove(os.path.join(dest, d, '__.SYMDEF'))
        except OSError:
            pass
    for s, l in ((NS, 'tiny eco calc calcs words'), (SEG, 'calc calcs calcm')):
        for f in l.split():
            shutil.copy(os.path.join(s, f), os.path.join(dest, 'b', ('' if s == NS else 's') + f))
    shutil.copy(NS + '/crt0.o', dest + '/b/crt0.o')
    shutil.copy(SEG + '/crt0.o', dest + '/b/scrt0.o')
    shutil.copy(NS + '/libc.a', dest + '/a')
    shutil.copy(SEG + '/slibc.a', dest + '/a')
    orig(['/bin/ar', 'r', '../a/libm.a', 'qsort.o', 'atoi.o', 'index.o', 'toupper.o'], os.path.join(dest, 'o'))
    orig(['/bin/ar', 'r', '../a/slibm.a', 'qsort.o', 'atoi.o', 'index.o', 'toupper.o'], os.path.join(dest, 's'))
    orig(['/bin/ar', 'r', '../a/liby.a', 'getenv.o'], os.path.join(dest, 'o'))
    # byte swapped copies: swab of the header and the segment table (what swab does in the tools)
    srcs = (sorted(glob.glob(dest + '/o/*.o'))[:6] + sorted(glob.glob(dest + '/s/*.o'))[:6] + sorted(glob.glob(dest + '/b/*'))[:3])
    for p in srcs:
        d = open(p, 'rb').read()
        n = 24 + int.from_bytes(d[10:12], 'big')
        open(os.path.join(dest, 'w', os.path.basename(p)), 'wb').write(swab(d[:n]) + d[n:])
    d = open(srcs[0], 'rb').read()
    j = os.path.join(dest, 'j')
    open(j + '/text', 'wb').write(b'just some text\n')
    open(j + '/empty', 'wb').write(b'')
    open(j + '/one', 'wb').write(b'x')
    open(j + '/short.o', 'wb').write(d[:30])
    open(j + '/hdronly.o', 'wb').write(d[:24])
    open(j + '/zeros', 'wb').write(bytes(100))
    # more archives for ranlib: swapped, stripped and damaged members, text members, too many symbols
    x = os.path.join(dest, 'x')
    w = sorted(os.listdir(os.path.join(dest, 'w')))[:8]
    orig(['/bin/ar', 'r', '../x/swapped.a'] + w, os.path.join(dest, 'w'))
    st = os.path.join(dest, 'st')
    os.makedirs(st)
    for f in ('read.o', 'write.o', 'open.o', 'close.o'):
        shutil.copy(os.path.join(dest, 'o', f), st)
    orig(['/usr/bin/strip', 'read.o', 'write.o'], st)
    shutil.copy(j + '/text', st)
    shutil.copy(j + '/short.o', st)
    shutil.copy(j + '/zeros', st)
    orig(['/bin/ar', 'r', '../x/stripped.a', 'read.o', 'write.o', 'open.o'], st)
    orig(['/bin/ar', 'r', '../x/mixed.a', 'text', 'read.o', 'open.o', 'short.o', 'zeros', 'close.o'], st)
    shutil.rmtree(st)
    orig(['/bin/ar', 'r', '../x/textonly.a', 'text', 'empty', 'one'], j)
    orig(['/bin/ar', 'r', 'onlyone.a', '../o/read.o'], x)
    # long names (nm): an object by the original cc with names longer than 8 characters (one longer than 44), and one whose
    # long names fill more than the 8000 bytes of the name table of nm
    l = os.path.join(dest, 'l')
    os.makedirs(l)
    open(l + '/long.c', 'w').write('int verylongname_number_one;\nstatic int verylongname_number_two;\nint shrt;\n'
                                   'another_extremely_long_name_that_goes_on_and_on_and_on_beyond_forty_four()\n'
                                   '{ verylongname_number_two++; undefined_long_function_name(); verylongname_number_one = 1; }\n'
                                   'verylongname_number_zzz() { aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa(); }\n')
    orig(['/bin/cc', '-c', 'long.c'], l)
    many(l + '/long.o', l + '/many.o')
    orig(['/bin/ar', 'r', 'long.a', 'long.o', 'many.o', 'long.o'], l)
    # more defined symbols than the table of ranlib takes: members of 90 names each
    big = os.path.join(dest, 'big')
    os.makedirs(big)
    for i in range(30):
        many(l + '/long.o', '%s/m%02d.o' % (big, i), 90, 6, 'm%02d' % i, 0x22)
    orig(['/bin/ar', 'r', '../x/big.a'] + sorted(os.listdir(big)), big)
    shutil.rmtree(big)
