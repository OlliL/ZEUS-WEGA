static	char	Zid[] = "@[$]proc.c	1.1  05/27/84 11:32:21 - Zilog Inc";
#include	"crash.h"
#include	<sys/text.h>

prproc(c, md, run, all)
	int	c;
	int	md;
	int	run;
	int	all;
{
	char	ch, *cp;
	struct	proc	pbuf;
	struct	xproc	*xp;
	int	i;

	if(c == -1)
		return;
	if(BEHIND(c, Nproc)) {
		printf("%3d  out of range\n", c);
		return;
	}
	KSEEK(kmem, Proc + c * sizeof pbuf);
	if(read(kmem, &pbuf, sizeof pbuf) != sizeof pbuf) {
		printf("%3d  read error on proc table\n", c);
		return;
	}
	if(!all && pbuf.p_stat == NULL)
		return;
	if(run && pbuf.p_stat != SRUN)
		return;
	switch(pbuf.p_stat) {
	case NULL:   ch = ' '; break;
	case SSLEEP: ch = 's'; break;
	case SWAIT:  ch = 'w'; break;
	case SRUN:   ch = 'r'; break;
	case SIDL:   ch = 'i'; break;
	case SZOMB:  ch = 'z'; break;
	case SSTOP:  ch = 't'; break;
	default:     ch = '?'; break;
	}
	printf("%3d %c", c, ch);
	printf(" %5u %5u %5u %5u  %2u %3u %08lx",
		pbuf.p_pid, pbuf.p_ppid, pbuf.p_pgrp,
		pbuf.p_uid, pbuf.p_pri & 0377, pbuf.p_cpu & 0377,
		pbuf.p_wchan);
	cp = "SWAPPED";
	if(pbuf.p_flag & SLOAD) {
		if(rduarea(c) == -1)
			cp = "read err";
		else {
			if(c == 0)
				cp = "swapper";
			else
				cp = x.u.u_comm;
			for(i = 0; i < 8 && cp[i]; i++) {
				if(cp[i] < 040 || cp[i] > 0176) {
					cp = "no print";
					break;
				}
			}
		}
	}
	if(pbuf.p_stat == NULL)
		cp = "";
	else if(pbuf.p_stat == SZOMB)
		cp = "ZOMBIE";
	printf(" %-8s", cp);
	printf("%s%s%s%s%s%s\n",
		pbuf.p_flag & SLOAD ? " load" : "",
		pbuf.p_flag & SSYS ? " sys" : "",
		pbuf.p_flag & SLOCK ? " lock" : "",
		pbuf.p_flag & SSWAP ? " swap" : "",
		pbuf.p_flag & STRC ? " trc" : "",
		pbuf.p_flag & SWTED ? " wted" : "");
	if(md == 0)
		return;
	xp = (struct xproc *)&pbuf;
	if(pbuf.p_stat == SZOMB) {
		printf("     exit: %02x  user time: %ld  sys time: %ld\n",
		xp->xp_xstat, xp->xp_utime, xp->xp_stime);
		return;
	}
	printf("     sz:%u sig:%08lx tm:%u nice:%d alm:%u ",
		pbuf.p_size, pbuf.p_sig, pbuf.p_time, pbuf.p_nice,
		pbuf.p_clktim);
	if(pbuf.p_link)
		printf("link:%3d ", (int)((long)pbuf.p_link - Proc) / sizeof pbuf);
	if(pbuf.p_textp)
		printf("tx:%3d", (int)((long)pbuf.p_textp - Text) / sizeof (struct text));
	printf("\n");
}
