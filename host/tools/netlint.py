#!/usr/bin/env python3
"""netlint.py: calls whose arguments have another size than the parameters of the function.

On the Z8000 (segmented) an int has 2 bytes, a long and a pointer 4; K&R C has no prototypes, so f(p, 0) for a pointer compiles and
goes wrong. The network of 2.11BSD comes from a machine where int and pointer are alike.

    netlint.py [-D...] [-I...] FILE.c ... [-- [-D...] [-I...] FILE.c ...]

All files are read together (-- : other files with other flags, such as the kernel) with clang (the syntax tree as JSON), so a call is checked against the definition in another file.
Reported: argument and parameter of different size, a wrong number of arguments, a function that returns a pointer or a long and
is not declared where it is called. printf and the like are not checked for the number.
"""
import json, re, subprocess, sys, concurrent.futures as cf

def size(t):
    """'2' for char, short, int, enum; '4' for long and pointers; else the type itself."""
    t = t.strip()
    t = re.sub(r'\b(const|volatile|register)\b', '', t).strip()
    if t.endswith('*') or '(*)' in t or t.endswith(']') or t.endswith(')'):
        return '4'
    if re.search(r'\blong\b', t):
        return '4'
    if re.match(r'(unsigned |signed )?(char|short|int|unsigned|_Bool)\b', t) or t.startswith('enum '):
        return '2'
    return t

def qt(n):
    t = n.get('type', {})
    return t.get('desugaredQualType', t.get('qualType', '?'))

def ast(args):
    flags, f = args
    r = subprocess.run(['clang', '-std=gnu89', '-w', '-ferror-limit=0', '-fsyntax-only', '-nostdinc', '-fno-builtin', '--target=msp430', '-Wno-return-type', '-fms-extensions', '-Xclang', '-ast-dump=json'] + flags + [f],
                       capture_output=True, text=True, errors='replace')
    try:
        return f, json.loads(r.stdout), r.stderr
    except ValueError:
        return f, None, r.stderr

def walk(f, tree):
    """(definitions, calls) of one file"""
    defs, calls, line = {}, [], [0]
    def ln(n):
        for k in ('loc', ):
            l = n.get(k, {})
            l = l.get('expansionLoc', l)
            if 'line' in l:
                line[0] = l['line']
        b = n.get('range', {}).get('begin', {})
        b = b.get('expansionLoc', b)
        if 'line' in b:
            line[0] = b['line']
        return line[0]
    def callee(n):
        while n.get('kind') in ('ImplicitCastExpr', 'ParenExpr') and n.get('inner'):
            n = n['inner'][0]
        return n.get('referencedDecl') if n.get('kind') == 'DeclRefExpr' else None
    def go(n):
        l = ln(n)
        k = n.get('kind')
        inner = n.get('inner', [])
        if k == 'FunctionDecl' and any(c.get('kind') == 'CompoundStmt' for c in inner):
            ret = n['type']['qualType'].split('(')[0]
            defs[n['name']] = (f, [qt(c) for c in inner if c.get('kind') == 'ParmVarDecl'], ret)
        if k == 'CallExpr' and inner:
            d = callee(inner[0])
            if d and d.get('kind') == 'FunctionDecl':
                calls.append((f, l, d['name'], [qt(c) for c in inner[1:]], d['type']['qualType'].split('(')[0]))
        for c in inner:
            if c:
                go(c)
    go(tree)
    return defs, calls

def main():
    jobs, flags = [], []
    for a in sys.argv[1:]:
        if a == '--':
            flags = []
        elif a.startswith('-'):
            flags = flags + [a]
        else:
            jobs.append((flags, a))
    defs, calls, bad = {}, [], 0
    with cf.ThreadPoolExecutor(2) as ex:
        for f, tree, err in ex.map(ast, jobs):
            e = [l for l in err.splitlines() if 'error:' in l]
            if e:
                print('%s: %d errors of clang, first: %s' % (f, len(e), e[0]))
            if tree is None:
                bad = 1
                continue
            d, c = walk(f, tree)
            defs.update(d)
            calls += c
    vararg = {'printf', 'log', 'prf'}
    for f, l, name, args, ret in calls:
        if name not in defs:
            continue
        where, par, dret = defs[name]
        out = []
        if len(args) != len(par) and name not in vararg:
            out.append('%d arguments for %d' % (len(args), len(par)))
        for i, (a, p) in enumerate(zip(args, par)):
            if name not in vararg and size(a) != size(p):
                out.append('argument %d: %s for %s' % (i + 1, a, p))
        if size(ret) != size(dret) and dret.strip() != 'void':
            out.append('returns %s, declared %s' % (dret.strip(), ret.strip()))
        if out:
            bad = 1
            print('%s:%d: %s: %s' % (f, l, name, '; '.join(out)))
    return bad

sys.exit(main())
