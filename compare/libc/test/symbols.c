/* setret(3), swap(3), goodmagic(3), readsym(3), symscan(3), nlist(3): the symbols are those of this program */
#include <stdio.h>
#include <setret.h>
#include <s.out.h>
#include <nlist.h>
extern int swap_flg;
long longname1 = 1L, longname2 = 2L;
int shortn = 3;
int bad;
ret_buf env;

num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
	fflush(stdout);
}
deep(n) { if (n) deep(n - 1); else longret(env, 42); }

main() {
	long l; static int seg[8] = { 0x0102, 0x0304, 0x1234, 0x5678, 0, 0x00ff, 0x1122, 0x3344 };
	register int r; int i; char b[20];
	FILE *f; struct s_exec h; struct nlist nl[4];
	struct { struct s_nlist s; char extra[128]; } e;

	r = 5; i = setret(env); num("setret", (long)i, i ? 42L : 0L); if (i == 0) deep(5); num("register variable", (long)r, 5L);
	num("swap", (long)swap(0x1234), 0x3412L); l = 0x12345678L; longswap(&l); num("longswap", l, 0x34127856L);
	swapsegt(seg); num("swapsegt", (long)(seg[0] == 0x0102 && seg[1] == 0x0304 && seg[2] == 0x3412 && seg[3] == 0x7856 && seg[4] == 0 && seg[5] == (int)0xff00 && seg[6] == 0x1122), 1L);
	num("goodmagic e707", (long)goodmagic(0xe707), 1L); num("swap_flg", (long)swap_flg, 0L); num("goodmagic e711", (long)goodmagic(0xe711), 2L); num("goodmagic e611", (long)goodmagic(0xe611), 5L);
	num("goodmagic 07e7", (long)goodmagic(0x07e7), 1L); num("swap_flg", (long)(swap_flg != 0), 1L); num("goodmagic none", (long)goodmagic(0x1234), 0L);
	nl[0].nl_name = "_shortn"; nl[1].nl_name = "_longname2"; nl[2].nl_name = "_nothere"; nl[3].nl_name = "";
	num("nlist", (long)nlist("t", nl), 0L); num("nlist type", (long)(nl[0].nl_type != 0 && nl[1].nl_type != 0), 1L); num("nlist none", (long)nl[2].nl_type, 0L);
	num("nlist short name", (long)((int)nl[0].nl_value == (int)(long)(char *)&shortn), 1L); num("nlist long name", (long)((int)nl[1].nl_value == (int)(long)(char *)&longname2), 1L);
	f = fopen("t", "r"); num("fopen", (long)(f != 0), 1L); fread((char *)&h, sizeof h, 1, f); fseek(f, h.s_imsize * ((h.s_flag & SF_STRIP) ? 1L : 2L) + (long)(unsigned)(h.s_segt + sizeof h), 0);
	r = 0; while ((i = readsym(&e, f)) >= 0) { if (i == 0 && strncmp(e.s.sn_name, "_shortn", 8) == 0) r |= 1; if (i == 1 && strncmp(e.s.sn_name + 1, "_longname1", 10) == 0) r |= 2; } num("readsym", (long)r, 3L); num("readsym at the end", (long)i, -1L);
	fclose(f);
	printf("result: %d wrong\n", bad);
	return 0;
}
