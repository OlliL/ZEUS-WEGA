"""The command lines of the corpus of sld; the files they work on: objects/trees/sld (mktrees.py)"""
import random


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
# no object at all, bad files, bad numbers, sections that overlap (undefined in 3.21)
SUNDEF = ['-l -o t', '-o t', '-r -o t', '-o t -f cf3', '-o t bad5.o', '-o t badlib1.a', '-o t libs1.a', '-o t a.c', '-t 5z -o t a.o', '-t 0x -o t a.o',
          # SIGSEGV: a section option without a number (scanf), -td and -bd with sections that overlap (load1 writes into the text)
          '-t xyz -o t /lib/scrt0.o a.o b.o u.o -lc', '-Mt5:t zz -o t /lib/scrt0.o a.o b.o u.o -lc',
          '-td 0x100 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc', '-td 0x8000 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc',
          '-bd 0x1000 -o t /lib/scrt0.o a.o b.o u.o big1.o big2.o -lc']
SOPTS = [l for l in SOPTS if l not in SUNDEF]
# the layout: -i with text and bss for one segment, overflow behind segments of -M, the numbers and addresses of -M, a stack behind an overflow, -R, names of
# more than 8 characters with -u and -e, -As behind -u, short segmented addresses of externals and absolute ones (ss1.s, ss2.s)
_X = ' /lib/scrt0.o a.o b.o u.o'
_N = '_averylongnameofasymbol1'
SMORE = [
    '-i -Mt0 -Md2 -o t a.o -Mt1 b.o u.o', '-i -Mt1 -o t' + _X + ' -lc', '-i -Mt4 -o t' + _X + ' big1.o big2.o big3.o big4.o -Mt5 -lc',
    '-Mt4 -Md4 -Mb4 -o t /lib/scrt0.o big1.o big2.o big3.o -Mt5 a.o -Mt6:b 0x1000 b.o u.o -lc', '-i -Mt3:b 0x400 -Md4:b 0x300 -Mb5:t 0x8000 -o t' + _X + ' -lc',
    '-Mt3:b 0x100 -o t /lib/scrt0.o big1.o big2.o big3.o a.o b.o u.o -lc', '-i -Ms9 -Mt8 -o t' + _X + ' big1.o big2.o big3.o -lc', '-i -R2 -R3 -o t' + _X + ' big1.o big2.o big3.o -lc',
    '-R0 -o t' + _X + ' -lc', '-i -Mt127 -o t' + _X + ' -lc', '-i -M127 -o t a.o', '-u %s -o t ln1.o ln2.o' % _N, '-e %s -o t ln1.o ln2.o' % _N,
    '-u _' + 'n' * 130 + ' -o t a.o', '-u _printf -As 3000 -e start -o t' + _X + ' -lc', '-u _printf -As 1 -o t a.o', '-o l.out' + _X + ' -lc', '-o t a.o -l' + 'x' * 70,
    '-M5 + a.o + -Mt6 + a.o + -o t' + _X + ' -lc', '-M5:t', '-M5 +', '-Mt3 -o t ss1.o ss2.o', '-r -o t ss1.o ss2.o', '-b 0xff80 -o t a.o b.o u.o',
]
