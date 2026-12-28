/* the system calls (2) as root: files, processes, identity, time; what depends on the machine is only looked at for sense
   case: machine: user 0 0
   case: machine: pids */
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/times.h>
#include <sys/utsname.h>
#include <sys/timeb.h>
#include <sys/lockblk.h>
#include <fcntl.h>
extern int errno;
extern char **environ;
long lseek(), time(), times(), ulimit(), lkdata(), unlk();
int bad, hit;

num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
}

err(s, x, e) char *s; long x; {
	printf("%s %ld errno %d", s, x, errno);
	if (x != -1L || errno != e) { printf(" WRONG, not -1 errno %d", e); bad++; }
	printf("\n");
	errno = 0;
}

catch(n) { hit = n; signal(n, catch); }

child(f) int (*f)(); {	/* the exit status of f in a child */
	int s;

	fflush(stdout);
	if (fork() == 0) { (*f)(); _exit(99); }
	wait(&s);
	return s;
}

static char *av[] = { "echo", "by", "v", 0 };
static char *ev[] = { "A=1", "B=two", 0 };
f_execl() { execl("/bin/echo", "echo", "by", "execl", 0); }
f_execv() { execv("/bin/echo", av); }
f_execlp() { execlp("echo", "echo", "by", "execlp", 0); }
f_execvp() { execvp("echo", av); }
f_execle() { execle("/bin/sh", "sh", "-c", "echo $A $B", (char *)0, ev); }
f_execve() { static char *a[] = { "sh", "-c", "echo $B $A", 0 }; execve("/bin/sh", a, ev); }
f_ids() { num("setgid", (long)setgid(3), 0L); num("setuid", (long)setuid(7), 0L); num("getuid", (long)getuid(), 7L); num("geteuid", (long)geteuid(), 7L);
	num("getgid", (long)getgid(), 3L); num("getegid", (long)getegid(), 3L); err("setuid back", (long)setuid(0), EPERM); err("chroot", (long)chroot("/"), EPERM); err("lock", (long)lock(1), EPERM);
	fflush(stdout); _exit(bad); }
f_root() { num("mkdir", (long)system("mkdir new; echo in > new/f"), 0L); num("chroot", (long)chroot("new"), 0L); num("chdir", (long)chdir("/"), 0L);
	num("the file", (long)access("/f", 4), 0L); err("no /bin", (long)access("/bin", 0), ENOENT); fflush(stdout); _exit(bad); }
f_exit() { exit(5); }
f_abort() { signal(SIGIOT, SIG_DFL); abort(); }

files() {
	struct stat st, st2;
	int f, g, p[2];
	char b[20];
	time_t t[2];
	struct lockblk lk;

	umask(022); f = creat("f", 0666); num("creat", (long)(f > 2), 1L); num("write", (long)write(f, "0123456789", 10), 10L);
	fstat(f, &st); num("st_size", st.st_size, 10L); num("umask", (long)(st.st_mode & 0777), 0644L); close(f);
	num("link", (long)link("f", "g"), 0L); stat("g", &st2); num("st_nlink", (long)st2.st_nlink, 2L); num("unlink", (long)unlink("g"), 0L);
	num("chmod", (long)chmod("f", 04751), 0L); num("chown", (long)chown("f", 7, 3), 0L); stat("f", &st);
	num("st_uid", (long)st.st_uid, 7L); num("st_gid", (long)st.st_gid, 3L);
	t[0] = 100000000L; t[1] = 200000000L; num("utime", (long)utime("f", t), 0L); stat("f", &st); num("st_atime", st.st_atime, t[0]); num("st_mtime", st.st_mtime, t[1]);
	err("open missing", (long)open("nosuch", 0), ENOENT); err("close", (long)close(17), EBADF); err("read", (long)read(17, b, 1), EBADF);
	f = open("f", 2); num("lseek", lseek(f, -3L, 2), 7L); num("read", (long)read(f, b, 20), 3L); num("read end", (long)read(f, b, 20), 0L);
	g = dup(f); num("dup shares", lseek(g, 0L, 1), 10L); num("dup2", (long)dup2(f, 15), 15L); lseek(f, 2L, 0); num("dup2 shares", lseek(15, 0L, 1), 2L); close(15); close(g);
	g = fcntl(f, F_DUPFD, 10); num("fcntl F_DUPFD", (long)(g >= 10), 1L); num("F_SETFD", (long)fcntl(g, F_SETFD, 1), 0L); num("F_GETFD", (long)fcntl(g, F_GETFD, 0), 1L); close(g);
	num("F_GETFL", (long)(fcntl(f, F_GETFL, 0) & 3), 2L);
	lk.lkoff = 0; lk.lkwhnce = 0; lk.lklen = 5; num("lkdata", lkdata(f, LKEXCLUSIVE | LKEXP | LKNOBLOCK, &lk) < 0L ? -1L : 0L, 0L); num("unlk", unlk(f, LKEXP, &lk) < 0L ? -1L : 0L, 0L); close(f);
	num("pipe", (long)pipe(p), 0L); write(p[1], "pipe", 4); num("read a pipe", (long)read(p[0], b, 20), 4L); close(p[1]); num("its end", (long)read(p[0], b, 20), 0L); close(p[0]);
	num("mknod", (long)mknod("p", 010644, 0), 0L); stat("p", &st); num("a fifo", (long)((st.st_mode & S_IFMT) == S_IFIFO), 1L); unlink("p"); unlink("f"); sync();
	err("mount", (long)mount("/dev/nosuch", "/mnt", 0), ENOENT); err("umount", (long)umount("/dev/nosuch"), ENOENT); err("acct", (long)acct("nosuch"), ENOENT);
}

procs() {
	struct tms tm;
	struct utsname u;
	struct timeb tb;
	long t, now;
	int s;

	num("execl", (long)child(f_execl), 0L); num("execv", (long)child(f_execv), 0L); num("execlp", (long)child(f_execlp), 0L); num("execvp", (long)child(f_execvp), 0L);
	num("execle", (long)child(f_execle), 0L); num("execve", (long)child(f_execve), 0L);
	err("execl missing", (long)execl("/bin/nosuch", "x", 0), ENOENT);
	num("ids", (long)child(f_ids), 0L); num("root", (long)child(f_root), 0L); num("exit", (long)child(f_exit), 5L << 8); num("abort", (long)(child(f_abort) & 0177), (long)SIGIOT);
	err("wait", (long)wait(&s), ECHILD);
	num("getpid", (long)(getpid() > 1), 1L); num("getppid", (long)(getppid() != getpid()), 1L); s = setpgrp();
	num("setpgrp", (long)(s == getpid()), 1L); num("getpgrp", (long)(getpgrp() == getpid()), 1L);
	signal(SIGUSR1, catch); num("kill", (long)kill(getpid(), SIGUSR1), 0L); num("caught", (long)hit, (long)SIGUSR1);
	signal(SIGALRM, catch); alarm(1); pause(); num("alarm, pause", (long)hit, (long)SIGALRM); errno = 0; alarm(50); num("alarm rest", (long)(alarm(0) > 40), 1L);
	num("nice", (long)(nice(1) != -1), 1L); now = time((long *)0); time(&t); num("time", (long)(t - now <= 1), 1L); ftime(&tb); num("ftime", (long)(tb.time - t <= 1), 1L);
	num("times", (long)(times(&tm) >= 0L && tm.tms_utime >= 0L), 1L); num("uname", (long)(uname(&u) >= 0 && u.sysname[0]), 1L);
	num("lock", (long)lock(1), 0L); num("lock off", (long)lock(0), 0L); num("ulimit break", (long)(ulimit(3, 0L) >= 0L), 1L);
	printf("issue #637: ulimit(1) %ld", ulimit(1, 0L)); printf(", ulimit(2, 100) %ld", ulimit(2, 100L)); printf(", then %ld\n", ulimit(1, 0L));
	sleep(1); num("sleep", (long)(time((long *)0) - t >= 1), 1L);
}

int status;
once(n) { hit = n; }

/* the stubs of signal, wait, mdmctl (issues #240, #473, #474) */
stubs() {
	long l; int (*f)();

	num("signal first", (long)(signal(SIGUSR2, once) == SIG_DFL), 1L); num("signal old", (long)(signal(SIGUSR2, once) == once), 1L);
	kill(getpid(), SIGUSR2); num("signal behind its action", (long)(signal(SIGUSR2, SIG_IGN) == SIG_DFL), 1L); num("signal ignored", (long)(signal(SIGUSR2, SIG_DFL) == SIG_IGN), 1L);
	errno = 0; f = signal(SIGKILL, once); err("signal SIGKILL", (long)(int)f, EINVAL); errno = 0; f = signal(-1, once); err("signal -1", (long)(int)f, EINVAL);
	fflush(stdout); if (fork() == 0) _exit(7);
	wait(&status); num("wait, a global", (long)status, 7L << 8);
	errno = 0; err("mdmctl", (long)mdmctl(0, &l, 999), ENODEV);
}

main() {
	files(); procs(); stubs(); system("rm -rf new");
	printf("result: %d wrong\n", bad);
	return 0;
}
