/* C-ISAM (is*(3)): a file with 200 records, a unique key and one with duplicates, read in every way, changed, deleted, audited. The primary key cannot be deleted:
   EBADKEY (source; nothing sets EPRIMKEY). A record of the audit trail has the byte behind the record of the data file with it */
#include <stdio.h>
#include <isam.h>
struct keydesc num, name, k;
struct dictinfo di;
char r[20], q[20];
int bad;

no(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld (iserrno %d)", v, iserrno); bad++; }
	printf("\n"); fflush(stdout);
}
fail(s, x, e) char *s; {
	printf("%s %d iserrno %d", s, x, iserrno);
	if (x != -1 || iserrno != e) { printf(" WRONG, not -1 iserrno %d", e); bad++; }
	printf("\n"); fflush(stdout);
}

/* the record: a long, 6 characters of name, an int */
rec(b, n) char *b; {
	register int i;

	stlong((long)n * 1000L - 50000L, b);
	for (i = 0; i < 6; i++) b[4 + i] = ' ';
	b[4] = 'a' + n % 20; b[5] = 'x';
	stint(n, b + 10);
}
got(s, m, n) char *s; {	/* isread with the mode m gives the record n */
	int e;

	e = isread(fd1(), r, m);
	if (e < 0) { printf("%s: error %d", s, iserrno); if (n >= 0) { printf(" WRONG"); bad++; } }
	else { printf("%s: %d %.6s %ld", s, ldint(r + 10), r + 4, ldlong(r)); if (ldint(r + 10) != n) { printf(" WRONG, not %d", n); bad++; } }
	printf("\n"); fflush(stdout);
}
int fd;
fd1() { return fd; }

main() {
	int i, n, last;
	long id;

	num.k_flags = ISNODUPS; num.k_nparts = 1; num.k_start = 0; num.k_leng = LONGSIZE; num.k_type = LONGTYPE;
	name.k_flags = ISDUPS | COMPRESS; name.k_nparts = 2; name.k_start = 4; name.k_leng = 6; name.k_type = CHARTYPE;
	name.k_part[1].kp_start = 10; name.k_part[1].kp_leng = INTSIZE; name.k_part[1].kp_type = INTTYPE | ISDESC;
	fd = isbuild("file", 12, &num, ISINOUT + ISEXCLLOCK); no("isbuild", (long)(fd >= 0), 1L);
	for (i = n = 0; i < 200; i++) { rec(r, i * 37 % 200); n += iswrite(fd, r) == 0; }
	no("iswrite", (long)n, 200L); rec(r, 5); fail("iswrite twice", iswrite(fd, r), EDUPL);
	no("isaddindex", (long)isaddindex(fd, &name), 0L); fail("isaddindex twice", isaddindex(fd, &name), EKEXISTS);
	no("isindexinfo", (long)isindexinfo(fd, (struct keydesc *)&di, 0), 0L); no("keys", (long)di.di_nkeys, 2L); no("size", (long)di.di_recsize, 12L); no("records", di.di_nrecords, 200L);
	no("isindexinfo 2", (long)isindexinfo(fd, &k, 2), 0L); no("parts", (long)k.k_nparts, 2L); no("part 2", (long)k.k_part[1].kp_type, (long)(INTTYPE | ISDESC));
	no("isclose", (long)isclose(fd), 0L);
	fd = isopen("file", ISINOUT + ISMANULOCK); no("isopen", (long)(fd >= 0), 1L); fail("isopen missing", isopen("nosuch", ISINPUT + ISMANULOCK), 2);
	got("first", ISFIRST, 0); got("next", ISNEXT, 1); got("last", ISLAST, 199); got("previous", ISPREV, 198); got("current", ISCURR, 198); got("next", ISNEXT, 199); got("behind", ISNEXT, -1); no("end of file", (long)iserrno, (long)EENDFILE);
	rec(r, 77); got("equal", ISEQUAL, 77); rec(r, 77); got("greater", ISGREAT, 78); rec(r, 77); stlong(ldlong(r) + 1L, r); got("greater or equal", ISGTEQ, 78);
	rec(r, 77); stlong(5L, r); got("none", ISEQUAL, -1); no("no record", (long)iserrno, (long)ENOREC);
	got("first", ISFIRST, 0); for (i = 0, last = -1, n = 1; isread(fd, r, ISNEXT) == 0; i++) { if (ldint(r + 10) <= last) n = 0; last = ldint(r + 10); } no("all in order", (long)n, 1L); no("all", (long)i, 199L);
	no("isstart", (long)isstart(fd, &name, 0, r, ISFIRST), 0L); got("by name", ISNEXT, 180); got("by name", ISNEXT, 160);
	rec(r, 3); no("isstart name", (long)isstart(fd, &name, 6, r, ISEQUAL), 0L); got("name d", ISNEXT, 183); got("name d", ISNEXT, 163);
	no("isstart number", (long)isstart(fd, &num, 0, r, ISFIRST), 0L);
	rec(r, 10); got("equal", ISEQUAL, 10); r[4] = 'z'; no("isrewrite", (long)isrewrite(fd, r), 0L); isstart(fd, &name, 0, r, ISLAST); isread(fd, r, ISPREV); got("the last name", ISLAST, 10); isstart(fd, &num, 0, r, ISFIRST);
	rec(r, 11); no("isdelete", (long)isdelete(fd, r), 0L); rec(r, 11); got("deleted", ISEQUAL, -1); rec(r, 11); fail("isdelete none", isdelete(fd, r), ENOREC);
	no("isuniqueid", (long)isuniqueid(fd, &id), 0L); { long j; isuniqueid(fd, &j); no("the next one", j - id, 1L); }
	no("islock", (long)islock(fd), 0L); no("isunlock", (long)isunlock(fd), 0L); rec(r, 12); got("read and lock", ISEQUAL + ISLOCK, 12); no("isrelease", (long)isrelease(fd), 0L);
	no("isaudit name", (long)isaudit(fd, "trail", AUDSETNAME), 0L); no("isaudit start", (long)isaudit(fd, "", AUDSTART), 0L); rec(r, 11); no("iswrite", (long)iswrite(fd, r), 0L); rec(r, 12); no("isdelete", (long)isdelete(fd, r), 0L);
	no("isaudit stop", (long)isaudit(fd, "", AUDSTOP), 0L); q[0] = 0; no("isaudit get", (long)isaudit(fd, q, AUDGETNAME), 0L); no("its name", (long)strcmp(q, "trail"), 0L);
	{ FILE *f, *fopen(); struct audhead h; f = fopen("trail", "r"); while (f && fread((char *)&h, AUDHEADSIZE, 1, f) == 1 && fread(r, 13, 1, f) == 1) printf("audit %c %d\n", h.au_type[0], ldint(r + 10)); if (f) fclose(f); }
	isclose(fd); fd = isopen("file", ISINOUT + ISEXCLLOCK); no("isdelindex", (long)isdelindex(fd, &name), 0L); fail("isdelindex primary", isdelindex(fd, &num), EBADKEY); isindexinfo(fd, (struct keydesc *)&di, 0); no("keys", (long)di.di_nkeys, 1L); no("records", di.di_nrecords, 199L);
	isclose(fd); fail("closed", isread(fd, r, ISFIRST), ENOTOPEN);
	no("isrename", (long)isrename("file", "new"), 0L); no("iserase", (long)iserase("new"), 0L); no("index gone", (long)access("new.idx", 0), -1L); no("data gone", (long)access("new.dat", 0), -1L); unlink("trail"); 
	iserrno = 114; isperror("a name"); iserrno = 115; isperror("a lock"); iserrno = 116; isperror("none");
	printf("result: %d wrong\n", bad);
	return 0;
}
