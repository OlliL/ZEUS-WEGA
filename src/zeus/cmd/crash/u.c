static	char	Zid[] = "@[$]u.c	1.1  05/27/84 11:36:36 - Zilog Inc";
#include	"crash.h"
#include	<sys/acct.h>
#include	<sys/file.h>

pruarea(c)
	int	c;
{
	register  int  i;
	register  struct  state  *sp;

	if(BEHIND(c, Nproc)) {
		printf("%4d out of range, use Process Table Slot\n", c);
		return(-1);
	}
	i = rduarea(c);
	if(i == -1) {
		error("bad read of uarea");
		return(-1);
	}
	if(i == -2) {
		printf("process %d not memory resident\n", c);
		return(-1);
	}
	printf("USER ID's:\t");
	printf("uid: %u, gid: %u, real uid: %u, real gid: %u\n",
		x.u.u_uid, x.u.u_gid, x.u.u_ruid, x.u.u_rgid);
	printf("PROCESS TIMES:\t");
	printf("user: %ld, sys: %ld, child user: %ld, child sys: %ld\n",
		x.u.u_utime, x.u.u_stime, x.u.u_cutime, x.u.u_cstime);
	printf("FILE I/O:\tuser addr: ");
	printf("%08lx, file offset: %08lx, bytes: %u,\n\t\tsegment: %s\n",
		x.u.u_base, x.u.u_offset, x.u.u_count,
		x.u.u_segflg == 0 ? "data" :
		(x.u.u_segflg == 1 ? "sys" : "text"));
	printf("ACCOUNTING:\t");
	printf("command: %.14s, memory: %ld, type: %s%s\n\t\tstart: %s",
		c ? x.u.u_comm : "swapper",
		x.u.u_mem, x.u.u_acflag & AFORK ? "fork" : "exec",
		x.u.u_acflag & ASU ? ", super user" : "",ctime(&x.u.u_start));
	printf("OPEN FILES:\t");
	printf("file desc: ");
	for(i = 0; i < NOFILE; i++)
		if(x.u.u_ofile[i] != 0)
			printf(" %3d", i);
	printf("\n\t\tfile slot: ");
	for(i = 0; i < NOFILE; i++)
		if(x.u.u_ofile[i] != 0)
			printf(" %3d", ((long)x.u.u_ofile[i] -
				File) / sizeof (struct file));
	printf("\n");
	printf("\nPROCESS STATE:\n");
	sp = (struct state *)((char *)&x + (int)((long)x.u.u_state - U));
	printf("\tevent: %04x\tps: %04x\tpcseg: %04x\tpcoff: %04x\n",
		sp->s_eventid, sp->s_ps, sp->s_pcseg, sp->s_pc);
	printf("    registers:\n");
	printf("\tr0:  %04x    r1:  %04x    r2:  %04x    r3:  %04x\n",
		sp->s_reg[0], sp->s_reg[1], sp->s_reg[2], sp->s_reg[3]);
	printf("\tr4:  %04x    r5:  %04x    r6:  %04x    r7:  %04x\n",
		sp->s_reg[4], sp->s_reg[5], sp->s_reg[6], sp->s_reg[7]);
	printf("\tr8:  %04x    r9:  %04x    r10: %04x    r11: %04x\n",
		sp->s_reg[8], sp->s_reg[9], sp->s_reg[10], sp->s_reg[11]);
	printf("\tr12: %04x    r13: %04x    r14: %04x    sp:  %04x\n",
		sp->s_reg[12], sp->s_reg[13], sp->s_reg[14], sp->s_sp);
	return(0);
}

prstack(c)
	int	c;
{
	register  int  *ip;
	register  int  i;

	if(BEHIND(c, Nproc)) {
		printf("%d out of range, use Process Table Slot\n", c);
		return(-1);
	}
	i = rduarea(c);
	if(i == -1) {
		error("bad read of uarea");
		return(-1);
	}
	if(i == -2) {
		printf("process %d is not memory resident\n", c);
		return(-1);
	}
	printf("KERNEL STACK:");
	for(ip = x.u.u_stack; ip < (int *)(&x + 1); ip++)
		if(*ip)
			break;
	while(((long)ip - (long)&x) % 16)
		ip--;
	for(; ip < (int *)(&x + 1);) {
		if(((long)ip - (long)&x) % 16 == 0)
			printf("\n%08lx:\t", U + ((long)ip - (long)&x));
		printf("  %04x", *ip++);
	}
	printf("\n");
}
