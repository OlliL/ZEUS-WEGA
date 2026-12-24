static	char	Zid[] = "@[$]callout.c	1.1  05/27/84 11:27:15 - Zilog Inc";
#include	"crash.h"
/* the callout[] of the header is a common of this program too, unused; the header of 05/27/84 had 20 slots */
#undef	NCALL
#define	NCALL	20
#include	<sys/callo.h>
#include	<sys/map.h>

#define	NMAP	50
#define	NCALLS	50

prcallout()
{
	register  int  i;
	register  struct  s_nlist  *sp;
	struct  callo  callout[NCALLS];

	KSEEK(kmem, Callout);
	for(;;) {
		if(read(kmem, callout, sizeof callout) != sizeof callout) {
			printf("read error\n");
			return;
		}
		for(i = 0; i < NCALLS; i ++) {
			if(callout[i].c_func == NULL)
				return;
			sp = search((long)callout[i].c_func, 042, 042);
			if(sp == NULL)
				printf("no match\n");
#ifdef SHIPPED
			else
				printf("%-8.8s %08lx %5u\n", symname(sp),
					callout[i].c_arg, callout[i].c_time);
#else	/* a name without _ loses its first letter (issue #673) */
			else if(sp->sn_name[0] == '_')
				printf("%-7.7s  %08lx %5u\n", &sp->sn_name[1],
					callout[i].c_arg, callout[i].c_time);
			else
				printf("%-8.8s %08lx %5u\n", &sp->sn_name[1],
					callout[i].c_arg, callout[i].c_time);
#endif
		}
	}
}

prmap(s)
	register  char  *s;
{
	struct	map	mbuf[NMAP];
	register  int  i;
	unsigned  free = 0, seg = 0;
	register  struct  s_nlist  *sp;

	printf("%s\n", s);
	if((sp = nmsrch(s)) == NULL) {
		printf("symbol not found\n");
		return;
	}
	printf("address  size\n");
	KSEEK(kmem, sp->sn_value);
	for(;;) {
		if(read(kmem, mbuf, sizeof mbuf) != sizeof mbuf) {
			printf("read error\n");
			return;
		}
		for(i = 0; i < NMAP; i++) {
			if(mbuf[i].m_size == 0) {
				printf("%u segments, %u units\n", seg, free);
				return;
			}
			printf("%04x %5u\n", mbuf[i].m_addr, mbuf[i].m_size);
			free += mbuf[i].m_size;
			seg++;
		}
	}
}
