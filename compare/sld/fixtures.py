"""Fixtures of the corpus of sld: the segmented test objects (test/*.c with the original scc, test/*.s with cas), the archive libs1.a\n(test/mklib.py), the kernel objects of the system, the fixed command lines SFIXED and rnd_seg(n, seed) (a fixed seed)."""
import os
import random
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDIR = os.path.join(HERE, '..', 'ld', 'test')
ROOT = None		# the file tree of the original system, EMU the emulator, W the work directory: set by progcfg.py before the use
EMU = None
W = None


def orig(args, cwd, tool='ld'):
    return subprocess.run([EMU, '-r', ROOT, '/bin/' + tool] + args, cwd=cwd, capture_output=True, timeout=120)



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
    # the kernel link of make.wega: the objects of the system, a ver.o of our own
    sysdir = os.path.join(ROOT, 'usr/sys')
    if os.path.isdir(sysdir):
        for n in ('wpar.o', 'event.o', 'mch.o', 'u.o', 'fpe.o', 'conf.o'):
            shutil.copy(os.path.join(sysdir, 'conf', n), os.path.join(base, 'k_' + n))
        shutil.copy(os.path.join(sysdir, 'sys/LIB1'), os.path.join(base, 'LIB1'))
        shutil.copy(os.path.join(sysdir, 'dev/LIB2'), os.path.join(base, 'LIB2'))
        open(os.path.join(base, 'ver.c'), 'w').write('char version[] = "WEGA test";\nchar copyrit[] = "c";\n'
                                                      'char utsrelease[] = "r";\nint cpu2_flags;\n')
        orig(['-c', 'ver.c'], base, 'scc')


SFIXED = [
    '-o t /lib/scrt0.o a.o b.o u.o -lc', '-X -e start -z -o t /lib/scrt0.o a.o b.o u.o -lc', '-i -o t /lib/scrt0.o a.o b.o u.o -lc',
    '-i -z -o t /lib/scrt0.o a.o b.o u.o -lc', '-Mt4 -o t /lib/scrt0.o a.o b.o u.o -lc', '-Md4 -o t /lib/scrt0.o a.o b.o u.o -lc',
    '-M5 -o t /lib/scrt0.o a.o b.o u.o -lc', '-i -M5 -Mt4 -o t /lib/scrt0.o a.o b.o u.o -lc', '-Ms62 -o t /lib/scrt0.o a.o b.o u.o -lc',
    '-R9 -z -o t /lib/scrt0.o a.o b.o u.o -lc', '-M7 -Md1 -o t /lib/scrt0.o a.o b.o u.o -lc', '-Md2 -Mb3 -o t /lib/scrt0.o a.o b.o u.o -lc',
    '-x -o t /lib/scrt0.o a.o b.o u.o -lc', '-X -S -Ns -o t /lib/scrt0.o a.o b.o u.o -lc', '-w -o t /lib/scrt0.o a.o libs1.a u.o -lc',
    '-r -o t a.o b.o', '-r -d -o t a.o b.o c.o', '-r -i -z -o t a.o big1.o', '-r -x -o t /lib/scrt0.o a.o',
    '-r -i -d -o t a.o b.o big2.o big5.o', '-o t /lib/scrt0.o a.o b.o -lc', '-Mt4 -o t a.o b.o', '-i -o t a.o b.o big5.o',
    '-i -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o big3.o big4.o -lc', '-Mt3 -Md9 -Mb11 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o big3.o big4.o -lc',
    '-o t /lib/scrt0.o a.o b.o u.o big5.o big6.o big7.o big8.o big1.o -lc', '-i -o t /lib/scrt0.o a.o b.o u.o big5.o big6.o big7.o big8.o big1.o -lc',
    '-M4 -o t /lib/scrt0.o a.o b.o u.o big5.o big6.o big7.o big8.o big1.o -lc',
    '-o t al1.o', '-i -o t al1.o', '-Md3 -o t al1.o', '-Mt3 -o t al1.o', '-i -o t al2.o', '-o t al2.o', '-i -Ms62 -o t al1.o', '-R5 -o t al1.o',
    '-o t abs1.o', '-e _f1 -o t abs1.o', '-Q', '-o t nofile.o',
    '-Ns -o wega -e start -X -i -Ms62 k_wpar.o k_event.o k_mch.o k_u.o ver.o k_fpe.o k_conf.o LIB1 LIB2',
]


def rnd_seg(n, seed):
    random.seed(seed)
    extra = ['c.o', 'e.o', 'big3.o', 'big4.o', 'big5.o', 'big7.o']
    for _ in range(n):
        objs = ['a.o', 'b.o', 'u.o'] + random.sample(extra, random.randint(0, 3))
        random.shuffle(objs)
        args = ['/lib/scrt0.o'] + objs + ['-lc']
        fl = []
        if random.random() < 0.5: fl.append('-i')
        if random.random() < 0.5: fl.append('-z')
        fl += random.sample(['-x', '-X', '-S', '-Ns', '-w'], random.randint(0, 2))
        if random.random() < 0.6: fl += ['-e', 'start']
        for _ in range(random.choice([0, 0, 1, 2])):     # -M options in front of the files
            fl.append(random.choice(['-M', '-Mt', '-Md', '-Mb']) + str(random.choice([0, 1, 2, 3, 4, 5, 7, 9, 11, 20, 62])))
        if random.random() < 0.15 and '-z' not in fl: fl.append('-Ms' + str(random.choice([40, 62, 100])))
        if random.random() < 0.1: fl.append('-R' + str(random.choice([30, 50])))
        yield fl + ['-o', 't'] + args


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


_T = ' -o t /lib/scrt0.o a.o b.o u.o -lc'
_B = ' -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc'
# the options one by one with their errors: addresses of sections (-t, -b), -M with an offset, with a list of files between +, -A, -R, -f, -N
SOPTS = (
    # -t, -b (reg_sect_addr, place_sec): all, a section, octal, decimal, hexadecimal, twice, bad ones, with -i
    ['%s %s%s' % (o, v, _T) for o in ('-t', '-b', '-tt', '-td', '-tb', '-bt', '-bd', '-bb') for v in ('0x1000', '4096', '010000', '65534', '0xfffe', '2')]
    + [l + _T for l in ('-tt 0x1000 -td 0x4000', '-tt 0x1000 -td 0x4000 -tb 0x6000', '-bt 0x8000 -bd 0x4000 -bb 0xff00', '-t 0x1000 -b 0x9000', '-tt 5 -bt 6',
       '-i -t 0x100', '-i -tt 0x100 -td 0x200', '-i -td 0x200 -tb 0x300', '-i -b 0x8000', '-i -bd 0x8000', '-i -tb 0x100 -bd 0x100', '-tx 5', '-t xyz', 
       '-t 1 -Mt4', '-Mt4 -t 1', '-td 0x100 -tt 0x200', '-td 0x200 -bb 0x200', '-z -td 0x200', '-r -t 0x100', '-r -tt 0x10', '-R0 -t 0x100')]
    + ['-o t a.o -t', '-td 0x100' + _B, '-td 0x8000' + _B, '-bd 0x1000' + _B, '-tb 0xf000' + _B, '-i -td 0x8000' + _B]
    # -M (scan_m_opt)
    + [l + _T for l in ('-M', '-Mt', '-Md', '-Mb', '-Ms', '-M5x', '-Mtx', '-M200', '-Mt128', '-M0', '-M127', '-z -M127', '-z -Mt127', '-z -Ms5', '-Mx5', '-Mx5:t 1',
       '-M5:t 0x1000', '-M5:b 0x8000', '-M5:t0x1000', '-Mt5:t 4096', '-Md6:t 010000', '-Mb7:t 0x100', '-Mt5:b 0xf000', '-Md6:b 0xf000', '-Mb7:b 0xf000',
       '-Mt5:t 0x100 -Md5:t 0x4000', '-Mt5:t 0x100 -Mt5:t 0x200', '-Mt5:x 1', '-Mt5:', '-Mt5:t zz', '-Ms5:t 1', '-Mt5:t 0', '-M5:t 0x1000 -i', '-Mt0012',
       '-Ms5 -R5', '-R5 -Ms5', '-Ms5 -Mt5', '-Mt5 -Ms5', '-Ms5 -Ms6', '-R5 -M5', '-R5 -R6 -Mt4', '-R', '-Rx', '-R200', '-R-1', '-i -M5', '-Mt5 -Md5 -Mb5')]
    # the list of files
    + [l + _B for l in ('-M5 + a.o b.o +', '-Mt5 + a.o + -Mt6 + b.o +', '-Md5 + big1.o big2.o +', '-Mb5 + a.o u.o big1.o +', '-M5 + a.o + -M6 + a.o +',
       '-Mt5 + b.o + -Md6 + b.o + -Mb7 + b.o +', '-M5 + z.o y.o c.o b.o a.o +', '-M5 + nofile.o +', '-M5 + printf.o exit.o +', '-Mt3 -M5 + a.o +', '-M5 + +',
       '-Ms5 + a.o +', '-M5 + dir/a.o /x/b.o +', '-i -M5 + a.o +', '-M5:t 0x100 + a.o b.o +', '-z -M5 + a.o +')]
    + ['-o t /lib/scrt0.o a.o -M5 + b.o', '-M5 + a.o', '-M1 + %s + -o t a.o' % ' '.join('f%d.o' % i for i in range(55)), '-M5 + big1.o + -o t sub/big1.o sub/b.o a.o',
       '-M2 + sub/b.o + -o t /lib/scrt0.o a.o sub/b.o u.o -lc']
    # -A, -N, -O, -w, -e, -u, -o, -s, unknown ones
    + [l + _T for l in ('-As 3000', '-As 100', '-As 5000', '-As x', '-Ap 3000', '-Ap 10', '-Ap 20000', '-Ap x', '-Ax 5', '-As 4', '-Ns', '-Nl', '-Nx', '-O', '-s', '-x', '-S', '-X',
       '-e nosuch', '-e _main', '-e _errno', '-u nosuch', '-u _printf', '-w -s -X', '-d', '-r -s', '-r -O', '-Oxs', '-xs', '-r -z', '-r -u nosuch')]
    + ['-o', '-e', '-u', '-A', '-As', '-f', '-o ro a.o', '-o sub a.o', '-o nodir/t a.o', '-lnosuch', '-o t a.o -lnosuch', '-o t /lib/scrt0.o a.o b.o u.o -l',
       'a.o b.o u.o', '-o t /lib/scrt0.o']
    # -f (read_words)
    + ['-f cf1', '-f cf1 -lc', '-f cf2 -o t', '-o t -f cf2', '-f cf4', '-f cf5', '-f cf6', '-f nofile', '-f cf1 -f cf2', '-o t /lib/scrt0.o -f cf7 u.o -lc']
    # objects
    + ['-o t /lib/scrt0.o ln1.o ln2.o a.o b.o u.o -lc', '-r -o t ln1.o ln2.o', '-r -d -o t ln1.o ln2.o', '-Ns -o t ln1.o ln2.o', '-Ns -r -o t ln1.o ln2.o ln3.o',
       '-o t ln1.o ln3.o', '-o t ln1.o ln2.o ln3.o', '-o t ln4.o', '-r -o t ln4.o', '-X -o t ln1.o ln2.o', '-x -o t ln1.o ln2.o', '-o t ns.o', '-r -o t ns.o', '-o t a.o ns.o',
       '-o t dup.o a.o b.o', '-o t dup.o dup.o', '-o t sh1.o', '-i -o t sh1.o', '-r -o t sh1.o', '-r -d -o t sh1.o', '-Mt4 -Md5 -Mb6 -o t sh1.o', '-td 0x1000 -o t sh1.o',
       '-o t sh2.o', '-o t sh1.o sh2.o', '-r -o t sh1.o sh2.o', '-o t big1.o big2.o sh1.o', '-e _g -o t sh1.o', '-e _d -o t sh1.o', '-o t psec1.o', '-r -o t psec1.o', '-i -o t psec1.o',
       '-o t /lib/scrt0.o a.o b.o u.o -lm -lc', '-o t /lib/scrt0.o a.o libs1.a libs1.a u.o -lc']
    + ['-o t ' + x for x in ('gx1.o', 'gx2.o', 'gx3.o', 'gx4.o', 'gx1.o gx2.o gx3.o gx4.o', 'bad0.o', 'bad1.o', 'bad2.o', 'bad3.o', 'bad4.o', 'badsym.o', 'badlib2.a', 'a.o badlib2.a')]
)
# what sld leaves undefined (not for the host program): no segment at all (128 KB of its stack behind the header; compared: the size and the
# header), a number with something behind it (sscanf stores the %c where no argument stands: in the text of the message)
SUNDEF = ['-l -o t', '-o t', '-r -o t', '-o t -f cf3', '-o t bad5.o', '-o t badlib1.a', '-o t libs1.a', '-o t a.c', '-t 5z -o t a.o', '-t 0x -o t a.o',
          # SIGSEGV: a section option without a number (scanf), -td and -bd with sections that overlap (load1 writes into the text)
          '-t xyz -o t /lib/scrt0.o a.o b.o u.o -lc', '-Mt5:t zz -o t /lib/scrt0.o a.o b.o u.o -lc',
          '-td 0x100 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc', '-td 0x8000 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc',
          '-bd 0x1000 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc']
SOPTS = [l for l in SOPTS if l not in SUNDEF]
