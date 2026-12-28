/* tzset(3) without TZ: the zone and its names come from ftime, here one of the test (issues #586, #632); sys_errlist (issue #731); symscan (issues #170, #204) */
#include <stdio.h>
#include <sys/types.h>
#include <sys/timeb.h>
#include <s.out.h>
#include <nlist.h>
#include <errno.h>
extern long timezone; extern char *tzname[], *sys_errlist[]; extern int daylight, sys_nerr;
char *environ_[1]; extern char **environ;
long longname1 = 1L, longname2 = 2L, a_name_of_21_letters1 = 3L, a_name_of_21_letters2 = 4L;
int west, bad;

ftime(t) struct timeb *t; { t->time = 0L; t->timezone = west; t->dstflag = 1; }

num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
}
zone(m, a, b) char *a, *b; {
	west = m; tzset();
	printf("%d: %ld <%s> <%s>", m, timezone, tzname[0], tzname[1]);
	if (timezone != m * 60L || strcmp(tzname[0], a) || strcmp(tzname[1], b)) { printf(" WRONG, not <%s> <%s>", a, b); bad++; }
	printf("\n");
}
sym(name, addr) char *name, *addr; {
	FILE *f; struct s_exec h; struct nlist n;

	f = fopen("t", "r"); fread((char *)&h, sizeof h, 1, f);
	fseek(f, h.s_imsize * ((h.s_flag & SF_STRIP) ? 1L : 2L) + (long)(unsigned)(h.s_segt + sizeof h), 0);
	n.nl_name = name; symscan(&n, f); fclose(f);
	printf("symscan %s ", name); num("", (long)(n.nl_type == 0 ? 0 : (int)n.nl_value == (int)(long)addr), addr != 0 ? 1L : 0L);
}

main() {
	environ = environ_;
	zone(0, "GMT", ""); zone(300, "EST", "EDT"); zone(600, "AST", "ADT"); zone(660, "BST", "BDT"); zone(-60, "MEZ", "MES"); zone(-540, "", ""); zone(1500, "", "");
	num("sys_nerr", (long)sys_nerr, 39L); printf("38: %s\n", sys_errlist[38]);
	sym("_longname1", (char *)&longname1); sym("_longname2", (char *)&longname2); sym("_longname3", (char *)0);
	sym("_a_name_of_21_letters1", (char *)&a_name_of_21_letters1); sym("_a_name_of_21_letters2", (char *)&a_name_of_21_letters2); sym("_bad", (char *)&bad);
	printf("result: %d wrong\n", bad);
	return 0;
}
