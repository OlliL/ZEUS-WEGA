/* dirs.c: a directory read while it changes, and the names of a directory (175 A6; fs.c dirof, dirlink.c) */
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/dir.h>

struct stat s, t;

mk(f) char *f; { close(creat(f, 0644)); }

list(f)		/* what is left of the open directory */
{
	struct direct d;
	while (read(f, &d, 16) == 16) printf(" %s%.14s", d.d_ino ? "" : "-", d.d_name);
	printf("\n");
}

st(n) char *n;
{
	if (stat(n, &s) < 0) printf("%s: none\n", n);
	else printf("%s: %s, like d1 %d\n", n, (s.st_mode & S_IFMT) == S_IFDIR ? "dir" : "file", s.st_ino == t.st_ino);
}

main()
{
	int f, n;

	unlink("dd/b");			/* of the run before */
	unlink("dd/c");
	unlink("dd");
	mkdir("dd");
	mk("dd/a"); 
	f = open("dd", 0);
	list(f);
	mk("dd/b");			/* behind the place of the read */
	list(f);
	unlink("dd/a");			/* its place is free, the next name takes it */
	lseek(f, 0L, 0);
	list(f);
	mk("dd/c");
	lseek(f, 0L, 0);
	list(f);
	fstat(f, &s);
	printf("size %ld\n", (long)s.st_size);
	close(f);

	mkdir("d1");
	mk("d1/x");
	stat("d1", &t);
	n = t.st_nlink;
	printf("link %d\n", link("d1", "d2"));
	stat("d2", &s);
	printf("links +%d\n", s.st_nlink - n);
	st("d1"); st("d2"); st("d2/x");
	mk("d2/y");
	st("d1/y");
	printf("again %d\n", link("d1", "d2"));
	printf("unlink d1 %d\n", unlink("d1"));
	st("d1"); st("d2"); st("d2/y");
	printf("link %d\n", link("d2", "d3"));
	printf("unlink d3 %d\n", unlink("d3"));
	st("d2"); st("d3");
	chdir("d2");
	printf("unlink d2 %d\n", unlink("../d2"));
	st("../d2"); st("x");
	mkdir("/tmp/dirsabs");		/* the .. of an absolute name: the link of mkdir, the unlink of rmdir */
	printf("unlink .. %d\n", unlink("/tmp/dirsabs/.."));
	st("/tmp"); st("/tmp/dirsabs");
	printf("unlink %d\n", unlink("/tmp/dirsabs"));
	chdir("/");			/* the root of a file system has the number 2, by every name (pwd, curdir) */
	stat("/", &s); n = s.st_ino; stat("/tmp", &s); printf("roots %d %d", n, s.st_ino); stat("tmp", &s); printf(" %d", s.st_ino); stat("usr/..", &s); printf(" %d\n", s.st_ino);
	exit(0);
}

mkdir(n) char *n;
{
	char b[50];
	mknod(n, S_IFDIR | 0755, 0);
	sprintf(b, "%s/.", n);
	link(n, b);
	sprintf(b, "%s/..", n);
	if (link(*n == '/' ? "/tmp" : ".", b) < 0) printf("mkdir %s: no ..\n", n);
}
