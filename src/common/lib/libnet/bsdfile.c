/*
 * bsdfile.c: rename, mkdir, rmdir, which are no system calls here. mkdir and rmdir go by the real user id, therefore the effective
 * one of the caller (ftpd) is made the real one for them.
 */

#include <errno.h>
#include <signal.h>

rename(from, to)
char *from, *to;
{

	if (link(from, to) < 0) {
		if (errno != EEXIST || unlink(to) < 0 || link(from, to) < 0)
			return(-1);
	}
	return(unlink(from));
}

static
dirprog(prog, name)
char *prog, *name;
{
	register pid, p;
	int status, uid, gid;
	long omask;

	omask = sigblock(sigmask(SIGCHLD));
	if ((pid = fork()) == 0) {
		uid = geteuid();
		gid = getegid();
		if (uid != getuid())
			seteuid(0);
		setgid(gid);
		if (setuid(uid) < 0)
			_exit(1);
		close(0);
		close(1);
		close(2);
		execl(prog, prog, name, (char *)0);
		_exit(1);
	}
	status = -1;
	if (pid > 0)
		while ((p = wait(&status)) != pid)
			if (p < 0 && errno != EINTR) {
				status = -1;
				break;
			}
	sigsetmask(omask);
	if (status) {
		errno = EACCES;
		return(-1);
	}
	return(0);
}

mkdir(name, mode)
char *name;
{

	return(dirprog("/bin/mkdir", name));
}

rmdir(name)
char *name;
{

	return(dirprog("/bin/rmdir", name));
}

/* there is one group only */
initgroups(name, gid)
char *name;
{

	return(0);
}

getdtablesize()
{

	return(20);
}
