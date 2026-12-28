/* users, groups, the terminal: getpwent(3), getgrent(3), getpw(3), putpwent(3), getlogin(3), cuserid(3), ctermid(3), ttyname(3), getenv(3)
   case: machine: user 0 0
   case: env: HOME=/z/anna
   case: env: EMPTY=
   case: host: mkdir -p $Z8K_OVERLAY/etc; printf 'root::0:0:The Root:/:/bin/csh\nanna:Xy12abcdEFGH.,M.z8:7:3:Anna, room 4:/z/anna:\nbert:*:200:3::/z/bert:/bin/sh\n' > $Z8K_OVERLAY/etc/passwd
   case: host: printf 'system::0:root\nuser:pw:3:anna,bert\nempty::9:\n' > $Z8K_OVERLAY/etc/group */
#include <stdio.h>
#include <pwd.h>
#include <grp.h>
struct passwd *getpwent(), *getpwnam(), *getpwuid();
struct group *getgrent(), *getgrnam(), *getgrgid();
char *getlogin(), *cuserid(), *ctermid(), *ttyname(), *getenv();
FILE *fopen();
int bad;

num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
}

str(s, x, v) char *s, *x, *v; {
	if (x == 0) x = "(null)";
	printf("%s <%s>", s, x);
	if (strcmp(x, v)) { printf(" WRONG, not <%s>", v); bad++; }
	printf("\n");
}

main() {
	struct passwd *p;
	struct group *g;
	FILE *f, *o;
	char b[200], c[200];
	int n;

	for (n = 0; p = getpwent(); n++) printf("%s:%s:%s:%d:%d:%s:%s:%s\n", p->pw_name, p->pw_passwd, p->pw_age, p->pw_uid, p->pw_gid, p->pw_gecos, p->pw_dir, p->pw_shell);
	num("getpwent", (long)n, 3L); setpwent(); str("setpwent", (p = getpwent()) ? p->pw_name : 0, "root"); endpwent();
	str("getpwnam", (p = getpwnam("bert")) ? p->pw_dir : 0, "/z/bert"); num("getpwnam none", (long)(getpwnam("carl") == 0), 1L);
	str("getpwuid", (p = getpwuid(7)) ? p->pw_name : 0, "anna"); num("getpwuid none", (long)(getpwuid(8) == 0), 1L);
	str("pw_passwd", (p = getpwnam("anna")) ? p->pw_passwd : 0, "Xy12abcdEFGH."); str("pw_age", p->pw_age, "M.z8");
	num("getpw", (long)getpw(200, b), 0L); str("getpw", b, "bert:*:200:3::/z/bert:/bin/sh"); num("getpw none", (long)(getpw(201, b) != 0), 1L);
	o = fopen("pw", "w"); setpwent(); while (p = getpwent()) num("putpwent", (long)putpwent(p, o), 0L); fclose(o); endpwent();
	o = fopen("pw", "r"); f = fopen("/etc/passwd", "r");
	for (n = 0; fgets(b, 200, o) && fgets(c, 200, f); n++) str("putpwent line", b, c);
	num("putpwent lines", (long)n, 3L); fclose(o); fclose(f); unlink("pw");
	for (n = 0; g = getgrent(); n++) { printf("%s:%s:%d:", g->gr_name, g->gr_passwd, g->gr_gid); while (*g->gr_mem) printf(" %s", *g->gr_mem++); printf("\n"); }
	num("getgrent", (long)n, 3L); setgrent(); str("setgrent", (g = getgrent()) ? g->gr_name : 0, "system"); endgrent();
	num("getgrnam", (long)((g = getgrnam("user")) ? g->gr_gid : -1), 3L); num("getgrnam none", (long)(getgrnam("nobody") == 0), 1L);
	str("getgrgid", (g = getgrgid(3)) ? g->gr_name : 0, "user"); str("gr_mem", g ? g->gr_mem[1] : 0, "bert"); num("getgrgid none", (long)(getgrgid(4) == 0), 1L);
	str("getenv", getenv("HOME"), "/z/anna"); str("getenv empty", getenv("EMPTY"), ""); num("getenv none", (long)(getenv("HOM") == 0), 1L);
	str("ctermid", ctermid((char *)0), "/dev/tty"); num("ctermid buffer", (long)(ctermid(b) == b), 1L); str("ctermid", b, "/dev/tty");
	num("isatty", (long)isatty(0), 0L); num("ttyname none", (long)(ttyname(0) == 0), 1L); num("ttyslot none", (long)ttyslot(), -1L);
	num("getlogin none", (long)(getlogin() == 0), 1L); str("cuserid", cuserid((char *)0), "root"); num("cuserid buffer", (long)(cuserid(b) == b), 1L); str("cuserid", b, "root");
	printf("result: %d wrong\n", bad);
	return 0;
}
