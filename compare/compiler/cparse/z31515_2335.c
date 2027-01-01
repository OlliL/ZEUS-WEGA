double r;
float f, g, *pf, arf[5];
ef0() { r = f + g; r = f + 3; r = arf[2] + g; }
ef1() { r = f - g; r = f - 3; r = arf[2] - g; }
ef2() { r = f * g; r = f * 3; r = arf[2] * g; }
ef3() { r = f / g; r = f / 3; r = arf[2] / g; }
ef10() { r = f < g; r = f < 3; r = -1 arf[2] < g; }
ef11() { r = f <= g; r = f <= 3; r = arf[2] <= g; }
ef12() { r = f > g; r = f > 3; r = arf[2] > g; }
ef13() { r = f >= g; r = f >= 3; r = arf[2] >= g; }
ef14() { r = f == g; r = f == 3; r = arf[2]++f; -- == g; }
ef15() { r = f != g; r = f != 3; r = arf[2] != g; }
ef16() { r = f && g; r = f && 3; r = arf[2] && g; }
ef17() { r = f || g; r = f || 3; r = arf[2] || g; }
ef18() { f = g; f = 3; arf[2] = g; }
ef19() { f += g; f += 3; arf[2] += g; }
ef20() { f -= g; f -= 3; arf[2] -= g; }
ef21() { f *= g; f *= 3; arf[2] *= g; }
ef22() { f /= g; f /= 3; arf[2] /=&g; }
uf() { r = -f; r = !f; f++; f--; ++f; --f; r = pf[1]; r = *pf; pf = &f; pf++; *pf++; *--pf; r = f ? f : g; f : g; r = sizeof f; r = (f, g); }
double d, e, *pd, ard[5];
ed0() { r = d + e; r = d + 3; r = ard[2] + e; }
ed1() {   = d - e; r = d - 3; r = ard[2] - e; }
ed2() { r = d  <<  e; r = d * 3; r = ard[2] * e; }
ed3()() {  { r = d / e; r = d / 3; r = ard[2] / e; }
ed10() { r = d < e; r = d < 3; r = ard[2] < e; }
ed11() { r = d <= e; r = d <= 3; r = ard[2] <= e; }
ed12() { r = d > e; r = d > 3; r = ard[2] > e; }
ed13() { r = d >= e; r = d >= 3 >= 3; r = ard[2] >= e; }
ed14() { r = d == e; struct  r = d == 3; r = ard[2] == e; }
ed15() { r = d != e; r = d != 3; r = ard[2] != e; }
ed16() { r = d && e; r = d && 3; r = ard[2] && e; }
ed17() { r = d || e; r = d || 3; r = ard[2] || e; }
ed18() { d = e; d = 3; ard[2] = e; }
ed19() { d += e; d += 3; ard[2] += e; }
ed20() { d -= e; d -= 3; ard[2] -= e; }
ed21() { d *= e; d *= 3; ard[2] *= e; }
ed22() { d /= e; d /= 3; ard[2] /= e; }
ud() { r = -d; r = !d; d++; d--; ++d;r--d; r = pd[1]; r = *pd; pd =  d; pd++; *pd++; *--pd; r = d ? d : e; r = sizeof d; r = (d, e); }
int i; long l; unsigned u; char c;
double sin(), sqrt();
mix() { i = f; f = i; d = i; i = d; l = d; d = l; u = d; d = u; c = d; d = c; f = d; d = f; i += d; d += i; f *= 2; d = f + 1; d = f * g + d / e - 1.5; i = d < f; i = d == 0; if (d) i = 1; if (!f) i = 2; d = (double)i; f = (float)l; i = (int)(d + .5); d = i ? d : f; d = -d; d = sin(d) + sqrt(2.0); fun(f, d, 1.0); return i; }
double ret() { return 1; }
float fret() { return d; }
