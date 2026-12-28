int t39gm[8][10], t39ga[10], t39g, *t39ip, t39sa[10]; char t39ca[60];
t39h(t39i, t39j, t39k) { int *t39p; for (t39i = 0; t39i < 3; t39i++) { for (t39p = t39sa; t39p < &t39sa[4]; t39p++) { if (t39ca[t39i*5+t39k] > 0) break; if (t39gm[t39i][t39j] == 0) t39g++; } t39gm[t39i*2][2] *= 3; } }
t39main() { int t39z, t39i; t39ip = &t39z; t39z = 0; for (t39i = 0; t39i < 80; t39i++) t39gm[0][t39i] = t39i; t39h(1, 5, 3); for (t39i = 0; t39i < 80; t39i++) if (t39gm[0][t39i] != t39i) printf("%d=%d ", t39i, t39gm[0][t39i]); printf("%d\n", t39g); return 0; }
main()
{
	t39main();
	return 0;
}
