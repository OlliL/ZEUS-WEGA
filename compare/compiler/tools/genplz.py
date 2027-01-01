"""random modules of PLZ/SYS (plzsys, plzcg) and PLZ/ASM (as), after host/PLZ/doc/plz.md, plzsys.md, plzasm.md"""
import re

ST = ['BYTE', 'WORD', 'LONG', 'SHORT_INTEGER', 'INTEGER', 'LONG_INTEGER']
NUM = ['0', '1', '2', '3', '4', '5', '7', '8', '10', '15', '16', '17', '100', '127', '128', '255', '%FF', '%80', "'a'", 'K0', 'K1', 'SIZEOF WORD', '(2 + 3)']
NUMW = NUM + ['256', '300', '1000', '%7FFF', '%8000', '%FFFF', "'ab'", '-1', '-2', 'K2']


class S:
    """a PLZ/SYS module; the variables by type, the statements right in their types"""

    def __init__(s, r):
        s.r = r; s.t = {t: [] for t in ST}; s.ptr = {t: [] for t in ST}; s.recs = []; s.arrs = {}; s.procs = []; s.d = 0; s.lab = []; s.n = 0

    def c(s, l): return s.r.choice(l)

    def con(s, t): return s.c(NUM if t in ('BYTE', 'SHORT_INTEGER') else NUMW)

    def idx(s, q=2):
        t = s.c(['BYTE', 'WORD', 'INTEGER']); return s.e(t, q + 1) if s.r.random() < .6 else s.c(['0', '1', '3', 'K1'])

    def var(s, t, q=0):
        o = s.r.randrange(9); L = s.loc.get(t, []) + s.t[t]
        if o < 5 and L: return s.c(L)
        if o == 5: return 'a%s[%s]' % (t, s.idx(q + 1))
        if o == 6: return 'g%s[%s %s]' % (t, s.idx(q + 2), s.idx(q + 2))
        if o == 7: return s.c(['p%s^', 'r.f%s', 'ar[1].f%s', 'pr^.f%s', 'pr^.nx^.f%s', 'lr.f%s', 'xr.f%s']) % t
        return s.c(['r.v%s[%s]', 'pr^.v%s[%s]', 'lr.v%s[%s]', 'pa%s^[%s]']) % (t, s.idx(q + 2))

    def e(s, t, q=0):
        r = s.r; o = r.random()
        if q > 3 or o < .25: return s.var(t, q)
        if o < .38: return s.con(t)
        if o < .62: return '%s %s %s' % (s.f(t, q + 1), s.c(['+', '-', '*', '/', 'MOD', 'AND', 'OR', 'XOR']), s.f(t, q + 1))
        if o < .72: return '%s %s' % (s.c(['-', 'ABS', 'NOT', '+']), s.f(t, q + 1))
        if o < .84: return '%s %s' % (t, s.f(s.c(ST), q + 1))
        if o < .92: return s.c(['fn%s(%s)', 'xf%s(%s)']) % (t, s.e(t, q + 1))
        return '(%s)' % s.e(t, q + 1)

    def f(s, t, q):
        x = s.e(t, q); return x if re.fullmatch(r"[\w^.\[\]%']+", x) else '(%s)' % x

    def rel(s, q=0):
        o = s.r.random(); op = s.c(['=', '<>', '<', '>', '<=', '>='])
        if o < .6: t = s.c(ST); return '%s %s %s' % (s.e(t, 1), op, s.e(t, 1))
        if o < .68: t = s.c(ST); return 'p%s %s %s' % (t, op, s.c(['NIL', 'p' + t, '#a%s[%s]' % (t, s.idx())]))
        if o < .74: return '%s %s %s' % (s.c(['r', 'xr', 'pr^', 'lr']), s.c(['=', '<>']), s.c(['r', 'xr', 'pr^', 'lr', 'pr^.nx^']))
        if q > 2: return 'K1 %s %s' % (op, s.var('WORD'))
        if o < .9: return '%s %s %s' % (s.rel(q + 1), s.c(['ANDIF', 'ORIF']), s.rel(q + 1))
        return '(%s)' % s.rel(q + 1)

    def st(s, q=0):
        r = s.r; o = r.randrange(26) if q < 3 else r.randrange(14); t = s.c(ST); I = '  ' * (q + 2)
        if o < 6: return I + '%s %s %s\n' % (s.var(t), s.c([':=', ':=', ':=', '+=', '-=']), s.e(t))
        if o == 6: return I + 'p%s := %s\n' % (t, s.c(['INC p%s', 'DEC p%s', '#a%s[k]', 'NIL', '#r.f%s', 'INC INC p%s', 'pf%s', '#lr.v%s[2]']).replace('%s', t))
        if o == 7: return I + '%s := %s\n' % (s.c(['r', 'lr', 'pr^', 'ar[k]', 'xr', 'pr^.nx^', 'ar[%s]' % s.idx()]), s.c(['r', 'lr', 'pr^', 'ar[1]', 'xr', 'fr(r)', 'fr(pr^)', 'ar[%s]' % s.idx()]))
        if o == 8: return I + '%s %s := two(%s %s)\n' % (s.var('WORD'), s.var(t2 := 'LONG'), s.e('WORD', 1), s.e('BYTE', 1))
        if o == 9: return I + '%s\n' % s.c(['sub', 'xs(%s, %s)' % (s.e('WORD', 1), s.e('LONG', 1)), 'many(%s)' % ' '.join(s.f(x, 1) if x != 'R' else 'lr' for x in ('BYTE', 'WORD', 'LONG', 'INTEGER', 'LONG', 'WORD', 'BYTE', 'R')), 'ptrs(pr p%s #%s)' % ('BYTE', "'text%R'")])
        if o == 10: return I + 'pr := %s\n' % s.c(['PR pr^.nx', '#ar[k]', 'NIL', 'PR #lr', 'INC pr', 'PR pBYTE', 'PR #xr'])
        if o == 11: return I + '%s := WORD %s\n' % (s.var('WORD'), s.c(['pr', '#r', 'pBYTE', '#aLONG[1]']))
        if o == 12 and s.d: return I + s.c(['EXIT', 'REPEAT', 'EXIT FROM ' + s.c(s.lab), 'REPEAT FROM ' + s.c(s.lab)]) + '\n'
        if o == 13: return I + (s.c(['RETURN', 'a%s := a%s' % (t, t)]) if r.random() < .3 else 'b%s := %s' % (t, s.e(t))) + '\n'
        if o < 19:
            x = I + 'IF %s THEN\n%s' % (s.rel(), ''.join(s.st(q + 1) for _ in range(r.randrange(0, 3))))
            if r.random() < .4: x += I + 'ELSE\n' + ''.join(s.st(q + 1) for _ in range(r.randrange(0, 3)))
            return x + I + 'FI\n'
        if o < 22:
            x = I + 'IF %s\n' % s.e(t); b = r.choice([0, 0, 1, 90, 40]); n = r.randrange(1, 9); g = r.choice([1, 1, 2, 13])
            for i in range(n): x += I + '  CASE %s THEN\n%s' % (' '.join(str((b + g * (i * 3 + j)) % 128) for j in range(r.choice([1, 1, 2, 3]))), ''.join(s.st(q + 1) for _ in range(r.randrange(0, 2))))
            if r.random() < .5: x += I + '  ELSE\n' + s.st(q + 1)
            return x + I + 'FI\n'
        s.n += 1; l = 'L%d' % s.n; s.d += 1; s.lab.append(l)
        x = I + '%s DO\n%s' % (l + s.c([':', '']), ''.join(s.st(q + 1) for _ in range(r.randrange(1, 4)))) + I + '  IF %s THEN EXIT FI\n' % s.rel() + I + 'OD\n'
        s.d -= 1; s.lab.pop(); return x

    def init(s, t):
        r = s.r; v = lambda: s.c(NUM + ['?'] if t not in ('SHORT_INTEGER',) else ['1', '0', '?', '5', '127'])
        return s.c(['ARRAY [%d %s] := [%s]' % (n := r.randrange(1, 7), t, ' '.join(v() for _ in range(r.randrange(0, n + 1)))), 'ARRAY [* %s] := [%s]' % (t, ' '.join(v() for _ in range(r.randrange(1, 9)))), 'ARRAY [9 %s] := [1 2 ...]' % t,
                    'ARRAY [2 3 %s] := [1 2 3 4]' % t, 'ARRAY [2 ARRAY [3 %s]] := [[1 2 3] [%s]]' % (t, v()), 'RECORD [a BYTE b %s c ARRAY [2 WORD]] := [1 %s [3 4]]' % (t, v()), 'ARRAY [3 RECORD [a %s b BYTE]] := [[1 2] [] [%s 4]]' % (t, v()), 'ARRAY [* BYTE] := \'ab%%R%%41c\' \'x%%Q\'',
                    '%s := %s' % (t, v()), 'ARRAY [4 RECORD [x BYTE]] := [[1] ...]', '^%s := %s' % (t, s.c(['NIL', '#a%s[2]' % t, 'INC #a%s[1]' % t]))]).replace('%%', '%')

    def module(s):
        r = s.r; o = 'm%d MODULE\nCONSTANT\n  K0 := 0\n  K1 := %d\n  K2 := (300 + %d) * 2\n' % (0, r.randrange(1, 9), r.randrange(99))
        o += 'TYPE\n  R RECORD [%s nx ^R %s]\n  PR ^R\n' % (' '.join('f%s %s' % (t, t) for t in r.sample(ST, 6)), ' '.join('v%s ARRAY [%d %s]' % (t, r.randrange(4, 7), t) for t in ST))
        o += ''.join('  T%s ^%s\n  A%s ARRAY [%d %s]\n' % (t, t, t, r.choice([5, 8, 200]), t) for t in ST)
        G = {k: '' for k in ('GLOBAL', 'INTERNAL', 'EXTERNAL')}
        for t in ST:
            for i in range(r.randrange(1, 4)):
                g = s.c(list(G)); n = '%s%s%d' % (g[0].lower(), t[0].lower() + str(ST.index(t)), i); s.t[t].append(n); G[g] += '  %s %s\n' % (n, t)
            G[s.c(list(G))] += '  a%s A%s\n  g%s ARRAY [4 5 %s]\n  p%s T%s\n  pa%s ^A%s\n  pf%s T%s\n' % ((t,) * 10)
            G['GLOBAL'] += '  b%s %s\n' % (t, t)
        G['INTERNAL'] += '  r R\n  ar ARRAY [4 R]\n  pr PR\n  k WORD\n'
        G['EXTERNAL'] += '  xr R\n  xs PROCEDURE (WORD LONG)\n  fr PROCEDURE (R) RETURNS (R)\n  ptrs PROCEDURE (PR TBYTE TBYTE)\n  many PROCEDURE (BYTE WORD LONG INTEGER LONG WORD BYTE R)\n  two PROCEDURE (WORD BYTE) RETURNS (WORD LONG)\n  sub PROCEDURE\n' + ''.join('  xf%s PROCEDURE (%s) RETURNS (%s)\n' % (t, t, t) for t in ST)
        for g in r.sample(list(G), 3): o += g + '\n' + G[g]
        o += 'INTERNAL\n' + ''.join('  i%d %s\n' % (i, s.init(s.c(ST))) for i in range(r.randrange(0, 6)))
        o += ''.join('  fn%s PROCEDURE (x %s) RETURNS (y %s)\n    ENTRY\n      y := x + 1\n  END fn%s\n' % (t, t, t, t) for t in ST)
        for k in range(r.randrange(1, 4)):
            s.loc = {}; P = r.sample(ST, r.randrange(0, 5)); L = r.sample(ST, r.randrange(0, 5)); par = loc = ''
            for t in P: par += ' q%s %s' % (t, t); s.loc.setdefault(t, []).append('q' + t)
            for t in L: loc += '      l%s z%s %s\n' % (t, t, t); s.loc.setdefault(t, []).extend(['l' + t, 'z' + t])
            ret = s.c(['', 'WORD', 'LONG', 'BYTE'])
            if ret: s.loc.setdefault(ret, []).append('res')
            o += 'GLOBAL\n  main%d PROCEDURE%s%s\n    LOCAL\n%s      lr R\n%s    ENTRY\n%s  END main%d\n' % (k, ' (%s)' % par[1:] if par else '', ' RETURNS (res %s)' % ret if ret else '', loc, '      big ARRAY [%d BYTE]\n' % r.choice([3, 100, 300]) if r.random() < .3 else '', ''.join(s.st() for _ in range(r.randrange(1, 9))), k)
        return o + 'END m0\n'


REG = {'': ['r%d' % i for i in range(16)], 'b': ['rh%d' % i for i in range(8)] + ['rl%d' % i for i in range(8)], 'l': ['rr%d' % i for i in range(0, 16, 2)], 'q': ['rq0', 'rq4', 'rq8', 'rq12']}


def plzasm(r):
    c = r.choice; seg = r.random() < .4
    num = lambda: c(['0', '1', '2', '4', '7', '8', '15', '16', '17', '255', '256', '%7FFF', '%8000', '65535', '65536', '%(2)1011', '%(8)17', "'a'", "'ab'", 'K', 'SIZEOF w', 'SIZEOF t', '%12345678', '0-1'])
    def ce(q=0):
        if q > 2 or r.random() < .4: return num()
        return c(['(%s %s %s)' % (ce(q + 1), c(['+', '-', '*', '/', 'MOD', 'LAND', 'LOR', 'LXOR', 'SHL', 'SHR', '=', '<', '<>', '>=', '>', '<=']), ce(q + 1)), '%s %s' % (c(['-', '+', 'LNOT']), num())])
    ad = lambda: c(['w', 'b', 'x', 'lg', 't[3]', 'rec.a2', 'rec.a3[1]', 'ew', 'w + 2', 'ew - 4', 'lab', 'lab+2', 'fwd', 'sbr', '%1234', 'gr[1 2]', 't + ' + num(), 'xs', '$', '$+4'] + (['|w|', '|x + 2|', '<<3>>%1234', '|<<1>>5|', '|ew|'] if seg else []))
    ar = lambda: c(REG['l'][1:] if seg else REG[''][1:]); w = lambda: c(REG['']) if r.random() < .05 else c(REG[''][1:])
    def op(z, k='ridxbh'):
        m = c(k)
        return {'r': lambda: c(REG[z]), 'i': lambda: '#' + c([ce(), ce(), ad(), num(), num()] + (['SEG w', 'OFFSET x'] if seg else []) + ['2']), 'd': ad, 'x': lambda: '%s(%s)' % (ad(), w()), 'b': lambda: '%s(#%s)' % (ar(), ce()), 'h': lambda: '%s(%s)' % (ar(), w()), '@': lambda: '@' + ar()}[m]()
    CC = ['z', 'nz', 'c', 'nc', 'pl', 'mi', 'eq', 'ne', 'ov', 'nov', 'pe', 'po', 'lt', 'ge', 'le', 'gt', 'ult', 'uge', 'ule', 'ugt']
    nl = [0]; loops = []
    def ins(q=0):
        o = r.randrange(34); z = c(['', '', 'b', 'l']); y = '' if z == 'l' else z; R = c(REG[z])
        if o < 4: return 'ld%s %s,%s' % (z, R, op(z, 'riddxxbh@'))
        if o < 6: return 'ld%s %s,%s' % (z, op(z, 'dxbh@'), c([R, R, '#' + ce()]))
        if o < 9: return '%s%s %s,%s' % (c(['add', 'sub', 'cp']), z, R, op(z, 'ridx@'))
        if o == 9: return '%s%s %s,%s' % (c(['and', 'or', 'xor', 'adc', 'sbc', 'ex']), y, c(REG[y]), op(y, 'ridx@'))
        if o == 10: return '%s%s %s%s' % (c(['inc', 'dec']), y, op(y, 'rdx@'), c(['', ',#1', ',#16', ',#' + ce()]))
        if o == 11: return '%s%s %s' % (c(['clr', 'com', 'neg', 'test', 'tset']), y, op(y, 'rdx@'))
        if o == 12: return '%s%s %s,%s' % (c(['bit', 'set', 'res']), y, op(y, 'rdx@'), c(['#%d' % r.randrange(17), w()]))
        if o == 13: return '%s%s %s,#%s' % (c(['sla', 'sra', 'sll', 'srl', 'rl', 'rr', 'rlc', 'rrc']), z, R, c([num(), '1', '2', '8']))
        if o == 14: return '%s%s %s,%s' % (c(['sda', 'sdl']), z, R, w())
        if o == 15: return c(['mult ' + c(REG['l']), 'div ' + c(REG['l'])]) + ',' + op('', 'ridx@') if r.random() < .6 else c(['multl', 'divl']) + ' %s,%s' % (c(REG['q']), op('l', 'ridx@'))
        if o == 16: return 'push%s @%s,%s' % (y.replace('b', ''), ar(), op('', 'ridx@')) if r.random() < .5 else 'pop %s,@%s' % (op('', 'rdx@'), ar())
        if o < 19: return c(['jr %s,%s', 'jp %s,%s', 'jpr %s,%s']) % (c(CC), c(['lab', 'fwd', 'lab', '$1', '$+2'] + [ad()]))
        if o == 19: return c(['call sbr', 'calr sbr', 'callr sbr', 'callr xs', 'call @' + ar(), 'call ' + op('', 'dx'), 'jp @' + ar(), 'djnz %s,lab' % w(), 'dbjnz %s,lab' % c(REG['b']), 'ret', 'ret ' + c(CC)])
        if o == 20: return c(['ldir', 'lddr', 'ldi', 'ldd', 'ldirb', 'trib', 'trdrb', 'trtib', 'trtirb', 'inir', 'otirb', 'sinir', 'outi', 'ind']) + ' @%s,@%s,%s' % (ar(), ar(), w())
        if o == 21: return c(['cpir', 'cpdr', 'cpi', 'cpsirb', 'cpsd', 'cpirb']) + ' %s,@%s,%s,%s' % (c([w(), c(REG['b']), '@' + ar()]), ar(), w(), c(CC))
        if o == 22: return 'ldm %s,%s,#%s' % (*c([(w(), op('', 'dx@')), (op('', 'dx@'), w())]), num())
        if o == 23: return c(['lda %s,%s' % (ar(), op('', 'dxbh')), 'ldar %s,lab' % ar(), 'ldr %s,w' % w(), 'ldrb lab,rl1', 'ldk %s,#%s' % (w(), num()), 'ldctl fcw,r1', 'ldctl r2,nspoff', 'ldctlb flags,rl3', 'ldps ' + op('', 'dx@')])
        if o == 24: return c(['nop', 'halt', 'iret', 'ei vi', 'di vi,nvi', 'setflg c,z', 'resflg s,v', 'comflg p', 'sc #%s' % num(), 'mbit', 'mset', 'mres', 'mreq r4', 'dab rl1', 'exts rr2', 'extsb r3', 'extsl rq4', 'rldb rl1,rh2', 'tcc %s,%s' % (c(CC), w()), 'in r1,%s' % c(['@r2', num()]), 'outb %s,rl1' % num(), 'sin r3,5'])
        if o == 25: return c(['fadd f1,f2', 'flds f%d,@%s' % (r.randrange(8), ar()), 'fldd rq4,f3' if r.random() < .1 else 'fldd f3,@r4', 'fmuls f1,rr2', 'fldiq f2,@' + ar(), 'fcp f1,f2', 'fclr f5', 'fldm @%s,f2,#3' % ar(), 'fldctl fflags,r3', 'fsetmode rnz', 'fcpz f1', 'fldbcd f1,@' + ar(), 'fldtl rr4,f2', 'fsettrap inv', 'fldm f1,@%s,#%s' % (ar(), num()), 'fresflg inv,ovf'])
        if o == 26: return c(['bval ', 'wval ', 'lval ']) + c([ce(), ce(), ad(), 'fwd - lab', 'lab + 2'])
        if q > 2: return 'nop'
        if o < 29: return 'if %s then\n%s%sfi' % (c(CC), blk(q), 'else\n' + blk(q) if r.random() < .4 else '')
        if o < 31: return 'if %s\n%s%sfi' % (R, ''.join('case %s then\n%s' % (' '.join(op(z, 'riid@') for _ in range(r.randrange(1, 4))), blk(q)) for _ in range(r.randrange(1, 4))), 'else\n' + blk(q) if r.random() < .4 else '')
        if o < 33:
            nl[0] += 1; l = 'lp%d' % nl[0]; loops.append(l); x = '%s: do\n%s%s\nod' % (l, blk(q), 'if %s then %s fi' % (c(CC), c(['exit', 'repeat', 'exit from ' + c(loops), 'repeat from ' + c(loops)]))); loops.pop(); return x
        return c(['$even', '$listoff', '$liston', '$page', '$if K $then\nnop\n$else\nwval 1\n$fi', '$if nodef\nnop\n$fi', '$liston $tty', '$listoff $bex', '$abs %40', '$rel', '$section s%d_p' % r.randrange(4), '$sdefault'] + (['$section d_b'] if r.random() < .05 else []))
    def blk(q): return ''.join('  ' + ins(q + 1) + '\n' for _ in range(r.choice([0, 1, 1, 2, 3, 40 if r.random() < .1 else 1])))
    ini = lambda: c([' := ' + ce(), '', ' := ' + num(), '', ' := x' if r.random() < .2 else ''])
    o = 'tmod module\n' + ('$segmented\n' if seg else c(['', '$nonsegmented\n'])) + 'constant\n  K := %s\n  ACC := r5\n  K3 := %s\n' % (c(['0', '1', '5']), ce())
    o = o.replace('SIZEOF w', '2').replace('SIZEOF t', '8')
    o += 'type\n  RC record [a1 byte a2 word a3 array [4 long]]\nexternal\n  ew word\n  xs procedure\n  el label\nglobal\n  w word%s\n  b byte%s\n  lg long%s\n  x array [* byte] := %s\n' % (ini(), c(['', ' := ' + ce()]), ini(), c(["'abc%R'", '[1 2 3]', "'a' 'b%41'"]))
    o += 'internal\n  t array [8 word]%s\n  rec RC%s\n  gr array [3 4 byte]\n' % (c(['', ' := [1 ? 3]', ' := [w 2 lab]']), c(['', ' := [1 2 [3 4]]', ' := [1 2 []]']))
    if r.random() < .3: o += c(['$section dat\n', '$section bs_b\n', '$abs %100\n', '$even\n']) + '  more array [%d byte]\n  mw long := %s\n' % (r.randrange(1, 6), ce()) + c(['$sdefault\n', '$rel\n', ''])
    o += '  sbr procedure\n  entry\n  $1: dec r2,#1\n   jr nz,$1\n   ret\n  end sbr\n'
    o += 'global\n  main procedure\n%s  entry\n  lab: nop\n%s  $1: nop\n%s  fwd: ret\n  end main\n' % (c(['', '  local\n    lw word := 3\n    ll label\n']), ''.join('  ' + ins() + '\n' for _ in range(r.randrange(1, 14))), ''.join('  ' + ins() + '\n' for _ in range(r.randrange(0, 8))))
    return o + 'end tmod\n'


TOK = re.compile(r"'[^'\n]*'|![^!]*!|%[0-9A-Fa-f(]+|\w+|\s+|[:+\-<>]?=|<>|.", re.S)


def swap(r, a, b, n):
    """n tokens of a by others of a or of b, or doubled, or dropped"""
    t = TOK.findall(a); q = [x for x in TOK.findall(b) if x.strip()] + [x for x in t if x.strip()]
    ix = [i for i, x in enumerate(t) if x.strip()]
    for _ in range(n):
        i = r.choice(ix); o = r.random()
        t[i] = '' if o < .2 else t[i] + ' ' + t[i] if o < .35 else r.choice(q) if o < .8 else r.choice(NUMW)
    return ''.join(t)


def program(p, r, fs, read):
    new = plzasm if p == 'as' else lambda r: S(r).module()
    o = r.random()
    if fs and o < .45:
        a = read(r.choice(fs)); k = 0
        while len(a) > 15000 and k < 9: a = read(r.choice(fs)); k += 1
        return swap(r, a, read(r.choice(fs)), r.choice([1, 1, 2, 4]))
    t = new(r)
    return swap(r, t, t, r.choice([1, 2])) if o > .9 else t
