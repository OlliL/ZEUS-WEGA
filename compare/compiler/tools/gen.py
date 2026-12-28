"""gen.py - programs of random K&R C (and assembler) for covset.py fuzz; the same seed gives the same text"""
import glob, os, random, re
TOP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPO = os.path.dirname(os.path.dirname(TOP))

HEAD = '''struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
'''
CONST = ['0', '1', '2', '3', '4', '5', '7', '8', '9', '10', '15', '16', '17', '31', '32', '64', '100', '127', '128', '255', '256', '512', '1000', '1024', '4096', '-1', '-2', '-8', '-16', '-17', '-128',
         '-256', '32767', '0x7f', '0xff', '0xff00', '0x8000', '0xffff', '0x7fff', '0177', "'a'", "'\\n'", "'\\0'"]
LCONST = ['0L', '1L', '2L', '4L', '10L', '-1L', '100000L', '65535L', '65536L', '0xffffL', '0xffff0000L', '0x10000L', '-65536L', '0x7fffffffL', '256L', '16L']
DCONST = ['0.0', '1.0', '1.5', '-2.0', '3.14159', '1e10', '.5', '100.', '1e-3']


class G:
    def __init__(self, r, style):
        self.r = r; self.style = style; self.lab = 0; self.depth = 0; self.loops = 0; self.sw = 0
        self.iv = ['i', 'j', 'k', 'n']; self.labels = []

    def c(self, *a): return self.r.choice(a)
    def p(self, x): return self.r.random() < x

    # lvalues by type
    def lv(self, t, d=0):
        r = self.r
        if t == 'i':
            return self.c('i', 'j', 'k', 'n', 'i', 'j', 'si', 'gi', '*p', '*gp', 'p[%s]' % self.idx(d), 'a[%s]' % self.idx(d), 'ga[%s]' % self.idx(d), 'gm[%s][%s]' % (self.idx(d), self.idx(d)),
                          'x.a', 'y->a', 'y->arr[%s]' % self.idx(d), 'x.arr[%s]' % self.idx(d), 'gsa[%s].a' % self.idx(d), 'gsp->nx->a', 'sa[%s]' % self.idx(d), 'x.f1', 'y->f1', 'guu.ui', 'w.ui', 'sta[%s].ti' % self.idx(d),
                          '*p++', '*--p', 'p[1]', 'gb.y', 'stv')
        if t == 'u':
            return self.c('u', 'v', 'u', 'v', 'gu', 'su', 'x.f2', 'y->f2', 'gss.f2')
        if t == 'l':
            return self.c('l', 'm', 'l', 'm', 'gl', 'sl', '*q', 'q[%s]' % self.idx(d), 'la[%s]' % self.idx(d), 'gla[%s]' % self.idx(d), 'x.b', 'y->b', 'gsa[%s].b' % self.idx(d), 'w.ul', '*q++')
        if t == 'c':
            return self.c('c', 'h', 'c', 'gc', 'guc', '*s', '*s++', 's[%s]' % self.idx(d), 'gs[%s]' % self.idx(d), 'ca[%s]' % self.idx(d), 'x.c', 'y->c', 'sc[%s]' % self.idx(d), 'w.uc[%s]' % self.idx(d), 'sta[%s].tc' % self.idx(d))
        if t == 'd':
            return self.c('d', 'e', 'gd', 'sd', 'f', 'gf', 'da[%s]' % self.idx(d), 'gda[%s]' % self.idx(d), 'x.dd', 'y->dd', 'w.ud')
        if t == 'p':
            return self.c('p', 'gp', 'p')
        return 'i'

    def idx(self, d):
        if d > 2 or self.p(.55): return self.c('i', 'j', 'k', 'n', '0', '1', '2', '3', 'c', 'u', 'i+1', 'j-1', 'k+2', 'i-1')
        return self.ex(self.c('i', 'i', 'c', 'u', 'l'), d + 2)

    def const(self, t):
        return self.r.choice({'l': LCONST, 'd': DCONST}.get(t, CONST))

    def ex(self, t=None, d=0):
        t = t or self.c('i', 'i', 'u', 'l', 'c', 'd')
        if d >= 4: return self.lv(t, 5) if self.p(.6) else self.const(t)
        k = self.r.random()
        n = d + 1
        if k < .2: return self.lv(t, d)
        if k < .3: return self.const(t)
        if t == 'p':
            return self.c('p', 'gp', '&i2', '&a[%s]' % self.idx(d), 'p + %s' % self.ex('i', n), 'p - 1', 'ga', '&x.a', 'y->arr', '(int *)s', '&gm[1][2]', '(%s ? p : gp)' % self.ex('i', n))
        if t == 'd':
            o = self.r.randrange(9)
            if o < 4: return '(%s %s %s)' % (self.ex(self.c('d', 'd', 'i', 'l'), n), self.c('+', '-', '*', '/'), self.ex('d', n))
            if o == 4: return '(-%s)' % self.ex('d', n)
            if o == 5: return '(double)%s' % self.lv(self.c('i', 'l', 'u', 'c'), n)
            if o == 6: return 'fd(%s)' % self.args(n)
            if o == 7: return '(%s = %s)' % (self.lv('d', n), self.ex(None, n))
            return '(%s ? %s : %s)' % (self.cond(n), self.ex('d', n), self.ex('d', n))
        o = self.r.randrange(30)
        T = {'c': 'i'}.get(t, t)
        S = lambda: self.ex(self.c(T, T, T, 'c', 'i' if T != 'l' else 'l', 'u' if T != 'l' else 'i'), n)
        if o < 8: return '(%s %s %s)' % (S(), self.c('+', '-', '&', '|', '^', '*'), S())
        if o < 10: return '(%s %s %s)' % (S(), self.c('*', '/', '%'), self.c(self.const(T), S()))
        if o < 12: return '(%s %s %s)' % (S(), self.c('<<', '>>'), self.c('1', '2', '3', '4', '7', '8', '9', '15', '16', 'i', 'n', '(j & 7)', '(-1)', '31', '24'))
        if o < 13: return '(%s %s)' % (self.c('-', '~', '!', '~', '-'), S())
        if o < 15: return '(%s)' % self.cond(n)
        if o < 17:
            x = self.lv(t, n); return self.c('%s++', '++%s', '%s--', '--%s') % x if not x.startswith('*') and 'f1' not in x and 'f2' not in x else '(%s)' % x
        if o < 19: return '(%s %s %s)' % (self.lv(t, n), self.c('=', '+=', '-=', '&=', '|=', '^=', '*=', '/=', '%=', '<<=', '>>='), S())
        if o < 21: return '(%s ? %s : %s)' % (self.cond(n), S(), S())
        if o < 23: return '(%s)%s' % (self.c('int', 'unsigned', 'long', 'char', 'short', 'UC', 'unsigned'), self.lv(self.c('i', 'l', 'c', 'u', 'd'), n))
        if o == 23: return '%s(%s)' % ({'l': 'fl', 'c': 'fc', 'u': 'fu'}.get(t, self.c('f0', 'f0', '(*gpf)', '(*g)')), self.args(n))
        if o == 24: return '(%s, %s)' % (self.ex(None, n), S())
        if o == 25: return self.c('sizeof(struct s)', 'sizeof a', 'sizeof(long)', '(p - gp)', '(int)(&a[3] - p)', '(y - gsa)', 'fs(i).a', 'fb(1).y', '(y->nx == y)')
        if o == 26 and T != 'l': return '(%s & %s)' % (S(), self.c('1', '2', '4', '0x80', '0x100', '0x8000', '0xff', '~1', '~0x10'))
        if o == 27: return '((%s & %s) %s 0)' % (S(), self.c('1', '2', '0x4000', '0x80', '0xf0'), self.c('==', '!='))
        return self.lv(t, n)

    def args(self, d):
        return ', '.join(self.c(self.ex(None, d + 1), self.ex(None, d + 1), 'x', '&x', '"str"', 's', 'p', 'gs', 'gb', '3', '2L', '1.5') for _ in range(self.r.randrange(5)))

    def cond(self, d=0):
        o = self.r.randrange(10)
        n = d + 1
        t = self.c('i', 'i', 'u', 'l', 'c', 'd', 'c', 'p')
        if o < 6:
            if t == 'p': return self.c('p == 0', 'p < gp', 'p != &a[2]', 'p', 's != 0', 'y == gsp', '*s == 0', 'p >= gp')
            return '%s %s %s' % (self.ex(t, n), self.c('<', '>', '<=', '>=', '==', '!='), self.c(self.const(t), '0', self.ex(t, n)))
        if o < 8 and d < 3: return '(%s) %s (%s)' % (self.cond(n), self.c('&&', '||'), self.cond(n))
        if o == 8: return '!(%s)' % self.cond(n) if d < 3 else '!i'
        return self.ex(self.c('i', 'l', 'c', 'u', 'd'), n)

    def asg(self):
        t = self.c('i', 'i', 'i', 'u', 'l', 'c', 'd', 'p', 's')
        if t == 's':
            return self.c('x = *y', '*y = x', 'gss = x', 'x = fs(%s)' % self.args(2), 'gsa[%s] = gss' % self.idx(1), 'gb = fb(i)', 'z = gb', 'gb = z', '*y++ = x', 'f0(x, gb)', 'x = i ? gss : *y', 'y = y->nx',
                          'y = &gsa[%s]' % self.idx(1), 'st1 = sta[i]', 'w = guu', 'sta[%s] = sta[j]' % self.idx(1), 'y = (struct s *)0', 's = "text"', 's = gs + %s' % self.ex('i', 2), 'g = f0', 'gpf = g', 's = fp(s, i)')
        if t == 'p': return 'p %s' % self.c('= %s' % self.ex('p', 1), '++', '--', '+= %s' % self.ex('i', 2), '-= 2')
        if self.p(.15): return '%s%s' % (self.c('i', 'j', 'l', 'c', 'u', 'd', 'x.a', 'y->b', '(*p)', 'a[i]', 'gi', 'gl', 'gc', 'n', 'x.f1', 'd', 'f'), self.c('++', '--'))
        op = self.c('=', '=', '=', '=', '+=', '-=', '*=', '/=', '&=', '|=', '^=', '<<=', '>>=', '%=')
        if t == 'd' and op not in ('=', '+=', '-=', '*=', '/='): op = '='
        return '%s %s %s' % (self.lv(t), op, self.ex(self.c(t, t, t, None) or t if t != 'd' else self.c('d', 'd', 'i', 'l'), 1))

    def block(self, d, n=None):
        return '{\n' + ''.join(self.st(d + 1) for _ in range(n or self.r.randrange(1, 4))) + '\t' * d + '}\n'

    def loop(self, d):
        """loops as the loop optimizer wants them: a counter, arrays indexed with it, what does not change"""
        v, w = self.r.sample(['i', 'j', 'k'], 2)
        lim = self.c('n', '10', '100', 'n', 'gi', 'n - 1', 'x.a', 'u')
        step = self.c('++', '++', '--', ' += 2', ' += n', ' -= 3', ' += 4')
        ar = [('a[%s]', 'i'), ('ga[%s]', 'i'), ('p[%s]', 'i'), ('la[%s]', 'l'), ('ca[%s]', 'c'), ('gla[%s]', 'l'), ('gs[%s]', 'c'), ('gda[%s]', 'd'), ('gsa[%s].a', 'i'), ('gsa[%s].b', 'l'), ('gm[%s][2]', 'i'), ('gm[k][%s]', 'i'),
              ('sa[%s]', 'i'), ('y->arr[%s]', 'i'), ('y[%s].a', 'i'), ('gm[%s][j]', 'i'), ('sta[%s].ti', 'i')]
        ix = lambda: self.c(v, v, v, v + '+1', v + '-1', v + '*2', v + '*4+1', '3*' + v, v + '+n', 'n-' + v, v + '+' + w, v + '<<1', '%s*n' % v, '-' + v, '%s*5+%s' % (v, w), '(char)' + v, '(unsigned)' + v)
        body = []
        for _ in range(self.r.randrange(1, 5)):
            A, t = self.r.choice(ar); C, t2 = self.r.choice(ar)
            o = self.r.randrange(8)
            if o < 4: body.append('%s %s %s;' % (A % ix(), self.c('=', '+=', '=', '-=', '*='), self.c(C % ix(), '%s + n' % (C % ix()), v, '%s * %s' % (v, self.c('3', 'n', '7', '12')), 'gi * n', 'gl + m', 'l * 3', '0', self.ex(t, 3))))
            elif o == 4: body.append('if (%s %s %s) %s;' % (A % ix(), self.c('<', '==', '>', '!='), self.c('0', C % ix(), 'n', '5'), self.c('break', 'continue', self.asg(), 'goto out')))
            elif o == 5: body.append('%s += %s;' % (self.c('l', 'm', 'j', 'u', 'gi', 'si', 'd'), A % ix()))
            elif o == 6 and d < 4: body.append(self.loop(d + 1).strip())
            else: body.append(self.asg() + ';')
        b = '{\n' + ''.join('\t' * (d + 1) + x + '\n' for x in body) + '\t' * d + '}\n'
        o = self.r.randrange(6)
        T = '\t' * d
        ini = self.c('0', '0', '1', 'n', '-5', '100', 'gi', 'j')
        if o < 3: return T + 'for (%s = %s; %s %s %s; %s%s) %s' % (v, ini, v, self.c('<', '<=', '!=', '>', '>='), lim, v, step, b)
        if o == 3: return T + '%s = %s;\n%swhile (%s) %s' % (v, ini, T, self.c('%s < %s' % (v, lim), v + '--', '--%s >= 0' % v, '%s++ < %s' % (v, lim), '*p++ != %s' % v), b)
        if o == 4: return T + 'do %s' % b[:-1] + ' while (%s);\n' % self.c('++%s < %s' % (v, lim), v + '--', '--n', 'l-- > 0', '*s++', '%s != %s' % (v, w))
        return T + 'for (p = %s; p < &%s[%s]; p++) %s' % (self.c('a', 'ga', 'sa'), self.c('a', 'ga', 'sa'), self.c('5', 'n', '10'), b)

    def st(self, d):
        T = '\t' * d
        o = self.r.randrange(24)
        if d > 4 or o < 8: return T + self.asg() + ';\n'
        if o < 11: return T + 'if (%s) %s' % (self.cond(), self.block(d)) + (T + 'else %s' % self.block(d) if self.p(.4) else '')
        if o < 15:
            self.loops += 1; x = self.loop(d); self.loops -= 1; return x
        if o == 15:
            self.loops += 1; x = T + 'while (%s) %s' % (self.cond(), self.block(d)); self.loops -= 1; return x
        if o == 16:
            v = self.c(*([range(0, 12)] * 2 + [[1, 5, 100, 1000, -7, 32000, 77, 4, 300]] + [range(-3, 6)] + [[10, 20]] + [["'a'", "'b'", "'c'", "'x'"]] + [range(3, 40, 2)]))
            v = list(v); self.r.shuffle(v); s = T + 'switch (%s) {\n' % self.ex(self.c('i', 'c', 'u', 'l', 'i'), 1); self.sw += 1
            for x in v[:self.r.randrange(1, 11)]:
                s += T + 'case %s:\n' % x + (self.st(d + 1) if self.p(.8) else '') + (T + '\tbreak;\n' if self.p(.6) else '')
            if self.p(.6): s += T + 'default:\n' + self.st(d + 1)
            self.sw -= 1
            return s + T + '}\n'
        if o == 17: return T + self.c('f0(%s);\n' % self.args(1), 'fl(%s);\n' % self.args(1), '(*g)(%s);\n' % self.args(1), 'i = f0(%s);\n' % self.args(1))
        if o == 18:
            if self.loops or self.sw: return T + ('break;\n' if self.sw or self.p(.5) else 'continue;\n')
            return T + 'if (%s) return;\n' % self.cond()
        if o == 19: return T + 'if (%s) goto %s;\n' % (self.cond(), self.c('out', 'L1', 'L2'))
        if o == 20: return T + '{ %s int i; register char *s; static long l; long j; i = %s; s = gs; j = l; %s; }\n' % (self.c('', 'extern int ex1;', 'struct t c; c.ti = 1;'), self.ex('i', 2), self.c('ga[i] = j', 'l++', '*s++ = i'))
        if o == 21: return T + 'if (%s)\n%s\t%s;\n%selse if (%s)\n%s\t%s;\n%selse\n%s\t%s;\n' % (self.cond(), T, self.asg(), T, self.cond(), T, self.asg(), T, T, self.asg())
        if o == 22: return T + self.asg() + ';\n' + T + self.asg() + ';\n'
        return T + 'return%s;\n' % self.c('', '(%s)' % self.ex('i', 1))

    def data(self):
        o = self.r.randrange(16); n = 'v%d' % self.r.randrange(10000)
        k = lambda: self.r.choice(CONST)
        return [lambda: 'int %s = %s;' % (n, k()), lambda: 'long %s[] = { %s };' % (n, ', '.join(self.r.choice(LCONST + CONST) for _ in range(4))), lambda: 'char %s[] = "abc\\n\\033\\\\%d";' % (n, self.r.randrange(99)),
                lambda: 'char *%s[] = { "one", "two", 0, gs, gs + 3, &gs[2] };' % n, lambda: 'struct s %s = { 1, 2L, \'c\', 3, 100, { 1, 2 }, 1.5, &gss };' % n, lambda: 'struct t %s[] = { \'a\', 1, { \'b\', 2 }, 3 };' % n,
                lambda: 'double %s = %s; float %sf = %s;' % (n, self.r.choice(DCONST), n, self.r.choice(DCONST)), lambda: 'static int %s[3][2] = { { 1, 2 }, { 3 }, 4 };' % n, lambda: 'int (*%s[])() = { f0, 0 };' % n,
                lambda: 'char %s[5] = "ab", %sq[2] = "xy";' % (n, n), lambda: 'enum %s { E%s, F%s = 5, H%s } %sv = F%s;' % (n, n, n, n, n, n), lambda: 'unsigned %s = %s, *%sp = &%s;' % (n, k(), n, n), lambda: 'static struct { int a : 4, b : 5, : 0, c : 2; } %s = { 1, 2, 3 };' % n,
                lambda: 'int %s = sizeof(struct s) + (3 << 2) * 5 %% 7 - (1 ? 2 : 3);' % n, lambda: 'typedef struct %s { struct %s *l, *r; } N%s, *P%s; P%s r%s;' % (n, n, n, n, n, n), lambda: 'char %s = \'\\177\', %sb[3] = { 1, 2, 3 }; short %ss = -5;' % (n, n, n)][o]()

    def func(self, k):
        reg = lambda x: ('register ' if self.p(.45) else '') + x
        ty = self.c('', 'int ', 'long ', 'char ', 'double ', 'struct s *', 'unsigned ', 'static ', 'struct b6 ', 'char *', 'float ')
        pars = [('i', 'int i;'), ('p', 'int *p;'), ('l', 'long l;'), ('c', 'char c;'), ('u', 'unsigned u;'), ('d', 'double d;'), ('y', 'struct s *y;'), ('n', 'int n;'), ('s', 'char *s;'), ('f', 'float f;'), ('z', 'struct b6 z;'), ('g', 'int (*g)();')]
        self.r.shuffle(pars)
        m = self.r.randrange(len(pars) + 1)
        P, L = pars[:m], pars[m:]
        s = '%st%d(%s)\n' % (ty, k, ', '.join(x for x, _ in P)) + ''.join(reg(t) + ' ' if not t.startswith(('float', 'struct b6')) else t + ' ' for _, t in P) + ('\n' if P else '') + '{\n'
        for _, t in L + [('', 'int j, k;'), ('', 'long m, *q;'), ('', 'unsigned v;'), ('', 'unsigned char h;'), ('', 'double e;')]:
            s += '\t' + (reg(t) if not t.startswith(('float', 'struct b6')) else t) + '\n'
        s += '\tint i2, a[5]; long la[4]; char ca[%d]; double da[3]; struct s x; union u w; static int stv%s;\n\n' % (self.c(10, 3, 300), self.c('', ' = 3'))
        n = self.r.randrange(1, 5)
        b = [self.st(1) for _ in range(n)]
        b.insert(self.r.randrange(len(b) + 1), 'L1:\n'); b.insert(self.r.randrange(len(b) + 1), 'L2:\n')
        if self.style == 'loop': b.insert(self.r.randrange(len(b) + 1), self.loop(1))
        s += ''.join(b) + 'out:\n'
        base = ty.strip()
        ret = {'long': 'l', 'char': 'c', 'double': 'd', 'float': 'd', 'unsigned': 'u'}.get(base)
        s += '\treturn (%s);\n}\n\n' % ({'struct s *': 'y', 'struct b6': 'gb', 'char *': 's'}.get(ty.strip() if ty != 'struct s *' else ty, None) or self.ex(ret or 'i', 1)) if self.p(.7) else '\t;\n}\n\n'
        return s

    def prog(self):
        s = HEAD
        if self.p(.6): s += '\n'.join(self.data() for _ in range(self.r.randrange(1, 5))) + '\n'
        return s + '\n' + ''.join(self.func(k) for k in range(self.r.randrange(1, 3)))


TOK = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\d[\w.]*|\s+|[-+<>=&|*/%^!]=?|.', re.S)
WORDS = ['int', 'long', 'char', 'struct', 'union', 'enum', 'register', 'static', 'extern', 'typedef', 'unsigned', 'short', 'float', 'double', 'void', 'auto', 'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'default', 'break',
         'continue', 'return', 'goto', 'sizeof', 'asm', 'fortran', '(', ')', '[', ']', '{', '}', ';', ',', ':', '?', '*', '&', '->', '.', '=', '==', '+', '++', '--', '!', '~', '0', '1', '-1', '1.5', '100000L', "'ab'", '"x"', 'x', 'y', 'p', 'i', 'S', 'gs', 'f0', '<<', '%',
         '=+', '=-', '&&', '||', '0x', '08', "''", 'struct s', 'long long', 'unsigned long', 'long float', 'x.a', 'y->b', 'a[2]', '*p', ': 3', ': 20', '= { 1, 2 }', '"a" "b"', '$', '@', '`', '\\', '/*', '1e5', '0777', '99999999999']


def mutate(r, text, n):
    t = TOK.findall(text)
    for _ in range(n):
        i = r.randrange(len(t)); o = r.randrange(6)
        if o == 0: del t[i]
        elif o == 1: t.insert(i, ' ' + r.choice(WORDS) + ' ')
        elif o == 2: t[i] = ' ' + r.choice(WORDS) + ' '
        elif o == 3: j = r.randrange(len(t)); t[i], t[j] = t[j], t[i]
        elif o == 4: t[i:i] = t[i:i + r.randrange(1, 8)]
        else: j = r.randrange(len(t)); t[i:i] = t[j:j + r.randrange(1, 12)]
        if not t: t = [';']
    return ''.join(t)


SAME = [['int', 'long', 'char', 'unsigned', 'short', 'float', 'double', 'unsigned char', 'unsigned long'], ['+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>'], ['==', '!=', '<', '>', '<=', '>='], ['&&', '||'],
        ['=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='], ['++', '--'], ['register', 'static', 'auto', ''], ['-', '~', '!', '*', '&', '++', '--', '(long)', '(char)', '(unsigned)', '(double)', '(UC)', '(int)', '(float)', '(short)'],
        ['i', 'j', 'k', 'l', 'm', 'u', 'v', 'c', 'h', 'd', 'e', 'f', 'n', 'gi', 'gl', 'gu', 'gc', 'gd', 'gf', 'si', 'sl', 'sc[1]', '*p', '*q', '*s', 'x.a', 'x.b', 'x.f1', 'x.f2', 'y->b', 'y->f1', 'y->c', 'x.dd', 'a[i]', 'la[j]', 'gm[i][j]', 'gs[i]', 'w.ul'],
        ['while', 'if'], ['break', 'continue']]
SMAP = {}
for _x in SAME:
    for _y in _x: SMAP.setdefault(_y, []).append(_x)
CTOK = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\d[\w.]*|\s+|<<=|>>=|<<|>>|->|\+\+|--|&&|\|\||[-+<>=&|*/%^!]=|.', re.S)


def swap(r, text, n):
    """n tokens by others of their kind, statements doubled, moved, dropped or taken from another program"""
    t = CTOK.findall(text)
    lo = next((i for i, x in enumerate(t) if x == '{' and i > 900), 0) if text.startswith('struct s') else 0
    for _ in range(n * 6):
        if n <= 0: break
        i = r.randrange(lo, len(t)); x = t[i]
        if x in SMAP: t[i] = r.choice(r.choice(SMAP[x])); n -= 1
        elif x[:1].isdigit() or x[:1] == "'": t[i] = r.choice(CONST + CONST + LCONST + DCONST); n -= 1
        elif x == ';' and r.random() < .3: t[i] = '; ' + G(r, '').asg() + ';'; n -= 1
    return ''.join(t)


def corpus(d, pat):
    return sorted(glob.glob('%s/%s/%s' % (TOP, d, pat)))


def read(f): return open(f, encoding='latin-1').read()


CPPW = ['#define ', '#undef ', '#ifdef ', '#ifndef ', '#if ', '#else\n', '#endif\n', '#include "', '#include <', '#line ', '#', 'defined(', 'A', 'B', 'F(', 'G(a,b)', ')', '(', ',', '\\\n', '\n', '"', "'", "'a'", "'\\n'", '/*', '*/', '//',
        '0x1F', '017', '12L', '&&', '||', '==', '!=', '<=', '>=', '<<', '>>', '~', '!', '-', '+', '*', '/', '%', '^', '|', '&', '?', ':', '<', '>', '__LINE__', '__FILE__', 'unix', ' ', '\t', '1', '0', '3', '$', '@', '\014', '\001', '\r']


def cppexpr(r, d=0):
    if d > 3 or r.random() < .25: return r.choice(['0', '1', '2', '-1', '10', '0x1f', '077', "'a'", 'A', 'B', 'defined(A)', 'defined B', '!defined(C)', 'UNDEF', "'\\n'", "'\\033'", '100000'])
    o = r.random()
    if o < .1: return '%s%s' % (r.choice('-!~'), cppexpr(r, d + 1))
    if o < .2: return '(%s ? %s : %s)' % tuple(cppexpr(r, d + 1) for _ in range(3))
    x = '%s %s %s' % (cppexpr(r, d + 1), r.choice(['+', '-', '*', '/', '%', '<<', '>>', '&', '|', '^', '&&', '||', '==', '!=', '<', '>', '<=', '>=', ',']), cppexpr(r, d + 1))
    return '(%s)' % x if r.random() < .7 else x


def cpptext(r):
    fs = corpus('cpp', '*.c')
    if fs and r.random() < .6:
        t = read(r.choice(fs))[:6000]
        t = re.findall(r'[A-Za-z_]\w*|\s|.', t, re.S)
        for _ in range(r.choice([1, 2, 4, 10])):
            i = r.randrange(len(t)); o = r.randrange(4)
            if o == 0: del t[i:i + r.randrange(1, 5)]
            elif o == 1: t.insert(i, r.choice(CPPW))
            elif o == 2: t[i] = r.choice(CPPW)
            else: j = r.randrange(len(t)); t[i:i] = t[j:j + r.randrange(1, 20)]
            if not t: t = ['#']
        return ''.join(t)
    L = ['#define A 1', '#define B (A+1)', '#define F(x,y) x+y "x" y']
    for _ in range(r.randrange(3, 15)):
        L.append(r.choice([lambda: '#if %s\nyes\n#else\nno\n#endif' % cppexpr(r), lambda: '#if %s\nyes%s' % (cppexpr(r), r.choice(['', '\n#endif'])), lambda: 'F(%s, F(1,A)) B' % cppexpr(r), lambda: ''.join(r.choice(CPPW) for _ in range(r.randrange(1, 12)))])())
    return '\n'.join(L) + r.choice(['\n', ''])


def kind(p, t):
    if p in ('as', 'plzsys', 'plzcg'): return 's' if p == 'as' else 'p'
    return 'ir' if t[:2] in ('0 ', '1 ', '0\n', '1\n') and '@S\n' in t else 's' if p == 'cas' or p == 'popt' and not t.startswith('struct s') and '{\n' not in t else 'c'


# the operators of the intermediate code by the number of their operands (mip/common.2.5)
IRB = [6, 7, 8, 9, 11, 12, 14, 15, 16, 17, 18, 19, 21, 22, 23, 24, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89]
IRT = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 34, 35, 36, 38, 40, 44, 45, 46, 47, 98, 2, 4, 5, 12, 14, 15]


def irtree(r):
    """whole statements as intermediate code, put into a kept program: constants on both sides, conversions of conversions, which cparse folds before"""
    t = read(r.choice(corpus('codgen', '*.ir')) if r.random() < .15 else os.path.dirname(os.path.abspath(__file__)) + '/base/b%d.ir' % r.randrange(2)); a, rest = t.split('@D\n', 1); L = a.split('\n')
    # one function: its names only
    B = [i for i, x in enumerate(L) if x[:1] == '{' or x[2:3] == '{' and i == 1 or '{' in x[:8]] + [len(L)]
    n = r.randrange(len(B) - 1) if len(B) > 1 else 0; lo, hi = (B[n], B[n + 1]) if len(B) > 1 else (0, len(L))
    names = {}
    for x in L[lo:hi]:
        w = x.split('\t')
        if w[0] == '2' and len(w) == 5: names.setdefault(w[3], []).append(x)
    C, S, I, G, D, F, UC, US, U, UL = '2', '3', '4', '5', '7', '6', '14', '15', '16', '17'
    INTS = [C, I, I, G, G, UC, U, U, UL]
    con = lambda: r.choice(['0', '1', '2', '4', '8', '16', '256', '32768', '65536', '-1', '3', '5', '7', '10', '17', '100', '255', '-3', '1073741824', '32767'])

    Q = r.choice([0, 1, 1, 2, 3])

    def e(ty, q):
        p = r.random()
        if q > Q or p < .3:
            if ty in names and r.random() < .55: return [r.choice(names[ty])]
            if ty in (D, F): return ['110\t0\t%s\t' % ty] + e(r.choice([I, G]), q + 1) if q < 6 else ['110\t0\t%s\t' % ty, '4\t1\t0\t4\t']
            return ['4\t%s\t0\t%s\t' % (con(), ty)]
        if p < .5: return ['110\t0\t%s\t' % ty] + e(r.choice(INTS + ([D, F] if r.random() < .3 else [])), q + 1)
        if ty in (D, F): return ['%s\t%s\t' % (r.choice(['6', '8', '11', '60']), ty)][:1] + e(ty, q + 1) + e(ty, q + 1) if r.random() < .8 else ['10\t0\t%s\t' % ty] + e(ty, q + 1)
        if p < .57: return ['%s\t0\t%s\t' % (r.choice(['10', '77']), ty)] + e(ty, q + 1)
        if p < .64: return ['%d\t%s\t' % (r.randrange(80, 90), I)] + (lambda z: e(z, q + 1) + e(z, q + 1))(r.choice(INTS))
        if p < .72: return ['%s\t%s\t' % (r.choice(['64', '66']), ty)] + e(ty, q + 1) + e(I, q + 1)
        if p < .76:
            x = e(ty, q + 1); return ['%s\t%s\t' % (r.choice(['6', '8', '14', '17', '19', '60', '62']), ty)] + x + x
        return ['%s\t%s\t' % (r.choice(['6', '6', '8', '8', '11', '14', '17', '19', '60', '62']), ty)] + e(ty, q + 1) + e(ty, q + 1)
    d = [k for k in range(lo, hi) if L[k].startswith('.')]; ls = [t for t in names if t in INTS + [D, F]]
    if not d or not ls: return t
    for k in sorted((r.choice(d) for _ in range(r.randrange(1, 5))), reverse=True):
        ty = r.choice(ls); op = r.choice(['58', '58', '58', '7', '9', '12', '15', '18', '20', '61', '63', '65', '67'] if ty not in (D, F) else ['58', '7', '9'])
        L[k:k] = ['.1\t', '%s\t%s\t' % (op, ty), r.choice(names[ty])] + e(I if op in ('65', '67') else ty, 0)
    return '\n'.join(L) + '@D\n' + rest


def irmut(r):
    if r.random() < .5: return irtree(r)
    fs = corpus('codgen', '*.ir')
    t = read(r.choice(fs)); a, rest = t.split('@D\n', 1); L = a.split('\n')
    pool = read(r.choice(fs)).split('@D\n')[0].split('\n')[1:]
    cand = [i for i, x in enumerate(L) if i and '\t' in x and x[:1].isdigit()]
    for _ in range(r.choice([1, 1, 2, 4, 8])):
        if not cand: break
        i = r.choice(cand); w = L[i].split('\t'); o = r.randrange(7)
        if o == 0 and len(w) > 1:	# the type
            w[-2 if w[-1] == '' else -1] = str(r.choice(IRT))
        elif o == 1 and len(w) > 3: w[1] = r.choice(['0', '1', '2', '-1', '3', '4', '7', '8', '16', '100', '255', '256', '32767', '-32768', '65535', '65536', '-65536', '16777216', w[1]])
        elif o == 2 and w[0] == '2': w = ['4', r.choice(['0', '1', '2', '5', '16', '255', '-3', '65536']), '0', r.choice(['4', '5', '12', '14', '2']), '']
        elif o == 3 and len(w) == 3:	# another operator of a line of the same form
            q = [x for x in pool if x.count('\t') == 2 and x[:1].isdigit()]
            if q: w[0] = r.choice(q).split('\t')[0]
        elif o == 4 and len(w) == 3: w[0] = str(int(w[0]) ^ 1)
        elif o == 5:
            q = [x for x in pool if x.count('\t') == L[i].count('\t') and x[:1].isdigit()]
            if q: w = r.choice(q).split('\t')
        elif o == 6 and len(w) > 3 and w[0] == '94': w[2] = str(r.randrange(16))
        L[i] = '\t'.join(w)
    if r.random() < .2:	# a whole expression of the other program
        e = [k for k, x in enumerate(pool) if x.startswith('.')]
        d = [k for k, x in enumerate(L) if x.startswith('.')]
        if e and d:
            k = r.choice(e); m = k + 1
            while m < len(pool) and pool[m][:1].isdigit(): m += 1
            j = r.choice(d); L[j:j] = pool[k:m]
    h = L[0].split()
    if r.random() < .3: L[0] = h[0] + r.choice(['', ' -R', ' -F', ' -l', ' -O', ' -R -F'])
    return '\n'.join(L) + '@D\n' + rest


SZ = [1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 16, 20, 34, 300]


def structs(r):
    """what codgen does with structures of every size, fields, long products under many busy registers, char registers"""
    k = r.sample(SZ, 3)
    t = ''.join('struct z%d { %s; };\nextern struct z%d a%d, *p%d, q%d[4], f%d();\n' % (n, 'char c[%d]' % n if n % 2 or r.random() < .3 else 'int i[%d]' % (n // 2) if r.random() < .6 or n < 4 else 'long l[%d]; %s' % (n // 4, 'int x' if n % 4 else 'long y' if 0 else ''), n, n, n, n, n) for n in k).replace('; ;', ';')
    w = [r.randrange(1, 17) for _ in range(6)]
    t += 'struct bf { ' + ' '.join('%s b%d : %d;' % (r.choice(['int', 'unsigned']), i, x) for i, x in enumerate(w)) + ' char bc; long bl; } g1, *g2, g3[3];\n'
    t += 'extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();\n'
    for fn in range(r.randrange(1, 4)):
        n = r.choice(k); nr = r.randrange(0, 8)
        ret = r.choice(['', 'struct z%d ' % n, 'struct z%d *' % n, 'double ', 'float ', 'long ', 'char ', 'unsigned long '])
        P = [('x', 'struct z%d x;' % n), ('y', 'register struct z%d *y;' % n), ('i', 'register int i;'), ('c', 'register char c;'), ('l', 'register long l;'), ('d', 'register double d;'), ('f', 'float f;'), ('u', 'unsigned long u;'), ('b', 'struct bf b;'), ('h', 'register unsigned char h;')]
        r.shuffle(P); m = r.randrange(len(P))
        t += '\n%sh%d(%s)\n%s\n{\n\t%s\n\t%s\n\tstruct z%d m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];\n' % (ret, fn, ', '.join(a for a, _ in P[:m]), ' '.join(b for _, b in P[:m]), ' '.join(b for _, b in P[m:]), ' '.join('register %s v%d;' % (r.choice(['int', 'long', 'char', 'char *', 'unsigned', 'int', 'unsigned char', 'long *', 'double', 'float']), i) for i in range(nr)), n)
        IV = ['e1', 'i', 'j', '*ep', 'a[i]', 'ea[j]', 'c', 'h', 'uc1', 'u1', 'g1.b%d' % r.randrange(6), 'g2->b%d' % r.randrange(6), 'bb.b%d' % r.randrange(6), 'g3[i].b%d' % r.randrange(6), 's[i]', 'cp[j]', '3', '0', '17', '-1', '256', 'fi(i, l)', 'fc()', '(int)l', '(char)i', '(int)d1', 'i++', '*cp++', '--j'] + ['a[%d]' % x for x in range(3)]
        LV = ['l1', 'l', 'k', '*lp', 'la[i]', 'la[2]', 'u', 'ul1', 'ul2', 'g1.bl', 'g2->bl', 'fl(l, i)', 'ful(u)', '(long)i', '(unsigned long)u1', '100000L', '3L', '10L', '-1L', '*lp++', '(long)d', '65536L', '(long)c', '8L']
        DV = ['d1', 'd', 'e', '*dp', 'da[i]', 'f', 'ff1', 'fa[j]', 'fd(d, f)', '(double)i', '(double)l', '1.5', '0.0', '-d2', '(float)d1', '(double)u', '(double)uc1']
        I = lambda q=0: r.choice(IV) if q > 3 or r.random() < .35 else r.choice(['(%s %s %s)' % (I(q + 1), r.choice(['+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>', '==', '<', '&&', '>=']), I(q + 1)), '(%s %s %s)' % (Lg(q + 1), r.choice(['<', '==', '!=', '>=', '>', '<=']), Lg(q + 1)), '(%s %s %s)' % (D(q + 1), r.choice(['<', '==', '!=', '>=', '>', '<=']), D(q + 1)), '(-%s)' % I(q + 1), '(~%s)' % I(q + 1), '(int)%s' % Lg(q + 1), '(%s ? %s : %s)' % (I(q + 1), I(q + 1), I(q + 1))])
        Lg = lambda q=0: r.choice(LV) if q > 3 or r.random() < .3 else r.choice(['(%s %s %s)' % (Lg(q + 1), r.choice(['+', '-', '*', '/', '%', '*', '/', '&', '|', '^']), r.choice([Lg, Lg, I])(q + 1)), '(%s %s %s)' % (Lg(q + 1), r.choice(['<<', '>>']), r.choice(['1', '16', '8', 'i', '31', 'j', '-1'])), '(-%s)' % Lg(q + 1), '(~%s)' % Lg(q + 1), '(%s ? %s : %s)' % (I(q + 1), Lg(q + 1), Lg(q + 1))])
        D = lambda q=0: r.choice(DV) if q > 3 or r.random() < .35 else r.choice(['(%s %s %s)' % (r.choice([D, D, I, Lg])(q + 1), r.choice(['+', '-', '*', '/']), D(q + 1)), '(-%s)' % D(q + 1), '(%s ? %s : %s)' % (I(q + 1), D(q + 1), D(q + 1))])
        SV = lambda: r.choice(['a%d' % n, '*p%d' % n, 'q%d[i]' % n, 'q%d[2]' % n, 'm', 'x', '*y', 'y[1]', 'y[i]', 'f%d(%s)' % (n, I(2)), '*p%d++' % n, 'q%d[%s]' % (n, I(2)), '(i ? m : a%d)' % n, '(*y = m)'])
        SL = lambda: r.choice(['a%d' % n, '*p%d' % n, 'q%d[i]' % n, 'm', 'x', '*y', 'y[1]', '*y++', 'q%d[%s]' % (n, I(2)), '*--p%d' % n])
        A = lambda: r.choice([I, Lg, D, SV, lambda: r.choice(['m', 'x', 'a%d' % n, 'g1', '*g2', 'bb', 'ep', 's', '&m', '"abc"'])])(2) if 0 else r.choice([I(2), Lg(2), D(2), SV(), r.choice(['m', 'x', 'g1', '*g2', 'bb', 'ep', 's', '&m', '"abc"'])])
        IL = ['i', 'j', 'e1', '*ep', 'a[i]', 'c', 'h', 'uc1', 'c1', 's[j]', 'u1'] + ['%s.b%d' % (r.choice(['g1', 'bb', 'g3[i]', '(*g2)', 'g3[1]']), z) for z in range(6)]
        for _ in range(r.randrange(2, 9)):
            o = r.randrange(12); op = r.choice(['=', '=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='])
            if o < 3: x = '%s = %s' % (SL(), SV())
            elif o == 3: x = '%s(%s)' % (r.choice(['fi', 'fl', 'f%d' % n, '(*pf)', 'fd']), ', '.join(A() for _ in range(r.randrange(1, 6))))
            elif o < 6: x = '%s %s %s' % (r.choice(IL), op, r.choice([I, I, Lg, D] if op in ('=', '+=', '-=', '*=', '/=') else [I, I, Lg] if op[0] not in '<>' else [I])())
            elif o < 9: x = '%s %s %s' % (r.choice(['l', 'l1', 'k', '*lp', 'la[i]', 'u', 'ul1', 'g2->bl', '*lp++']), op, r.choice([Lg, Lg, I])())
            elif o == 9: x = '%s %s %s' % (r.choice(['d', 'd1', 'e', 'f', 'ff1', '*dp', 'fa[i]', 'da[2]']), r.choice(['=', '+=', '*=', '-=', '/=']), r.choice([D, D, I, Lg])())
            elif o == 10: x = 'if (%s) %s%s' % (r.choice([I, Lg, D])(), r.choice(IL), r.choice([' = 0', '++', '--', ' = 1']))
            else: x = 'while (%s) { %s = %s; if (%s) break; }' % (r.choice([I, Lg])(), r.choice(IL), I(), r.choice([I, Lg, D])())
            t += '\t%s;\n' % x
        t += {'': '', 'd': '\treturn(%s);\n' % D(), 'f': '\treturn(%s);\n' % D(), 'l': '\treturn(%s);\n' % Lg(), 'c': '\treturn(%s);\n' % I(), 'u': '\treturn(%s);\n' % Lg(), 's': '\treturn(%s);\n' % ('y' if '*' in ret else SV())}[ret[:1]] + '}\n'
    return t


def program(p, seed):
    t = program0(p, seed)
    return t if p != 'cas' or t is None or t.endswith('\n') else t + '\n'	# without it cas may never end (issue #62)


def program0(p, seed):
    r = random.Random(seed)
    if p in ('as', 'plzsys', 'plzcg'):
        import genplz
        return genplz.program(p, r, corpus(p, '*.s' if p == 'as' else '*.p'), read)
    if p == 'codgen' and r.random() < .45: return structs(r)
    if p == 'codgen' and r.random() < .7 and corpus('codgen', '*.ir'): return irmut(r)
    if p == 'cpp': return cpptext(r)
    if p == 'cas' or p == 'popt' and r.random() < .85:
        return asm(p, r)
    if p in ('codgen', 'gopt', 'popt') and r.random() < .6:
        fs = corpus(p, '*.c')
        if fs: return swap(r, read(r.choice(fs)), r.choice([1, 2, 3, 6, 12]))
    g = G(r, 'loop' if p == 'gopt' else r.choice(['', 'loop']))
    t = g.prog()
    if p == 'cparse' and r.random() < .8:
        if r.random() < .5:
            fs = corpus('cparse', '*.c')
            if fs: t = read(r.choice(fs))
        if len(t) > 3000 and r.random() < .7:	# a short one: the head and one function
            t = HEAD + '\n'.join(g.data() for _ in range(3)) + '\nf(i) int i; { struct s x, *y; int a[3]; register j; ' + g.asg() + '; ' + g.st(1) + '}\n'
        t = mutate(r, t, r.choice([1, 1, 2, 4]))
    return t


def poptasm(r):
    """functions as codgen writes them, out of a few registers, so that they meet"""
    seg = r.random() < .4
    W = r.choice([r.sample(range(2, 14), 3) + [2, 4], [2, 3], [4, 5, 4], [2, 3, 4, 5], [r.choice([2, 4, 6, 8, 10])], [0, 1, 2, 3], [8, 9, 10]])
    rw = lambda: 'r%d' % r.choice(W)
    rl = lambda: 'rr%d' % (r.choice(W) & ~1)
    rb = lambda: '%s%d' % (r.choice(['rh', 'rl']), r.choice([x & 7 for x in W]))
    rq = lambda: 'rq%d' % r.choice([0, 4, 8])
    base = lambda: '@%s' % (rl() if seg else rw())
    N = ['_x', '_y', '_x+2', '~L%d(fp)' % r.randrange(3, 9), '~L3(fp)', '~L4+2(fp)', '4(%s)' % (rl() if seg else rw()), '_a(%s)' % rw(), '%s(#4)' % rw(), 'fp(#~L5)', '_x', 'L9+2']
    mem = lambda: r.choice([r.choice(N), r.choice(N), base()])
    imm = lambda: '#' + r.choice(['0', '1', '2', '4', '15', '16', '17', '255', '-1', '256', '32767', '8', '-4', '_x', '65535'])
    lab = list(range(12, 12 + r.randrange(3, 8))); CC = ['eq', 'ne', 'le', 'ge', 'lt', 'gt', 'ult', 'ugt', 'ule', 'uge', 'feq', 'fneu', 'flt', 'fle', 'fgt', 'fge']
    L = lambda: 'L%d' % r.choice(lab)

    def ins():
        o = r.randrange(40); z = r.choice(['', '', '', 'b', 'l', 'l']); R = {'': rw, 'b': rb, 'l': rl}[z]
        src = lambda: r.choice([R, R, mem, mem, imm])()
        if o < 8: return 'ld%s\t%s,%s' % (z, R(), src())
        if o < 12: return 'ld%s\t%s,%s' % (z, mem(), r.choice([R, R, imm])())
        if o < 14: return '%s%s\t%s,%s' % (r.choice(['add', 'sub', 'cp', 'add']), z, R(), src())
        if o == 14: return 'cp%s\t%s,%s' % (z, mem(), imm())
        if o == 15: return '%s%s\t%s,%s' % (r.choice(['and', 'or', 'xor']), z.replace('l', ''), {'l': rw}.get(z, R)(), r.choice([rw, mem, imm])())
        if o == 16: return '%s%s\t%s,#%d' % (r.choice(['inc', 'dec']), z.replace('l', ''), r.choice([{'l': rw}.get(z, R), mem])(), r.choice([1, 2, 4, 16]))
        if o == 17: return '%s%s\t%s' % (r.choice(['clr', 'com', 'neg', 'test']), z, r.choice([R, mem])())
        if o == 18: return 'clr%s\t%s' % (z, r.choice([R, mem])())
        if o == 19: return '%s%s\t%s,#%d' % (r.choice(['sra', 'sla', 'srl', 'sll']), z, R(), r.choice([1, 2, 8, 15, 16]))
        if o == 20: return '%s%s\t%s,%s' % (r.choice(['sda', 'sdl']), z, R(), rw())
        if o == 21: return 'exts%s\t%s' % (r.choice([('', rl), ('b', rw), ('l', rq)])[0], r.choice([rl, rw, rq])())
        if o == 22: return r.choice(['extsl\t' + rq(), 'exts\t' + rl(), 'extsb\t' + rw()])
        if o == 23: return r.choice(['mult\t%s,%s' % (rl(), r.choice([rw, mem, imm])()), 'multl\t%s,%s' % (rq(), r.choice([rl, mem])()), 'div\t%s,%s' % (rl(), r.choice([rw, mem, imm])()), 'divl\t%s,%s' % (rq(), rl())])
        if o == 24: return '%s%s\t%s,%s' % (r.choice(['bit', 'set', 'res']), z.replace('l', ''), r.choice([{'l': rw}.get(z, R), mem])(), r.choice(['#0', '#7', '#15', rw()]))
        if o < 27: return 'push%s\t@sp,%s' % (z.replace('b', ''), r.choice([rl if z == 'l' else rw, mem, imm])())
        if o == 27: return 'pop%s\t%s,@sp' % (z.replace('b', ''), r.choice([rl if z == 'l' else rw, mem])())
        if o < 30: return r.choice(['call\t_f', 'call\t' + base(), 'callr\t_f', 'inc\tsp,#%d' % r.choice([2, 4, 16]), 'call\t_g'])
        if o == 30: return 'lda\t%s,%s' % (rl() if seg else rw(), r.choice(N))
        if o == 31: return 'ldk\t%s,#%d' % (rw(), r.randrange(16))
        if o == 32: return 'ldm\t%s,%s,#%d' % (r.choice([rw, mem])(), r.choice([rw, mem])(), r.choice([1, 2, 6]))
        if o == 33: return '%s%s\t%s,#%d' % (r.choice(['rl', 'rr']), z.replace('l', ''), {'l': rw}.get(z, R)(), r.choice([1, 2]))
        if o == 34: return r.choice(['tcc\tne,%s' % rw(), 'ret', 'ret\teq', 'ex\t%s,%s' % (rw(), rw()), 'djnz\t%s,%s' % (rw(), L()), 'nop', 'jp\t' + base(), 'ldir\t@r4,@r6,r2', '.word\t5', 'ldctlb rh0,flags', '/*~~a=r6:*/', '/* 060 */', 'ldl\trr0,#0'])
        if o == 35: return 'cp%s\t%s,%s\n\tjpr\t%s,%s' % (z, R(), src(), r.choice(CC), L())
        if o == 36: return 'dec\t%s,#1\n\tjpr\t%s,%s' % (rw(), r.choice(['ne', 'eq', 'ge']), L())
        if o == 37: return 'jpr\t%s,%s' % (r.choice(CC), L())
        if o == 38 and r.random() < .5: return 'jpr\t%s' % L()
        z = r.choice(['', 'l', 'b']); R = {'': rw, 'b': rb, 'l': rl}[z]; x = R(); y = R(); b = base()
        lz = z.replace('b', '')
        P = [['ld%s\t%s,%s' % (z, x, r.choice([mem, imm, base, R])()), 'push%s\t@sp,%s' % (lz, x)], ['lda\t%s,%s' % (x, r.choice(N)), 'push%s\t@sp,%s' % (lz, x)], ['ld%s\t%s,%s' % (z, x, b), 'inc%s\t%s,#%d' % ('', b[1:], {'': 2, 'l': 4, 'b': 1}[z])],
             ['pop%s\t%s,@sp' % (lz, x), 'push%s\t@sp,%s' % (lz, x)], ['push%s\t@sp,%s' % (lz, x), 'pop%s\t%s,@sp' % (lz, y)], ['ld%s\t%s,%s' % (z, x, mem()), '%s%s\t%s,%s' % (r.choice(['add', 'sub', 'cp', 'and', 'or', 'xor', 'ld']), z, y, x)],
             ['clr%s\t%s' % (z, x), 'ld%s\t%s,%s' % (z, mem(), x)], ['ld%s\t%s,#0' % (z, x), 'cp%s\t%s,%s' % (z, y, x), 'jpr\t%s,%s' % (r.choice(CC), L())], ['ld%s\t%s,%s' % (z, x, y), 'ld%s\t%s,%s' % (z, y, x)], ['ld%s\t%s,%s' % (z, x, r.choice(N)), 'inc%s\t%s,#1' % (lz, x), 'ld%s\t%s,%s' % (z, r.choice(N), x)],
             ['and%s\t%s,%s' % (lz, x, imm()), 'jpr\t%s,%s' % (r.choice(['eq', 'ne']), L())], ['ld%s\t%s,%s' % (z, x, mem()), 'exts%s\t%s' % (z, r.choice([rl, rq, rw])())], ['exts\t' + rl(), 'div\t%s,%s' % (rl(), rw())], ['test%s\t%s' % (z, x), 'jpr\t%s,%s' % (r.choice(CC), L())], ['ld%s\t%s,%s' % (z, x, y), 'test%s\t%s' % (z, y)],
             ['add%s\t%s,#-1' % (z, x), 'sub%s\t%s,#%s' % (z, y, r.choice(['-1', '1', '2', '16', '17']))], ['ld%s\t%s,%s' % (z, b, imm()), 'ld%s\t%s,%s' % (z, x, b)], ['mult\t%s,%s' % (rl(), imm()), 'ld\t%s,%s' % (rw(), rw())], ['ldl\t%s,%s' % (rl(), rl()), 'ld\t%s,%s' % (rw(), rw())]]
        return '\n\t'.join(r.choice(P) + [ins() for _ in range(r.randrange(3))])
    out = ['\tsp\t:= %s;' % ('rr14' if seg else 'r15'), '\t.code', '_f1::', '\t{', '', '\tjpr\tL10000', 'L10001:']
    B = []
    for l in lab:
        B.append(['L%d:' % l] + ['\t' + ins() for _ in range(r.randrange(0, 8))])
    if r.random() < .5:	# the same end twice: comjump, xjump
        i, j = r.randrange(len(B)), r.randrange(len(B)); t = L(); k = B[i][-r.randrange(1, 4):]
        k = [x for x in k if not x.startswith('L')]
        B[i] = B[i][:1] + B[i][1:][:-len(k) or None] + k + ['\tjpr\t' + t]; B[j] = B[j] + k + ['\tjpr\t' + t]
    if r.random() < .3:	# a switch
        n = r.randrange(3, 7); w = '.long' if seg else '.addr'
        B.insert(1, ['\tcp\tr2,#%d' % n, '\tjpr\tugt,%s' % L(), '\tadd\tr2,r2', '\tld\tr2,L90(r2)', '\tjp\t@r2', 'L90:'] + ['\t%s\t%s' % (r.choice([w, '.word', '.addr']), L()) for _ in range(n)])
    for b in B:
        if r.random() < .3: b.insert(r.randrange(len(b) + 1), '/*~~a=r6:*/')
    out += [x for b in B for x in b] + ['L10002:', '\tinc\tfp,#~L2', '\tret', 'L10000:', '\tdec\tfp,#~L2', '\tjpr\tL10001', '', '\t~L1 := 0', '', '\t}\t/* _f1 */', '']
    return '\n'.join(out)


def asm(p, r):
    if p == 'popt' and r.random() < .7: return poptasm(r)
    fs = corpus(p, '*.s')
    if not fs: return '\t.psec\n'
    L = read(r.choice(fs)).split('\n')
    if p == 'cas' and r.random() < .5: return casasm(r)
    if len(L) > 400:
        i = r.randrange(len(L) - 300); L = L[:8] + L[i:i + 300]
    M = read(r.choice(fs)).split('\n')
    for _ in range(r.choice([1, 2, 5, 15])):
        i = r.randrange(len(L)); o = r.randrange(7)
        if o == 0: del L[i]
        elif o == 1: j = r.randrange(len(M)); L[i:i] = M[j:j + r.randrange(1, 6)]
        elif o == 2: L[i:i] = [L[i]]
        elif o == 3: j = r.randrange(len(L)); L[i], L[j] = L[j], L[i]
        elif o == 4: L[i] = re.sub(r'\b(r[hlrq]?)(\d+)\b', lambda m: r.choice(['r', 'rr', 'rh', 'rl', 'rq']) + str(r.choice([0, 1, 2, 3, 4, 6, 7, 8, 10, 14])), L[i])
        elif o == 5: L[i] = re.sub(r'\d+', lambda m: r.choice(['0', '1', '2', '4', '8', '16', '256', '-1', '65535', m.group(0)]), L[i])
        else:
            w = [x.split('\t') for x in M if x.startswith('\t') and x.count('\t') > 1]
            if w and L[i].startswith('\t'):
                a = L[i].split('\t'); b = r.choice(w)
                k = r.choice([1, 2]);
                if len(a) > k and len(b) > k: a[k] = b[k]
                L[i] = '\t'.join(a)
        if not L: L = ['\tnop']
    return '\n'.join(L) + '\n'


OPS = """adc adcb add addb addl and andb bit bitb call callr clr clrb com comb comflg cp cpb cpd cpdb cpdr cpdrb cpi cpib cpir cpirb cpl cpsd cpsdb cpsdr cpsdrb cpsi cpsib cpsir cpsirb dab dbjnz dec decb di div divl djnz ei ex exb
exts extsb extsl halt in inb inc incb ind indb inib inibr iret jp jr ld lda ldar ldb ldctl ldctlb ldd lddb lddr lddrb ldi ldib ldir ldirb ldk ldl ldm ldps ldr ldrb ldrl mbit mreq mres mset mult multl neg negb nop or orb otdr otir out outb
outd outi pop popl push pushl res resb resflg ret rl rlb rlc rlcb rldb rr rrb rrc rrcb rrdb sbc sbcb sc sda sdab sdal sdl sdlb sdll set setb setflg sin sinb sla slab slal sll sllb slll sout soutb sra srab sral srl srlb srll sub subb
subl tcc tccb test testb testl trdb trdrb trib trirb trtdb trtdrb trtib trtirb tset tsetb xor xorb jpr calr fadd fsub fmul fdiv fld fldd fcp fcpz fabs fneg fsqr fint ldiv lmul""".split()
DIRS = ['.byte', '.word', '.long', '.quad', '.extend', '.even', '.odd', '.align', '.block', '.blkb', '.comm', '.csec', '.psec', '.code', '.data', '.bss', '.seg', '.nonseg', '.globl', '.global', '.extern', '.float', '.double', '.org', '.list',
        '.nolist', '.input', '.ascii', '.asciz', '.string', '.set', '.equ', '.stabs', '.stabn', '.stabd', '.line', '.file', '.title', '.page', '.end', '.dsect', '.asect', '.tsec', '.x']


def cexp(r, d=0):
    if d > 2 or r.random() < .4: return r.choice(['1', '0', '-1', '%ff', '0xff', '017', '%8000', 'L1', 'L2', 'ext', 'ext+2', '.', "'a'", "'\\n'", '65536', '1.5', '^F1.5', '4', '16', '3', '-3', 'abs1', 'L2-L1', '~ext', '1f', '1b', '%(2)101', '^S L1', '^Bext', '100000', 'loc', '"ab"'])
    if r.random() < .25: return '%s%s' % (r.choice(['-', '~', '^B', '^S', '^O', '^C', '^P', '+', '!']), cexp(r, d + 1))
    x = '%s%s%s' % (cexp(r, d + 1), r.choice(['+', '-', '*', '/', '%', '<<', '>>', '&', '|', '^', ' ^X ', '^<', '^>', ' and ', ' mod ']), cexp(r, d + 1))
    return r.choice(['(%s)', '%s', '[%s]', '{%s}']) % x


def coperand(r):
    R = lambda: r.choice(['r%d', 'r%d', 'rr%d', 'rh%d', 'rl%d', 'rq%d', 'fr%d', 'f%d']) % r.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 15, 16])
    return r.choice([R, R, lambda: '#' + cexp(r), lambda: '@' + R(), lambda: cexp(r), lambda: '%s(%s)' % (cexp(r), R()), lambda: '%s(#%s)' % (R(), cexp(r)), lambda: '%s(%s)' % (R(), R()), lambda: r.choice(['eq', 'ne', 'z', 'nz', 'c', 'nc', 'gt', 'lt', 'ge', 'le', 'ugt', 'ult', 'mi', 'pl', 'pe', 'po', 'ov']),
                     lambda: r.choice(['fcw', 'refresh', 'psap', 'psapoff', 'psapseg', 'nsp', 'nspoff', 'nspseg', 'flags', 'vi', 'nvi', 'sp', 'pc']), lambda: '|%s|' % cexp(r), lambda: '<<%s>>%s' % (cexp(r), cexp(r)), lambda: '@%s(%s)' % (cexp(r), R())])()


def casasm(r):
    L = [r.choice(['.seg', '.nonseg', '', '']), r.choice(['.code', '.data', '.psec', '.bss', 'x1 .csec', '']), 'abs1 := 5', '\t.globl ext, g1', '\t.extern ext2', 'L1:']
    fs = corpus('cas', 'op*.s') + corpus('cas', 'jpr*.s') + corpus('cas', 'expr*.s'); M = read(r.choice(fs)).split('\n') if fs else ['\tnop']
    for k in range(r.choice([1, 1, 3, 8, 20])):
        o = r.randrange(12)
        if o < 3: L.append('\t%s\t%s' % (r.choice(OPS), ','.join(coperand(r) for _ in range(r.choice([0, 1, 2, 2, 2, 3, 4])))))
        elif o < 6: L.append('\t%s\t%s' % (r.choice(DIRS), ','.join(r.choice([cexp, cexp, coperand])(r) if _ else cexp(r) for _ in range(r.choice([0, 1, 1, 2, 4])))))
        elif o == 6: L.append('%s %s %s' % (r.choice(['a1', 'L1', 'ext', 'b2']), r.choice([':=', '=', '==', ':=']), cexp(r)))
        elif o == 7: L.append('%s:%s' % (r.choice(['L2', 'g1', '1', '2', 'loc', '~x', 'L1', '~~y']), r.choice(['', ':', '\tnop'])))
        elif o == 8: L.append(r.choice(['{', '}', '/* c', '*/', '// c', '\t.if %s' % cexp(r), '!', '\t.word 1;.word 2', '"abc', "'", '\\', '#1', '\t.byte "a%0Ab\\n\\033\\x"', '\t.byte (3)%s' % cexp(r), '\t.word (4)', 'x2 .psec', '~f { ', '\t.long %s:%s' % (cexp(r), cexp(r)), '\t.byte %s:4,1:4' % cexp(r)]))
        elif o == 9: L.extend(['\t' + r.choice(['jpr', 'callr', 'jr', 'jp', 'djnz\tr1,', 'calr', 'ldr\tr1,', 'jpr\teq,', 'jpr\tnz,']) + '\t' + r.choice(['L2', 'L1', 'loc', 'ext', '1f', '1b', '.', 'L2+2']), r.choice(['', '\t.block\t%s' % r.choice(['100', '250', '3000', '40000']), 'L2:', 'loc:', '1:'])])
        else: L.append(r.choice(M))
    return '\n'.join(L) + r.choice(['\n', '\n', '\nL2:\n', ''])
