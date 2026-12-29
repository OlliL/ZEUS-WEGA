static	char	Zid[] = "@[$]stat.c	1.1  05/27/84 11:33:58 - Zilog Inc";
#include	"crash.h"
#include	<sys/utsname.h>

prstat()
{
	long	toc, lbolt;
	long	panicstr;
	struct	utsname	utsname;
	char	panic[30];

	KSEEK(kmem, Sys);
	if(read(kmem, &utsname, sizeof utsname) != sizeof utsname)
		printf("read error on uname structure\n");
	else {
		printf("\tsystem name: %.8s\n", utsname.sysname);
		printf("\tnode name: %.8s\n", utsname.nodename);
		printf("\trelease: %.8s\n", utsname.release);
		printf("\tversion: %.8s\n", utsname.version);
	}
	KSEEK(kmem, Time);
	if(read(kmem, &toc, sizeof toc) != sizeof toc)
		toc = 0;
	if(virt)
		printf("\ttime of crash: %s", ctime(&toc));
	else
		printf("\ttime: %s", ctime(&toc));
	KSEEK(kmem, Lbolt);
	if(read(kmem, &lbolt, sizeof lbolt) != sizeof lbolt)
		lbolt = 0;
	printf("\tage of system: ");
	lbolt = (lbolt + (long) 3599) / (long) 3600;
	if(lbolt / (long)(60 * 24))
		printf("%lu day, ", lbolt / (long)(60 * 24));
	lbolt %= (long)(60 * 24);
	if(lbolt / (long)60)
		printf("%lu hr., ", lbolt / (long)60);
	lbolt %= (long) 60;
	if(lbolt)
		printf("%lu min.", lbolt);
	printf("\n");
	KSEEK(kmem, Panic);
	if(read(kmem, &panicstr, sizeof panicstr) == sizeof panicstr &&
		panicstr != 0) {
		KSEEK(kmem, panicstr);
		if(read(kmem, panic, 30) == 30)
			printf("\tpanic: %.30s\n\n", panic);
	}
	if(virt) {
		printf("\tevent: %04x\tps: %04x\tpcseg: %04x\tpcoff: %04x\n",
			state.s_eventid, state.s_ps, state.s_pcseg, state.s_pc);
		printf("    registers:\n");
		printf("\tr0:  %04x    r1:  %04x    r2:  %04x    r3:  %04x\n",
			state.s_reg[0], state.s_reg[1], state.s_reg[2], state.s_reg[3]);
		printf("\tr4:  %04x    r5:  %04x    r6:  %04x    r7:  %04x\n",
			state.s_reg[4], state.s_reg[5], state.s_reg[6], state.s_reg[7]);
		printf("\tr8:  %04x    r9:  %04x    r10: %04x    r11: %04x\n",
			state.s_reg[8], state.s_reg[9], state.s_reg[10], state.s_reg[11]);
		printf("\tr12: %04x    r13: %04x    r14: %04x    sp:  %04x\n",
			state.s_reg[12], state.s_reg[13], state.s_reg[14], state.s_sp);
	}
}

prvar()
{
	printf("buffers: %3d, buffer hash headers: %3d, clists: %3d, ttys: %3d,",
		Nbuf, Nhbuf, Nclist, Numterms);
	printf("  maxuprc: %3d,\n", Maxuprc);
	printf(" inodes: %3d,  files: %3d,  mounts: %3d,  ",
		Ninode, Nfile, Nmount);
	printf("procs: %3d,    texts: %3d,\n", Nproc, Ntext);
	printf("file locks: %3d\n", Nflock);
}
