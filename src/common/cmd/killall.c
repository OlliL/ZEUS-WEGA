static char Zid[] = "@[$]killall.c	3.1  05/28/84 18:46:58 - Zilog Inc";
/*
 *  Go through the process table and kill all valid processes that
 *  are not Process 0 (swapper) or Process 1 (init) or that do not
 *  have the current process group leader id.
 */

#include	<stdio.h>
#include	<nlist.h>
#include	<sys/param.h>
#include	<sys/proc.h>

#define	ERR	(-1)
#ifdef WEGA
#define	KERNEL	"/wega"
#else
#define	KERNEL	"/zeus"
#endif
#define	PROC	nl[0]
#define	NPROC	nl[1]
#define	FIRSTPROC	2

struct nlist nl[] = {
	{ "_proc" },
	{ "_Nproc" },
#ifdef NETKERN
	{ "_netoff" },		/* only in a kernel with the network: its tables have longer entries */
#endif
	{ "" },
};

char	*malloc();

main(argc, argv)
int  argc;
char *argv[];
{
	register int	i = 0;
	register int	sig, fd, pgrp;
	long	Proc, Np;
	struct proc	*p;
	int	nproc;
	unsigned	size;

	switch(argc) {
		case 1:
			sig = 9;
			break;
		case 2:
			sig = atoi(argv[1]);
			break;
		default:
			fprintf(stderr, "Usage: %s [signal]\n", argv[0]);
			exit(1);
	}

	if((fd = open("/dev/kmem", 0)) == ERR) {
		perror("read on mem");
		exit(1);
	}

	PROC.nl_value = 0;
	NPROC.nl_value = 0;
	nlist(KERNEL, nl);

	if(PROC.nl_value == 0 || NPROC.nl_value == 0) {
		fprintf(stderr, "%s: can't find process table\n", argv[0]);
		exit(1);
	}

	Proc = (PROC.nl_value & 0x3fffffff);
	Np = (NPROC.nl_value & 0x3fffffff);

	if((pgrp = getpgrp()) == ERR) {
		perror("getpgrp");
		exit(1);
	}

	/* the size of the process table */
	if(lseek(fd, Np, 0) == ERR) {
		perror("lseek on Nproc");
		exit(1);
	}
	if(read(fd, &nproc, sizeof(nproc)) != sizeof(nproc)) {
		perror("read err on Nproc");
		exit(1);
	}

	if(lseek(fd, Proc, 0) == ERR) {
		perror("lseek on process table");
		exit(1);
	}

	size = nproc * sizeof(struct proc);
	if ((p = (struct proc *)malloc(size)) == 0) {
		perror("malloc on process table copy");
		exit(1);
	}
	sleep(1);
#ifdef NETKERN
	if(nl[2].nl_value) {			/* p_sigmask at the end of struct proc */
		for(i=0; i < nproc; i++) {
			lseek(fd, Proc + (long)i * (int)(sizeof(struct proc) + sizeof(long)), 0);
			if(read(fd, &p[i], sizeof(struct proc)) != sizeof(struct proc)) {
				perror("read err on proc table");
				exit(1);
			}
		}
	} else
#endif
	if(read(fd, p, size) != size) {
		perror("read err on proc table");
		exit(1);
	}
	sleep(1);

	for(i=FIRSTPROC; i < nproc; ++i) {
		if(p[i].p_stat == 0 || p[i].p_stat == SZOMB || p[i].p_pgrp == pgrp || p[i].p_pid == 0)
			continue;
		else {
			if(kill(p[i].p_pid, sig) == ERR) {
				fprintf(stderr, "kill: pid= %d: ", p[i].p_pid);
				perror("");
			}
		}
	}
	exit(0);
}
