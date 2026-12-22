long r;
int i, j, *pi, ari[5];
ei0() { r = i + j; r = i + 3; r = ari[2] + j; }
ei1() { r = i - j; r = i - 3; r = ari[2] - j; }
ei2() { r = i * j; r = i * 3; r = ari[2] * j; }
ei3() { r = i / j; r = i / 3; r = ari[2] / j; }
ei4() { r = i % j; r = i % 3; r = ari[2] % j; }
ei5() { r = i << j; r = i << 3; r = ari[2] << j; }
ei6() { r = i >> j; r = i >> 3; r = ari[2] >> j; }
ei7() { r = i & j; r = i & 3; r = ari[2] & j; }
ei8() { r = i | j; r = i | 3; r = ari[2] | j; }
ei9() { r = i ^ j; r = i ^ 3; r = ari[2] ^ j; }
ei10() { r = i < j; r = i < 3; r = ari[2] < j; }
ei11() { r = i <= j; r = i <= 3; r = ari[2] <= j; }
ei12() { r = i > j; r = i > 3; r = ari[2] > j; }
ei13() { r = i >= j; r = i >= 3; r = ari[2] >= j; }
ei14() { r = i == j; r = i == 3; r = ari[2] == j; }
ei15() { r = i != j; r = i != 3; r = ari[2] != j; }
ei16() { r = i && j; r = i && 3; r = ari[2] && j; }
ei17() { r = i || j; r = i || 3; r = ari[2] || j; }
ei18() { i = j; i = 3; ari[2] = j; }
ei19() { i += j; i += 3; ari[2] += j; }
ei20() { i -= j; i -= 3; ari[2] -= j; }
ei21() { i *= j; i *= 3; ari[2] *= j; }
ei22() { i /= j; i /= 3; ari[2] /= j; }
ei23() { i %= j; i %= 3; ari[2] %= j; }
ei24() { i <<= j; i <<= 3; ari[2] <<= j; }
ei25() { i >>= j; i >>= 3; ari[2] >>= j; }
ei26() { i &= j; i &= 3; ari[2] &= j; }
ei27() { i |= j; i |= 3; ari[2] |= j; }
ei28() { i ^= j; i ^= 3; ari[2] ^= j; }
ui() { r = -i; r = !i; i++; i--; ++i; --i; r = pi[1]; r = *pi; pi = &i; pi++; *pi++; *--pi; r = i ? i : j; r = sizeof i; r = (i, j); r = ~i; }
long l, m, *pl, arl[5];
el0() { r = l + m; r = l + 3; r = arl[2] + m; }
el1() { r = l - m; r = l - 3; r = arl[2] - m; }
el2() { r = l * m; r = l * 3; r = arl[2] * m; }
el3() { r = l / m; r = l / 3; r = arl[2] / m; }
el4() { r = l % m; r = l % 3; r = arl[2] % m; }
el5() { r = l << m; r = l << 3; r = arl[2] << m; }
el6() { r = l >> m; r = l >> 3; r = arl[2] >> m; }
el7() { r = l & m; r = l & 3; r = arl[2] & m; }
el8() { r = l | m; r = l | 3; r = arl[2] | m; }
el9() { r = l ^ m; r = l ^ 3; r = arl[2] ^ m; }
el10() { r = l < m; r = l < 3; r = arl[2] < m; }
el11() { r = l <= m; r = l <= 3; r = arl[2] <= m; }
el12() { r = l > m; r = l > 3; r = arl[2] > m; }
el13() { r = l >= m; r = l >= 3; r = arl[2] >= m; }
el14() { r = l == m; r = l == 3; r = arl[2] == m; }
el15() { r = l != m; r = l != 3; r = arl[2] != m; }
el16() { r = l && m; r = l && 3; r = arl[2] && m; }
el17() { r = l || m; r = l || 3; r = arl[2] || m; }
el18() { l = m; l = 3; arl[2] = m; }
el19() { l += m; l += 3; arl[2] += m; }
el20() { l -= m; l -= 3; arl[2] -= m; }
el21() { l *= m; l *= 3; arl[2] *= m; }
el22() { l /= m; l /= 3; arl[2] /= m; }
el23() { l %= m; l %= 3; arl[2] %= m; }
el24() { l <<= m; l <<= 3; arl[2] <<= m; }
el25() { l >>= m; l >>= 3; arl[2] >>= m; }
el26() { l &= m; l &= 3; arl[2] &= m; }
el27() { l |= m; l |= 3; arl[2] |= m; }
el28() { l ^= m; l ^= 3; arl[2] ^= m; }
ul() { r = -l; r = !l; l++; l--; ++l; --l; r = pl[1]; r = *pl; pl = &l; pl++; *pl++; *--pl; r = l ? l : m; r = sizeof l; r = (l, m); r = ~l; }
char c, d, *pc, arc[5];
ec0() { r = c + d; r = c + 3; r = arc[2] + d; }
ec1() { r = c - d; r = c - 3; r = arc[2] - d; }
ec2() { r = c * d; r = c * 3; r = arc[2] * d; }
ec3() { r = c / d; r = c / 3; r = arc[2] / d; }
ec4() { r = c % d; r = c % 3; r = arc[2] % d; }
ec5() { r = c << d; r = c << 3; r = arc[2] << d; }
ec6() { r = c >> d; r = c >> 3; r = arc[2] >> d; }
ec7() { r = c & d; r = c & 3; r = arc[2] & d; }
ec8() { r = c | d; r = c | 3; r = arc[2] | d; }
ec9() { r = c ^ d; r = c ^ 3; r = arc[2] ^ d; }
ec10() { r = c < d; r = c < 3; r = arc[2] < d; }
ec11() { r = c <= d; r = c <= 3; r = arc[2] <= d; }
ec12() { r = c > d; r = c > 3; r = arc[2] > d; }
ec13() { r = c >= d; r = c >= 3; r = arc[2] >= d; }
ec14() { r = c == d; r = c == 3; r = arc[2] == d; }
ec15() { r = c != d; r = c != 3; r = arc[2] != d; }
ec16() { r = c && d; r = c && 3; r = arc[2] && d; }
ec17() { r = c || d; r = c || 3; r = arc[2] || d; }
ec18() { c = d; c = 3; arc[2] = d; }
ec19() { c += d; c += 3; arc[2] += d; }
ec20() { c -= d; c -= 3; arc[2] -= d; }
ec21() { c *= d; c *= 3; arc[2] *= d; }
ec22() { c /= d; c /= 3; arc[2] /= d; }
ec23() { c %= d; c %= 3; arc[2] %= d; }
ec24() { c <<= d; c <<= 3; arc[2] <<= d; }
ec25() { c >>= d; c >>= 3; arc[2] >>= d; }
ec26() { c &= d; c &= 3; arc[2] &= d; }
ec27() { c |= d; c |= 3; arc[2] |= d; }
ec28() { c ^= d; c ^= 3; arc[2] ^= d; }
uc() { r = -c; r = !c; c++; c--; ++c; --c; r = pc[1]; r = *pc; pc = &c; pc++; *pc++; *--pc; r = c ? c : d; r = sizeof c; r = (c, d); r = ~c; }
unsigned u, v, *pu, aru[5];
eu0() { r = u + v; r = u + 3; r = aru[2] + v; }
eu1() { r = u - v; r = u - 3; r = aru[2] - v; }
eu2() { r = u * v; r = u * 3; r = aru[2] * v; }
eu3() { r = u / v; r = u / 3; r = aru[2] / v; }
eu4() { r = u % v; r = u % 3; r = aru[2] % v; }
eu5() { r = u << v; r = u << 3; r = aru[2] << v; }
eu6() { r = u >> v; r = u >> 3; r = aru[2] >> v; }
eu7() { r = u & v; r = u & 3; r = aru[2] & v; }
eu8() { r = u | v; r = u | 3; r = aru[2] | v; }
eu9() { r = u ^ v; r = u ^ 3; r = aru[2] ^ v; }
eu10() { r = u < v; r = u < 3; r = aru[2] < v; }
eu11() { r = u <= v; r = u <= 3; r = aru[2] <= v; }
eu12() { r = u > v; r = u > 3; r = aru[2] > v; }
eu13() { r = u >= v; r = u >= 3; r = aru[2] >= v; }
eu14() { r = u == v; r = u == 3; r = aru[2] == v; }
eu15() { r = u != v; r = u != 3; r = aru[2] != v; }
eu16() { r = u && v; r = u && 3; r = aru[2] && v; }
eu17() { r = u || v; r = u || 3; r = aru[2] || v; }
eu18() { u = v; u = 3; aru[2] = v; }
eu19() { u += v; u += 3; aru[2] += v; }
eu20() { u -= v; u -= 3; aru[2] -= v; }
eu21() { u *= v; u *= 3; aru[2] *= v; }
eu22() { u /= v; u /= 3; aru[2] /= v; }
eu23() { u %= v; u %= 3; aru[2] %= v; }
eu24() { u <<= v; u <<= 3; aru[2] <<= v; }
eu25() { u >>= v; u >>= 3; aru[2] >>= v; }
eu26() { u &= v; u &= 3; aru[2] &= v; }
eu27() { u |= v; u |= 3; aru[2] |= v; }
eu28() { u ^= v; u ^= 3; aru[2] ^= v; }
uu() { r = -u; r = !u; u++; u--; ++u; --u; r = pu[1]; r = *pu; pu = &u; pu++; *pu++; *--pu; r = u ? u : v; r = sizeof u; r = (u, v); r = ~u; }
short sh; unsigned char ucc;
mix() { i = l; l = i; c = i; i = c; u = i; l = u; l = c; i += l; l += i; l *= i; c += i; i = i + l * c - u; i = (int)l; l = (long)i; c = (char)i; u = (unsigned)l; i = l < i; i = u < i; i = c == 'a'; i = u / 3 + u % 3; i = i / 8 + i % 8 + i * 8 + i * 10; l = l / 8 + l * 10; i = ucc; ucc = i; ucc += 3; sh = ucc; i <<= 1; i >>= 1; u >>= 2; l >>= i; i = 1 << i; i = i & 1; if (i & 4) i = 0; if (!(i & 4)) i = 0; if ((i & 0377) == 3) i = 0; i = (i == 1) + (i != 2); i = -(-i); i = !!i; i = ~~i; i = (i + 1) + 2; i = 2 + (i + 1); i = (i * 2) * 3; i = i + 0; i = i * 1; i = i * 0; i = i | 0; i = i & -1; i = 5 - i; i = i - 5; i = 0 - i; i = i ? i : 0; i = l ? 1 : 2; i = i > 0 ? i < 5 ? 1 : 2 : 3; }
