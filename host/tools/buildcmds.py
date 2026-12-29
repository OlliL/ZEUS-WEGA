#!/usr/bin/env python3
"""buildcmds.py VARIANT TREE [PATH ...] - which compilers and libraries made an installed file, from the commands of make itself.

TREE is the built tree of `checkall.sh -b` (CHECK_TMP/tree/WEGA). Its src/ and old/ are copied to a scratch directory, there `make -nB all`
and `make -n install PREFIX=/INST` print every command of the build of VARIANT (wega, zeus; a few seconds, nothing is compiled); the commands are followed file by
file: compile, assemble, link, ar, mv, cp, ln, > FILE. Nothing is guessed from the text of a Makefile (coverage.py did until 2026-12-25 and
named a wrong compiler for some). A copy, as make runs the lines with $(MAKE) also with -n.

read(variant, tree) -> {path below the root: Made}. The start-up files (crt0*, scrt0*) do not count; the assembler counts for a
source that no compiler wrote.
"""
import glob
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import paths  # noqa: E402

COMPILER = re.compile(r'^s?cc(v\w+)?$')
ASM = re.compile(r'^(as|cas)(v\w+)?$')
LINKER = re.compile(r'^(ld|sld|sldo|gld)(v\w+)?$')
START = re.compile(r'^s?m?crt0')
ROOT = '/INST'
WITHARG = ('-o', '-e', '-bb')


class Made:
    """tools and libs of a file, in the order of its objects"""
    def __init__(self, tools=(), libs=(), kind='', lost=()):
        self.tools, self.libs, self.kind = list(dict.fromkeys(tools)), list(dict.fromkeys(libs)), kind
        self.where = ''		# the directory of the command that made it, below the tree
        self.lost = list(dict.fromkeys(lost))		# objects no command made: the caller stops with an error


def commands(line, here):
    """(operator before it, simple command) of a line of sh; for loops unrolled, also nested ones and with file names (here/*); of an
    if with the constant test -n "" the branch that runs"""
    line = re.sub(r'`if \[ (\w+) = (\w+) \] ?; *then echo (\S+?) *; *else echo (\S+?) *; *fi`',	# GDIR, LDIR: another place by system
                  lambda m: m.group(3 if m.group(1) == m.group(2) else 4), line)
    line = re.sub(r'if \[ -n "" \] ?; *then .*?; *(?:else (.*?); *)?fi\b', lambda m: m.group(1) or ':', line)
    lex = shlex.shlex(line, posix=True, punctuation_chars=';&|<>()')
    lex.whitespace_split = True
    lex.commenters = ''
    try:
        toks = unroll(list(lex), here)
    except ValueError:	# a quote over several lines (sed, awk): makes no program
        return
    op, cmd = ';', []
    for t in toks:
        if t and set(t) <= set(';&|()'):
            if cmd:
                yield op, cmd
            op, cmd = t, []
        elif not cmd and t in ('then', 'else', 'do', 'if', 'fi', 'done', '{', '}', '!'):
            continue
        else:
            cmd.append(t)
    if cmd:
        yield op, cmd


def unroll(toks, here):
    out, i = [], 0
    while i < len(toks):
        if toks[i] == 'for' and toks[i + 2:i + 3] == ['in'] and 'do' in toks[i:]:
            do = toks.index('do', i)
            depth, end = 1, do
            while depth:
                end += 1
                depth += {'do': 1, 'done': -1}.get(toks[end], 0) if end < len(toks) else -depth
            words = [w for x in toks[i + 3:do] if x != ';' for w in (sorted(os.path.normpath(os.path.relpath(g, here)) if not x.startswith("./") else "./" + os.path.relpath(g, here) for g in glob.glob(os.path.join(here, x))) if '*' in x else [x])]
            for w in words:
                body = [re.sub(r'\$(%s\b|\{%s\})' % (toks[i + 1], toks[i + 1]), lambda _: w, t) for t in toks[do + 1:end]]
                out += [';'] + unroll(body, here) + [';']
            i = end + 1
        else:
            out.append(toks[i])
            i += 1
    return out


class Files(dict):
    """path -> Made; a new Made gets the directory of the command"""
    here = top = ''

    def __setitem__(self, k, m):
        m.where = m.where or self.here
        dict.__setitem__(self, k, m)


def follow(log, made, top=''):
    cwd = ['/']
    for line in log.replace('\\\n', ' ').split('\n'):
        m = re.match(r"^make(?:\[\d+\])?: (Entering|Leaving) directory '(.*)'$", line)
        if m:
            if m.group(1) == 'Entering':
                cwd.append(m.group(2))
            else:
                cwd.pop()
            continue
        if re.match(r'^make(\[\d+\])?: ', line):
            continue
        here = cwd[-1]
        var, there = {}, False
        for op, c in commands(line, here):
            if op == '||' and there:	# [ -f FILE ] || ...
                continue
            c = [re.sub(r'\$(\w+)', lambda m: var.get(m.group(1), m.group(0)), x) for x in c]
            there = c[:2] == ['[', '-f'] and os.path.isfile(os.path.join(here, c[2]))
            if len(c) == 1 and re.match(r'\w+=', c[0]):
                var[c[0].split('=', 1)[0]] = c[0].split('=', 1)[1]
                continue
            if c[0] == 'cd' and len(c) > 1:
                here = os.path.normpath(os.path.join(here, c[1]))
                continue
            if c[0] in ('make', 'gmake'):	# its commands follow, with their own directory
                continue
            made.here = os.path.relpath(here, top) if top else here
            step(c, here, made, re.match(r'^(\S+ {3,}-c|as {2,}) ?-o ', line))


def step(c, here, made, builtin):
    full = lambda p: os.path.normpath(os.path.join(here, p))
    out = None
    if '>' in c[:-1] or '>>' in c[:-1]:
        i = c.index('>') if '>' in c else c.index('>>')
        out, c = c[i + 1], c[:i] + c[i + 2:]
    c = [x for x in c if x not in ('<', '>')]
    while c and re.match(r'(\w+=|\$\w+$)', c[0]):	# X=Y PROGRAM, $E PROGRAM
        c = c[1:]
    if not c:
        return
    tool = os.path.basename(c[0])
    opt = {}
    args = []
    it = iter(c[1:])
    for a in it:
        if a in WITHARG + (('-u',) if LINKER.match(tool) else ()) and (COMPILER.match(tool) or ASM.match(tool) or LINKER.match(tool)):
            opt[a] = next(it, '')
        elif a.startswith('-'):
            opt[a] = a
        else:
            args.append(a)
    if COMPILER.match(tool):
        srcs = [a for a in args if a.endswith(('.c', '.s', '.i'))]
        flag = [f for f in ('-c', '-S', '-P', '-E') if f in opt]
        if flag:
            for x in srcs:
                o = full(opt.get('-o') or os.path.basename(x)[:-2] + {'-c': '.o', '-S': '.s', '-P': '.i', '-E': '.i'}[flag[0]])
                if builtin and o in made:	# the rule built into make, only because of -B: the object was made in its directory (conf/conf1.o)
                    continue
                m = made.get(full(x))
                made[o] = Made(m.tools if x.endswith('.s') and m and m.tools else [tool], (), 'object')
        elif args:
            m = gather([a for a in args if a not in srcs], full, made, [tool] if srcs else [])
            m.libs += ['lib%s.a' % f[2:] for f in opt if f.startswith('-l')] or ([] if m.libs else ['slibc.a' if tool.startswith('s') else 'libc.a'])
            made[full(opt.get('-o', 'a.out'))] = m
    elif ASM.match(tool):
        for x in args:
            m = made.get(full(x))	# a .s that a compiler wrote: that compiler
            o = full(opt.get('-o') or os.path.basename(re.sub(r'\.s$', '', x)) + '.o')
            if builtin and o in made:
                continue
            made[o] = Made(m.tools if m and m.tools else [tool], (), 'object')
    elif LINKER.match(tool):
        m = gather(args, full, made)
        m.libs += ['lib%s.a' % f[2:] for f in opt if f.startswith('-l')]
        m.kind = 'object' if '-r' in opt else 'program'
        made[full(opt.get('-o', 'a.out'))] = m
    elif tool == 'ar' and len(args) > 1:
        if 'x' in args[0]:	# members of another library: no compiler of this program
            for x in args[2:]:
                made[full(x)] = Made((), [os.path.basename(args[1])], 'object')
            return
        old = made.get(full(args[1]))
        m = gather(args[2:], full, made, old.tools if old else [])
        m.libs, m.kind = [], 'archive'
        made[full(args[1])] = m
    elif tool == 'sh' and args and os.path.basename(args[0]) == 'mkar.sh':	# mkar.sh ARCHIVE MEMBER ... (arhdr.o: the headers of the members)
        m = gather([a for a in args[2:] if a != 'arhdr.o'], full, made)
        m.libs, m.kind = [], 'archive'
        made[full(args[1])] = m
    elif tool == 'sh' and args and os.path.basename(args[0]) == 'stand.sh':	# stand.sh DIR CC FLAGS INC MODULE ... (uucp): compiles without make
        words = c[c.index(args[0]) + 1:]
        for x in words[4:]:
            made[full(os.path.join(words[0], x + '.o'))] = Made([words[1]], (), 'object')
    elif tool == 'sh' and args and os.path.basename(args[0]) == 'mku.sh':	# mku.sh IN.o OUT.o (the kernel of WEGA)
        if full(args[1]) in made:
            made[full(args[2])] = made[full(args[1])]
    elif tool == 'plz':	# the driver of PLZ/SYS: plz -c NAME.p
        for x in args:
            if x.endswith('.p'):
                made[full(os.path.basename(x)[:-2] + '.o')] = Made([tool], (), 'object')
    elif c[0] == './a.out' and full('a.out') in made:	# adventure writes its own image, with the data read in, to the file advent
        made[full('advent')] = made[full('a.out')]
    elif tool == 'ovsplit':	# ovsplit PROGRAM ROOT OVERLAY SIZE
        for x in args[1:3]:
            made[full(x)] = made[full(args[0])]
    elif tool == 'dd':
        a = dict(x.split('=', 1) for x in args if '=' in x)
        if full(a.get('if', '')) in made and 'of' in a:
            made[full(a['of'])] = made[full(a['if'])]
    elif tool in ('cp', 'mv', 'ln') and len(args) > 1:
        for x in args[:-1]:
            d = full(args[-1])
            if len(args) > 2 or os.path.isdir(d):
                d = os.path.join(d, os.path.basename(x))
            made[d] = made.get(full(x)) or copy(full(x), made)
    elif out:
        for x in args:
            if full(x) in made or os.path.isfile(full(x)):
                made[full(out)] = made.get(full(x)) or copy(full(x), made)


def copy(path, made):
    """a file of the tree that is only copied or edited: where is the file itself"""
    m = Made((), (), 'copy')
    m.where = os.path.relpath(path, made.top) if made.top else path
    return m


def gather(files, full, made, tools=()):
    tools, libs, lost = list(tools), [], []
    for f in files:
        b = os.path.basename(f)
        if START.match(b):
            continue
        m = made.get(full(f))
        if b.endswith('.a') or (m and m.kind == 'archive'):
            libs.append(b)
        elif m and m.kind != 'copy':
            tools += m.tools
            libs += m.libs
            lost += m.lost
        elif b.endswith('.o'):
            lost.append(f)
    return Made(tools, libs, 'program', lost)


def read(variant, tree):
    top = os.path.realpath(tempfile.mkdtemp(prefix='buildcmds.', dir=paths.WORK))
    try:
        for d in ('src', 'old'):
            shutil.copytree(os.path.join(tree, d), os.path.join(top, d), symlinks=True)
        with open(os.path.join(top, 'src', 'common', 'cmd', 'Makefile'), 'a') as f:	# -B would make the Makefiles too, by .DEFAULT
            f.write('\nMakefile Make.vars: ;\n')
        made = Files()
        made.top = top
        env = dict(os.environ, LC_ALL='C')
        for args in (['-nBkw', 'all'], ['-nkw', 'install', 'PREFIX=' + ROOT]):
            p = subprocess.run(['make'] + args + ['VARIANT=' + variant, 'VDEF=-D' + variant.upper()], cwd=os.path.join(top, 'src'), env=env,
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
            if p.returncode:
                sys.exit('buildcmds.py: make %s: %s' % (' '.join(args), p.stderr[-600:]))
            follow(p.stdout, made, top)
        return {k[len(ROOT) + 1:]: m for k, m in made.items() if k.startswith(ROOT + '/')}
    finally:
        shutil.rmtree(top)


if __name__ == '__main__':
    r = read(sys.argv[1], sys.argv[2])
    for p in sys.argv[3:] or sorted(r):
        print(p, ', '.join(r[p].tools) or '-', '|', ', '.join(r[p].libs) or '-', '|', r[p].kind, *(['LOST:'] + r[p].lost if r[p].lost else [])) if p in r else print(p, 'not made')
