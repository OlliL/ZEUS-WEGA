"""ldtrees.py: what mktrees.py makes for the corpora of ld, sld and gld: the test objects ld/*.c, ld/*.s (built with cc, scc, cas), archives (ar, ranlib,
ld/mklib.py), damaged objects, command files. The command lines stand in fixtures.py of each corpus. ROOT, EMU, W: set by mktrees.py before the use."""
import os
import shutil
import subprocess
import sys

import corpusc

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDIR = os.path.join(HERE, 'ld')
ROOT = EMU = W = None


def orig(args, cwd, tool='ld'):
    return corpusc.run(['/bin/' + tool] + args, cwd, base=[EMU, '-r', ROOT])


def setup():
    base = os.path.join(W, 'base')
    os.makedirs(base)
    for f in os.listdir(os.path.join(TESTDIR)):
        if f.endswith('.c'):
            shutil.copy(os.path.join(TESTDIR, f), base)
    for f in sorted(os.listdir(base)):
        r = orig(['-c', '-O', f], base, 'cc')
        if r.returncode:
            sys.exit('cc %s failed: %s' % (f, r.stderr.decode()))
    mk = os.path.join(TESTDIR, 'mklib.py')
    sh = lambda *a: subprocess.run(list(a), cwd=base, check=True, capture_output=True)
    orig(['r', 'libx.a', 'b.o', 'c.o', 'd.o', 'u.o'], base, 'ar')
    orig(['r', 'liby.a', 'd.o', 'c.o', 'u.o', 'b.o'], base, 'ar')
    shutil.copy(os.path.join(base, 'libx.a'), os.path.join(base, 'librx.a'))
    orig(['librx.a'], base, '../usr/bin/ranlib')
    sh('python3', mk, 'libs1.a', 'b.o', 'c.o', 'd.o', 'u.o', 'e.o', 'f.o')
    sh('python3', mk, 'libs2.a', 'a.o', 'c.o', 'b.o')
    # the libc, with and without the table of contents (the original ranlib loses most long names)
    shutil.copy(ROOT + '/lib/libc.a', os.path.join(base, 'lc.a'))
    shutil.copy(ROOT + '/lib/libc.a', os.path.join(base, 'lcr.a'))
    orig(['lcr.a'], base, '../usr/bin/ranlib')
    # r*.o: relocatable outputs of the original ld, used as input
    for name, opts, objs in (('r1.o', [], ['a.o', 'b.o']), ('r2.o', ['-i'], ['b.o', 'c.o', 'd.o']),
                             ('r3.o', ['-d'], ['a.o', 'b.o', 'c.o', 'f.o']), ('r4.o', ['-x'], ['c.o', 'e.o'])):
        orig(['-r'] + opts + ['-o', name] + objs, base)


def setup_seg():
    base = os.path.join(W, 'sbase')
    os.makedirs(base)
    for f in os.listdir(os.path.join(TESTDIR)):
        if f.endswith('.c') or f.endswith('.s'):
            shutil.copy(os.path.join(TESTDIR, f), base)
    for f in sorted(os.listdir(base)):
        if f.endswith('.c'):
            r = orig(['-c', '-O', f], base, 'scc')
        else:
            r = orig(['-u', '-o', f[:-2] + '.o', f], base, 'cas')
        if r.returncode:
            sys.exit('%s failed: %s' % (f, r.stderr.decode()))
    mk = os.path.join(TESTDIR, 'mklib.py')
    subprocess.run(['python3', mk, 'libs1.a', 'b.o', 'c.o', 'd.o', 'u.o', 'e.o', 'f.o'], cwd=base, check=True, capture_output=True)
    more_seg(base)


LONG = 'averylongnameofasymbol'
LONGSRC = {
    # names longer than 8 characters up to 127, the same in the first 8 or 16, in text, data, bss and as references
    'ln1.s': '\t.seg\n\t.psec\n\t.code\n_%s1::\n\tcall _%s2\n\tld r1,_%s3\n\tld r1,_%s\n\tld r1,_common_of_two_files\n\tret\n\t.comm 20,'
             '_common_of_two_files\n' % (LONG, LONG, LONG, 'n' * 100),
    'ln2.s': '\t.seg\n\t.psec\n\t.code\n_%s2::\n\tret\n\t.data\n_%s3::\n\t.word 5\n_%s::\n\t.word 6\n\t.comm 40,_common_of_two_files\n'
             % (LONG, LONG, 'n' * 100),
    'ln3.s': '\t.seg\n\t.psec\n\t.code\n_%s2::\n\tret\n' % LONG,
    'ln4.s': '\t.seg\n\t.psec\n\t.code\n_main::\n\tcall _%s\n\tcall _main\n\tret\n' % ('u' * 120),
    'ns.s': '_main::\n\tcall _main\n\tret\n',
    'dup.s': '\t.seg\n\t.psec\n\t.code\n_main::\n\tret\n_main2::\n\tret\n',
    # short addresses, offsets, segment numbers as values
    'sh1.s': '\t.seg\n\t.psec\n\t.code\n_f::\n\tld r1,|_g|\n\tld r1,|_d|\n\tcalr _f\n\t.word ^S _d\n\t.word ^O _d\n\t.word ^S _f\n\tldl rr2,#_d\n'
             '\tlda rr2,_d(r1)\n\tldr r1,_f\n\tret\n_g::\n\tret\n\t.data\n_d::\n\t.long _f\n\t.long _d\n\t.addr _b\n\t.bss\n_b::\n\t.blkb 4\n',
    'sh2.s': '\t.seg\n\t.psec\n\t.code\n_h::\n\tld r1,|_far|\n\tret\n\t.data\n\t.blkb 600\n_far::\n\t.word 1\n',
    # short addresses of an external with an offset
    'ss1.s': '\t.seg\n\t.psec\n\t.code\n_f::\n\tld r1,|_tab|\n\tld r1,|_tab+4|\n\tld r1,_tab+4\n\tret\n',
    'ss2.s': '\t.seg\n\t.psec\n\t.data\n\t.blkb 130\n_tab::\n\t.word 1,2,3\n',
}


def more_seg(base):
    """the objects of SOPTS: long names, short addresses, damaged objects, command files"""
    for n, t in LONGSRC.items():
        open(os.path.join(base, n), 'w').write(t)
        r = orig(['-u', '-o', n[:-2] + '.o', n], base, 'cas')
        if r.returncode:
            sys.exit('%s failed: %s' % (n, r.stderr.decode()))
    good = open(os.path.join(base, 'a.o'), 'rb').read()
    for n, d in (('bad0.o', b''), ('bad1.o', b'x'), ('bad2.o', good[:20]), ('bad3.o', good[:100]), ('bad4.o', good[:-30]), ('bad5.o', b'text\n' * 30),
                 ('badsym.o', good[:-11] + b'\xff' * 11)):
        open(os.path.join(base, n), 'wb').write(d)
    lib = open(os.path.join(base, 'libs1.a'), 'rb').read()
    open(os.path.join(base, 'badlib1.a'), 'wb').write(lib[:40])
    open(os.path.join(base, 'badlib2.a'), 'wb').write(lib[:-200])
    for n, t in (('cf1', '-o t\n-X\t/lib/scrt0.o a.o b.o\nu.o\n'), ('cf2', '-Mt4 -Md5 /lib/scrt0.o a.o b.o u.o -lc\n'), ('cf3', ''), ('cf4', '-f cf1\n'),
                 ('cf5', 'x' * 9000 + '\n'), ('cf6', 'a ' * 2100), ('cf7', 'a.o b.o\n')):
        open(os.path.join(base, n), 'w').write(t)
    os.mkdir(os.path.join(base, 'sub'))
    for n in ('b.o', 'big1.o'):
        shutil.copy(os.path.join(base, n), os.path.join(base, 'sub'))
    open(os.path.join(base, 'ro'), 'w').write('read only\n')
    os.chmod(os.path.join(base, 'ro'), 0o444)


def setup_gld():
    base = os.path.join(W, 'sbase')
    sh = lambda *a: subprocess.run(list(a), cwd=base, check=True, capture_output=True)
    for n, src in (('gx1', 'gx1.o'), ('gx2', 'gx2.o')):
        pass
    orig(['r', 'libgp.a', 'gx2.o', 'gx3.o', 'gx4.o', 'b.o', 'c.o', 'd.o', 'u.o', 'e.o', 'f.o'], base, 'ar')
    shutil.copy(os.path.join(base, 'libgp.a'), os.path.join(base, 'libgq.a'))
    orig(['libgq.a'], base, '../usr/bin/ranlib')
    shutil.copy(os.path.join(base, 'libgq.a'), os.path.join(base, 'libgo.a'))
    t = os.stat(os.path.join(base, 'libgo.a')).st_mtime + 100000      # older than the archive: table out of date
    os.utime(os.path.join(base, 'libgo.a'), (t, t))
    open(os.path.join(base, 'bad1.o'), 'w').write('hello world\n')
    open(os.path.join(base, 'bad2.o'), 'w').close()
    d = bytearray(open(os.path.join(base, 'gx1.o'), 'rb').read())
    d[5] |= 1
    open(os.path.join(base, 'bad3.o'), 'wb').write(d)
    d = bytearray(open(os.path.join(base, 'gx1.o'), 'rb').read())
    d[12:14] = b'\0\0'
    open(os.path.join(base, 'bad4.o'), 'wb').write(d)


OWNSRC = {
    'h1.s': ' .seg\n .psec c1\n .code\n .extern _h2, _h3, _hd\n_h1:: calr _h2\n ldr r2,_h3\n ldar rr4,_h2\n ld r1,_h3\n ldl rr2,|_hd|\n ldb rl1,|_hd+1|\n ret\n',
    'h2.s': ' .seg\n .psec c1\n .code\n_h2:: .=.+100\n_h3:: ret\n .psec d1\n .data\n_hd:: .extern _h1\n .word 1\n .long _h1\n',
    'h3.s': ' .seg\n .psec c1\n .code\n .=.+5000\n ret\n',
    'h4.s': ' .seg\n .psec other\n .code\n_h2:: ret\n_h3:: ret\n_hd:: ret\n',
    'k1.s': ' .comm 10,_k1\n .comm 2,_k2\n .psec pp\n .data\n .word _k1\n .extern _etext, _edata, _end\n .long _etext\n .long _edata\n .long _end\n',
    'k2.s': ' .comm 100,_k1\n .comm 1,_k2\n .comm 60000,_k3\n',
    'k3.s': ' .psec pp\n .data\n_k1:: .word 5\n_end:: .word 6\n_etext:: .word 7\n',
    'k4.s': ' .comm 60000,_k4\n .comm 60000,_k5\n .comm 60000,_k6\n',
    'v1.s': '_v1 := 5\n .psec pp\n .code\n ld r1,#_v1\n_vabs:: ret\n .bss\n_vb:: .=.+300\n',
    'n1.s': '_n1:: ld r1,_n2\n .extern _n2\n ret\n',
    'w1.s': ' .psec w\n .code\n .=.+60000\n .psec w2\n .data\n .=.+50000\n .psec w3\n .bss\n .=.+50000\n',
    'w2.s': ' .psec w4\n .code\n .=.+40000\n .psec w5\n .data\n .=.+40000\n .psec w6\n .bss\n .=.+40000\n',
}


def setup_own():
    """the objects of OWN (cas), the library of them and damaged files, in sbase"""
    base = os.path.join(W, 'sbase')
    for n, t in OWNSRC.items():
        open(os.path.join(base, n), 'w').write(t if n == 'n1.s' or t.startswith(' .seg') else ' .seg\n' + t)
        r = orig(['-o', n[:-2] + '.o', n], base, 'cas')
        if not os.path.exists(os.path.join(base, n[:-2] + '.o')):
            sys.exit('%s failed: %s' % (n, r.stderr.decode()))
    orig(['r', 'libown.a', 'h2.o', 'h3.o', 'k2.o', 'k3.o', 'v1.o'], base, 'ar')
    good = open(os.path.join(base, 'h2.o'), 'rb').read()
    open(os.path.join(base, 'cut.o'), 'wb').write(good[:-25])
    open(os.path.join(base, 'cutlib.a'), 'wb').write(open(os.path.join(base, 'libown.a'), 'rb').read()[:200])
    os.makedirs(os.path.join(base, 'sub'), exist_ok=True)


# relative and short references to other modules and sections, that cas itself refuses: every "W OPCODE WORD KIND NAME" is assembled as .word NAME, then the words and
# the kind of its relocation (2: short address, 3: 12 bits, CALR, 4: 16 bits, LDR; I: 12 bits to a section of the module) are put into the object;
# names of more than 8 characters in a library with a table of contents; a section of 50000 bytes
RELSRC = {
    'r1.o': ('_r1::', 'W 8d07 d000 3 _r2', 'W 3102 0000 4 _r3', 'W 6102 0000 2 _r3', ' ret'),
    'r2.o': (' .blkb 20', '_r2::', ' ret', '_r3::', 'W 8d07 d000 3 _r1', ' ret'),
    'far.o': ('_far::', ' .blkb 5000'),
    'rd.o': (' ret', ' .data', '_r2::', '_r3::', ' .word 1'),
    'si.o': ('_si::', ' ld r1,|_s2|', ' ld r1,|_sd|', ' ret', '_s2::', ' ret', ' .data', ' .word 1', '_sd::', ' .word 2'),
    'ri.o': ('_ri::', 'W 8d07 d000 I _rd', ' ret', ' .data', '_rd::', ' .word 1'),
    'm.o': ('_main::', ' call _a_function_with_a_long_name', ' call _name_of_21_character', ' call _after', ' ret'),
    'l1.o': ('_a_function_with_a_long_name::', ' ret'),
    'l2.o': ('_name_of_21_character::', ' ret', '_after::', ' ret'),
    'big.o': ('_big::', ' .blkb 50000', ' call _big', ' ret'),
}


def setup_rel():
    base = os.path.join(W, 'sbase')
    os.makedirs(base)
    for n, lines in RELSRC.items():
        text, patch, mark = [' .seg', ' .psec', ' .code'], [], 0x7a00
        for l in lines:
            if l[0] == 'W':
                _, before, word, kind, name = l.split()
                mark += 1
                patch.append((mark, int(before, 16), int(word, 16), kind))
                text += [' .word %d' % mark, ' .word ^O ' + name if kind == 'I' else ' .word ' + name]
            else:
                text.append(l)
        open(os.path.join(base, n[:-1] + 's'), 'w').write('\n'.join(text).replace(' ', '\t', 1) + '\n')
        r = orig(['-u', '-o', n, n[:-1] + 's'], base, 'cas')
        if not os.path.exists(os.path.join(base, n)):
            sys.exit('%s failed: %s' % (n, r.stderr.decode() + r.stdout.decode()))
        if patch:
            relpatch(os.path.join(base, n), patch)
        os.remove(os.path.join(base, n[:-1] + 's'))
    orig(['r', 'liblong.a', 'l1.o', 'l2.o'], base, 'ar')
    orig(['liblong.a'], base, '../usr/bin/ranlib')


def relpatch(path, patch):
    """the word before the reference is a mark: it becomes the opcode"""
    d = bytearray(open(path, 'rb').read())
    size = int.from_bytes(d[2:6], 'big')
    at = 24 + int.from_bytes(d[10:12], 'big')
    for mark, before, word, kind in patch:
        i = d.index(mark.to_bytes(2, 'big'), at, at + size)
        d[i:i + 2] = before.to_bytes(2, 'big')
        d[i + 2:i + 4] = word.to_bytes(2, 'big')
        r = int.from_bytes(d[i + 2 + size:i + 4 + size], 'big')
        r = r & ~0x70 | 0x30 if kind == 'I' else r & ~7 | int(kind)
        d[i + 2 + size:i + 4 + size] = r.to_bytes(2, 'big')
    open(path, 'wb').write(d)
