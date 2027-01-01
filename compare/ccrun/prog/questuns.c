/* c ? u : i, u unsigned and i int, is unsigned whichever side is taken (issue #894) */
long f(x, u, i) unsigned u; { return x ? u : i; }
long g(x, u, i) unsigned u; { return x ? i : u; }
double h(x, u, i) unsigned u; { return x ? u : i; }
main() { printf("%ld %ld %ld %ld %d %d\n", f(1, 0xfffd, 3), f(0, 3, -3), g(1, 3, -3), g(0, 0xfffd, 3), h(1, 0xfffd, 3) > 0, h(0, 5, -3) > 0); return 0; }
