"""The cases of ranlib, strip, size and nm (compare/{ranlib,strip,size,nm}/corpus.py): objects, executables and libraries, copies with swapped bytes, damaged
files, archives that are swapped, stripped, mixed or with too many symbols: the checked in directory objects/trees/binutils (how it was made: mktrees.py). A case
is one command line (the program and its arguments, relative to a copy of the directory)."""
import glob
import os

import casefile


def cases(prog, tree):
    """the command lines (arguments, as one string) of a program; globs are expanded by the shell in the tree"""
    def g(pat):
        return sorted(os.path.relpath(p, tree) for p in glob.glob(os.path.join(tree, pat)))
    c = []
    if prog == 'size':
        c = ['b/calcs', 'b/calcs b/tiny b/calc', 'b/*', 'o/*.o', 's/*.o', 'w/*', 'j/*', 'nonexistent',
             'b/calcs nonexistent j/text', 'a/libc.a', '', 'x/swapped.a']
    elif prog == 'strip':
        # the original leaves the file it writes open and has 20 FILEs: from the 17th file of one call on it fails (host: no limit,
        # quirks table of KNOWLEDGE.md); a call has at most 16 files
        def chunks(opt, pat):
            files = g(pat)
            return [(opt + ' ' + ' '.join(files[i:i + 16])).strip() for i in range(0, len(files), 16)]
        c = ['', '-h', '-x o/read.o', 'nonexistent', 'j/text', 'j/empty j/one j/short.o j/hdronly.o j/zeros', 'b/calcs'] \
            + chunks('', 'o/*.o') + chunks('-h', 'o/*.o') + chunks('', 's/*.o') + chunks('-h', 's/*.o') \
            + ['w/*', '-h w/*', 'b/calc b/crt0.o b/scrt0.o', '-h b/calc b/scrt0.o', 'o/read.o nonexistent o/write.o',
               'o/read.o j/short.o o/write.o', 'o/read.o o/read.o']
    elif prog == 'ranlib':
        c = ['', 'nonexistent', 'j/text', 'j/empty', 'j/one'] + g('a/*.a') + ['a/libc.a a/slibc.a', 'a/libm.a nonexistent a/liby.a'] \
            + g('x/*.a') + ['x/swapped.a x/mixed.a x/stripped.a x/swapped.a']
    elif prog == 'nm':
        # every option alone and some together, on an object, a segmented object, an archive; the stripped binaries (no name
        # list), the byte swapped and damaged files, -s on segmented files (refused) and on separate I&D, the default a.out
        c = ['', 'o/read.o', 's/read.o', 'b/crt0.o', 'b/scrt0.o', 'b/calcs', 'b/*', 'o/*.o', 's/*.o', 'w/*', 'j/*',
             'nonexistent', 'o/read.o nonexistent j/text o/write.o', 'a/libc.a', 'a/slibc.a', 'a/libm.a o/read.o'] \
            + ['%s %s' % (o, f) for o in ('-n', '-g', '-u', '-r', '-p', '-o', '-s', '-v', '-l', '-rn', '-gu', '-on', '-sv', '-vl')
               for f in ('o/printf.o', 's/printf.o', 'a/libm.a')] \
            + ['-s b/*', '-s o/*.o', '-v s/*.o', '-l o/*.o', '-x o/read.o', '-n x/swapped.a', 'x/mixed.a', 'x/stripped.a',
               'x/textonly.a', 'x/onlyone.a', '-o x/big.a', '-g x/big.a', '-n a/libc.a a/libm.a'] \
            + ['%s l/long.o' % o for o in ('', '-n', '-r', '-p', '-g', '-u', '-o', '-s', '-v')] + ['l/many.o', 'l/long.a', '-r l/long.a']
    return ['%s %s' % (prog, a) for a in c]


def generate(g, prog, expect=None):
    """the cases of prog for corpusrun.py: one step each; expect: {number of a case: its expectations}"""
    prep = casefile.Tree('trees/binutils')
    for i, line in enumerate(cases(prog, prep.dir)):
        yield g.case(None, prep, 'step: %s\n' % line + (expect or {}).get(i, ''), name='%03d' % i, sources=[])
