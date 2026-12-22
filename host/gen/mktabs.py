#!/usr/bin/env python3
"""mktabs.py TERMSDIR PART OUT: the terminal tables of nroff for the host maketerms (host only).

maketerms of WEGA (src/common/cmd/text/roff.d/terms.d) includes the tables tab*.c of a part (-DPART1 .. 3, the #ifdef
blocks of its maketerms.c) and copies their strings with putstr. For a codetab entry it copies at least two bytes
(putstr(p, 2)): an entry "\\000" (1 byte and its end mark) is read beyond its end, into the string that follows it
in memory. The compiler of WEGA puts the strings of the initializers into the data one behind the other, in the order
of the source, none shared; gcc shares equal strings and orders them its own way. So the host maketerms gets its
tables from here: all the strings of a part in one array in the order of the source, the tables as pointers into it
(the struct termtable of terms.hd; the codetab entries without an initializer 0, zzz 0).

OUT: a C file with the array (wlitPART) and the tables of PART; maketerms.c of host/gen includes it instead of the tab*.c."""
import os
import re
import sys

FIELDS = ['bset', 'breset', 'Hor', 'Vert', 'Newline', 'Char', 'Em', 'Halfline', 'Adj']
STRS = ['twinit', 'twrest', 'twnl', 'hlr', 'hlf', 'flr', 'bdon', 'bdoff', 'iton', 'itoff', 'ploton', 'plotoff',
        'up', 'down', 'right', 'left']
NCODE = 256 - 32


def die(msg):
    sys.exit('mktabs.py: ' + msg)


def source(d, name, defs):
    """the text of name with the #include of d inlined, its #define lines into defs"""
    out = []
    for line in open(os.path.join(d, name), encoding='latin-1').read().split('\n'):
        m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
        if m:
            out.append(source(d, m.group(1), defs))
            continue
        m = re.match(r'\s*#\s*define\s+(\w+)\s+(.*?)\s*$', line)
        if m:
            defs[m.group(1)] = m.group(2)
            continue
        if re.match(r'\s*#', line):
            die('%s: %s' % (name, line))
        out.append(line)
    return '\n'.join(out)


def cstring(body):
    """the bytes of a C string literal (without its quotes), as the compiler of WEGA reads it"""
    b = bytearray()
    i = 0
    esc = {'n': 10, 't': 9, 'b': 8, 'r': 13, 'f': 12}
    while i < len(body):
        c = body[i]
        if c != '\\':
            b.append(ord(c))
            i += 1
            continue
        i += 1
        c = body[i]
        m = re.match(r'[0-7]{1,3}', body[i:])
        if m:
            b.append(int(m.group(0), 8) & 0o377)
            i += len(m.group(0))
        else:
            b.append(esc.get(c, ord(c)))	# \\ \" \' and an unknown escape (\|): the character itself
            i += 1
    return bytes(b)


def tokens(text):
    """the tokens of the initializer text: ('s', bytes), ('n', text), punctuation"""
    i = 0
    n = len(text)
    out = []
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            if j < 0:
                die('comment without end')
            i = j + 2
        elif c == '"':
            j = i + 1
            while text[j] != '"':
                j += 2 if text[j] == '\\' else 1
            out.append(('s', cstring(text[i + 1:j])))
            i = j + 1
        elif c.isspace():
            i += 1
        elif c in '{},;=':
            out.append(c)
            i += 1
        else:
            m = re.match(r'[\w/*+\-() ]+', text[i:])
            out.append(('n', m.group(0).strip()))
            i += len(m.group(0))
    return out


def number(expr, defs):
    for k, v in defs.items():
        expr = re.sub(r'\b%s\b' % k, v, expr)
    expr = re.sub(r'\b0([0-7]+)\b', lambda m: str(int(m.group(1), 8)), expr)
    expr = expr.replace('/', '//')
    if not re.match(r'^[\d+\-*/() ]+$', expr):
        die('number: ' + expr)
    return eval(expr)


def tables(d, part):
    """the tab*.c of PART in the order of the #ifdef PART block of maketerms.c"""
    files = []
    on = False
    for line in open(os.path.join(d, 'maketerms.c'), encoding='latin-1'):
        if re.match(r'#ifdef\s+PART%s\b' % part, line):
            on = True
        elif on and line.startswith('#endif'):
            break
        elif on:
            m = re.match(r'#include\s+"([^"]+)"', line)
            if m:
                files.append(m.group(1))
    if not files:
        die('no tables of PART%s' % part)
    return files


def main():
    if len(sys.argv) != 4:
        die('usage: mktabs.py TERMSDIR PART OUT')
    d, part, outname = sys.argv[1:]
    lit = bytearray()
    out = []
    for f in tables(d, part):
        defs = {}
        toks = tokens(source(d, f, defs))
        # struct termtable NAME = { ... } ;
        if toks[0] != ('n', 'struct termtable ' + toks[0][1].split()[-1]) or toks[1] != '=' or toks[2] != '{':
            die('%s: not a struct termtable' % f)
        name = toks[0][1].split()[-1]
        items = []
        cur = None
        for t in toks[3:]:
            if t == ',' or t == '}':
                items.append(cur)
                cur = None
                if t == '}':
                    break
            elif isinstance(t, tuple):
                if cur is not None and not (cur[0] == 's' and t[0] == 's'):
                    die('%s: two values in one item' % f)
                cur = ('s', cur[1] + t[1]) if cur else t
            else:
                die('%s: %r' % (f, t))
        if items and items[-1] is None:
            items.pop()
        vals = []
        for it in items:
            if it[0] == 's':
                vals.append(('s', len(lit)))
                lit += it[1] + b'\0'
            else:
                vals.append(('n', number(it[1], defs)))
        nf = len(FIELDS) + len(STRS)
        if len(vals) < nf or len(vals) > nf + NCODE:
            die('%s: %d values' % (f, len(vals)))
        ini = []
        for k, v in enumerate(vals[:len(FIELDS)]):
            if v[0] != 'n':
                die('%s: %s is a string' % (f, FIELDS[k]))
            ini.append('%d' % v[1])

        def ptr(v):
            if v[0] == 's':
                return 'wlit%s + %d' % (part, v[1])
            if v[1] != 0:
                die('%s: a pointer %d' % (f, v[1]))
            return '0'
        ini += [ptr(v) for v in vals[len(FIELDS):nf]]
        code = [ptr(v) for v in vals[nf:]]
        out.append('struct termtable %s = {\n\t%s,\n\t{ %s },\n\t0\n};\n' % (name, ',\n\t'.join(ini), ', '.join(code) or '0'))
    with open(outname, 'w') as h:
        h.write('/* made by mktabs.py from the tables of PART%s of %s: do not edit */\n' % (part, d))
        h.write('static char wlit%s[%d] = {\n' % (part, len(lit)))
        for i in range(0, len(lit), 16):
            h.write('\t' + ', '.join('%d' % (x if x < 128 else x - 256) for x in lit[i:i + 16]) + ',\n')
        h.write('};\n\n')
        h.write('\n'.join(out))


if __name__ == '__main__':
    main()
