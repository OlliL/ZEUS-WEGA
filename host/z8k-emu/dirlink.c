/* dirlink.c - the names of a directory (increment 175, A6): the super-user may link and unlink one (src/common/uts/sys/sys2.c, sys4.c),
 * the host does not allow it.
 *
 * link: the second name is a symbolic link of the host to the first; the guest sees two names of one directory (a stat follows
 * it, dirload gives its i-node, the link count is one higher). unlink of either name leaves the other: when the first one goes, the
 * directory gets the place of the second. unlink of the last name of a directory that is not empty: the directory is moved away
 * into the run directory (orphan.N): no name reaches it any more, a process that stands in it goes on.
 *
 * The pairs are in the file dirlinks of the run directory, a line each: the host path of the directory, a tab, that of the further
 * name (the corpus runner reads it for its listing). Without a run directory a link renames the directory, and the unlink of the old
 * name that follows (mv) is taken as done. */
#include "wega.h"

typedef struct { char a[1100], b[1100]; } Pair;
static char dirmoved[1100];	/* without a run directory: the old name */

static const char *absname(const char *hp, char *out, size_t n)	/* the directory of the name resolved, the name itself not */
{
	char d[1100], r[PATH_MAX];
	const char *s;
	snprintf(d, sizeof d, "%s", hp);
	while (strlen(d) > 1 && d[strlen(d) - 1] == '/') d[strlen(d) - 1] = 0;
	s = strrchr(d, '/');
	if (!s) { if (!getcwd(r, sizeof r)) return NULL; s = d; }
	else {
		char p[1100];
		snprintf(p, sizeof p, "%.*s", s == d ? 1 : (int)(s - d), d);
		if (!realpath(p, r)) return NULL;
		s++;
	}
	if ((size_t)snprintf(out, n, "%s/%s", strcmp(r, "/") ? r : "", s) >= n) { errno = ENAMETOOLONG; return NULL; }
	return out;
}

static int load(Pair **v)
{
	char f[1300], line[2300];
	Pair *p = NULL, *q;
	FILE *fp;
	int n = 0;
	*v = NULL;
	if (!run_file("dirlinks", f, sizeof f) || !(fp = fopen(f, "r"))) return 0;
	while (fgets(line, sizeof line, fp)) {
		char *t = strchr(line, '\t');
		if (!t || !(q = realloc(p, (n + 1) * sizeof *p))) continue;
		p = q;
		*t = 0;
		t[1 + strcspn(t + 1, "\n")] = 0;
		snprintf(p[n].a, sizeof p[n].a, "%.1099s", line);
		snprintf(p[n++].b, sizeof p[0].b, "%.1099s", t + 1);
	}
	fclose(fp);
	*v = p;
	return n;
}

static void save(const Pair *v, int n)	/* a pair with an empty name is gone */
{
	char f[1300];
	FILE *fp;
	int i;
	if (!run_file("dirlinks", f, sizeof f) || !(fp = fopen(f, "w"))) return;
	for (i = 0; i < n; i++) if (*v[i].b) fprintf(fp, "%s\t%s\n", v[i].a, v[i].b);
	fclose(fp);
}

static void moved(Pair *v, int n, const char *from, const char *to)	/* from has become to: the names at and below it, the links to them */
{
	size_t l = strlen(from);
	char t[1100];
	int i;
	for (i = 0; i < n; i++) {
		if (!strncmp(v[i].b, from, l) && v[i].b[l] == '/') {
			snprintf(t, sizeof t, "%.500s%.590s", to, v[i].b + l);
			strcpy(v[i].b, t);
		}
		if (!strncmp(v[i].a, from, l) && (!v[i].a[l] || v[i].a[l] == '/')) {
			snprintf(t, sizeof t, "%.500s%.590s", to, v[i].a + l);
			strcpy(v[i].a, t);
			if (*v[i].b && unlink(v[i].b) == 0 && symlink(t, v[i].b) < 0) *v[i].b = 0;
		}
	}
}

int dir_link(const char *h1, const char *h2)	/* h1 a directory, h2 a free name: 0, or -1 with errno */
{
	char a[1100], b[1100];
	Pair *v, *q;
	int n, i;
	if (!run_active()) {
		if (rename(h1, h2) < 0) return -1;
		snprintf(dirmoved, sizeof dirmoved, "%s", h1);
		return 0;
	}
	if (!absname(h1, a, sizeof a) || !absname(h2, b, sizeof b)) return -1;
	n = load(&v);
	for (i = 0; i < n; i++) if (!strcmp(v[i].b, a)) { strcpy(a, v[i].a); break; }	/* a link of a further name */
	if (symlink(a, b) < 0) { free(v); return -1; }
	if ((q = realloc(v, (n + 1) * sizeof *v))) {
		v = q;
		strcpy(v[n].a, a);
		strcpy(v[n++].b, b);
		save(v, n);
	}
	free(v);
	return 0;
}

static int empty(const char *d)
{
	DIR *dp = opendir(d);
	struct dirent *e;
	int any = 0;
	if (!dp) return 1;
	while ((e = readdir(dp))) if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..") && strncmp(e->d_name, ".wh.", 4)) any = 1;
	closedir(dp);
	return !any;
}

int dir_unlink(const char *hp)	/* 1: done, -1: errno, 0: not a matter of this file (the caller goes on) */
{
	char a[1100], o[1300], nm[32];
	struct stat st;
	Pair *v;
	int n, i, r = 0;
	if (*dirmoved && !strcmp(hp, dirmoved)) { *dirmoved = 0; return 1; }
	if (!run_active() || lstat(hp, &st) < 0 || (!S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode)) || !absname(hp, a, sizeof a)) return 0;
	n = load(&v);
	for (i = 0; i < n && !r; i++)
		if (!strcmp(v[i].b, a)) {		/* a further name */
			if (unlink(a) < 0) r = -1;
			else { *v[i].b = 0; r = 1; }
		} else if (!strcmp(v[i].a, a)) {	/* the first name: the directory goes to the further one */
			char to[1100];
			strcpy(to, v[i].b);
			if (unlink(to) < 0 || rename(a, to) < 0) { int e = errno; if (lstat(to, &st) < 0 && symlink(a, to) < 0) { /* lost */ } errno = e; r = -1; }
			else { *v[i].b = 0; moved(v, n, a, to); r = 1; }
		}
	if (!r && S_ISDIR(st.st_mode) && !layer_isroot(hp) && !empty(hp)) {	/* the last name */
		for (i = 0; i < 1000; i++) {
			snprintf(nm, sizeof nm, "orphan.%d", i);
			if (lstat(run_file(nm, o, sizeof o), &st) < 0) break;
		}
		r = rename(a, o) < 0 ? -1 : 1;
		if (r == 1) moved(v, n, a, o);
	}
	if (r == 1) save(v, n);
	free(v);
	return r;
}

int dir_names(const char *hp)	/* how many further names the directory hp has */
{
	char r[PATH_MAX];
	Pair *v;
	int n = load(&v), i, k = 0;
	if (n && realpath(hp, r)) for (i = 0; i < n; i++) k += !strcmp(v[i].a, r);
	free(v);
	return k;
}
