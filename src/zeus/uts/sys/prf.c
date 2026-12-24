/******************************************************************************
*******************************************************************************

	W E G A - Quelle	(C) ZFT/KEAW Abt. Basissoftware - 1987
	KERN 3.2       Modul: prf.c

	Bearbeiter:	N. Taege, P. Hoge
	Datum:		9.8.88
	Version:	1.2

*******************************************************************************
******************************************************************************/


char prfwstr[] = "$Z$$M$\t\tRev: $R$ \t$D$";

#include <sys/param.h>
#include <sys/signal.h>
#include <sys/state.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/dir.h>
#include <sys/user.h>
#include <sys/proc.h>
#include <sys/buf.h>

#define sreg state->s_reg
#define eventid state->s_eventid
#define ps state->s_ps
#define pcseg state->s_pcseg
#define pc state->s_pc

unsigned char sccflg;
char *panicstr;

extern unsigned char hpcpu;
extern cerrcnt;
static int sccmask[] = { 0x0002, 0x003f };
static char *msg[] = {
	"no-interupts yet",
	"real-time clock.",
	"single step.",
	"profiling.",
	"something unexpected; probably wrong.",
	"SIO transmit.",
	"SIO external/status change.",
	"SIO receive.",
	"SIO special receive.",
	"line printer.",
	"zd controller.",
	"md controller.",
	"cartridge tape controller.",
	"zd controller.",
	"9-track tape controller.",
	"user-written device driver #1.",
	"user-written device driver #2.",
	"user-written device driver #3.",
	"user-written device driver #4.",
	"user-written device driver #5.",
	"user-written device driver #6.",
};


/*---------------------------------------------------------------------------*/
/*
 *lswap
 * Vertauschen low und high von long integer
 */
/*---------------------------------------------------------------------------*/
long lswap(l)
long l;
{
	return(l<<16 | (l>>16 & 0xffffL));
}

/*---------------------------------------------------------------------------*/
/*
 *printfv
 * Abgeruestete Version des C-Library printf.
 * Realisiert nur die Ausgaben %s %u %d (==%u) %o %x %D %X
 * Ausgabe ist zur Konsole gerichtet.
 * Sollte nicht fuer "chit-chat" benutzt werden.
 *
 * Der eigentliche Entry Point muss in Assembler geschrieben sein
 * und befindet sich in mch.s
 */
/*---------------------------------------------------------------------------*/
printfv(fmt, x1)
register char *fmt;
register unsigned *x1;
{
	register c;
	unsigned *adx;
	char *s;

	adx = x1;
loop:
	while((c = *fmt++) != '%') {
		if(c == '\0')
			return;
		putchar(c);
	}
	c = *fmt++;
	if(c == 'd' || c == 'u' || c == 'o' || c == 'x')
		printn((long)*adx, c=='o'? 8: (c=='x'? 16:10));
	else if(c == 's') {
		while(adx-x1 < 4) {
			if((adx-x1)%2 == 1) {
				adx++;
				continue;
			}
			s=(char *)(lswap(*(long *)adx) & 0x7F00FFFF);
			goto end1;
		}
		s=(char *)(*(long *)adx & 0x7F00FFFF);
		end1:
		adx++;
		while(c = *s++)
			putchar(c);
	} else if(c == 'D' || c == 'X' ) {
		while(adx-x1 < 4) {
			if((adx-x1)%2 == 1) {
				adx++;
				continue;
			}
			printn(lswap(*(long *)adx), c=='D' ? 10 : 16);
			goto end2;
		}
		printn(*(long *)adx, c=='D' ? 10 : 16 );
		end2:
		adx += (sizeof(long) / sizeof(int)) - 1;
	} else if(c == 'C' || c == 'c')
		{
		s = (char *)*adx;
		putchar(*s);
	}
	adx++;
	goto loop;
}


/*---------------------------------------------------------------------------*/
/*
 *printn
 * gibt ein long zur Basis b an die Konsole aus
 */
/*---------------------------------------------------------------------------*/
printn(n, b)
long n;
{
	register long a;

	if (n < 0 && b != 16) {
		putchar('-');
		n = -n;
	}
	if(a = n/b)
		printn(a, b);
	putchar("0123456789ABCDEF"[(int)(n%b)]);
}


/*---------------------------------------------------------------------------*/
/*
 * panic
 * Realisiert die Reaktion auf fatale Fehler
 */
/*---------------------------------------------------------------------------*/
panic(s)
char *s;
{
	panicstr = s;
	update();
	printf("panic: %s\n", s);
	sc(1);
	for(;;)
		idle();
}


/*---------------------------------------------------------------------------*/
/*
 * prdev
 * Gibt auf die Konsole die Nachricht "s on dev x/y"
 * Wobei s eine Zeichenkette (i.A. eine Warnung) und
 * x und y die major- und minor-Nummer des Devices sind.
 */
/*---------------------------------------------------------------------------*/
prdev(str, dev)
char *str;
dev_t dev;
{

	printf("%s on dev %u/%u\n", str, major(dev), minor(dev));
}


/*---------------------------------------------------------------------------*/
/*
 * deverror
 * Gibt eine Diagnose eines fehlerhaft angesteuerten Device-Treibers aus
 * "err on dev x/y
 *  bn=d er=o1,o2"
 * Wobei d die dezimale Blocknummer (long) des Devices
 * und o1 und o2 die hexadezimalen Werte zweier
 * Fehlerstatus-Register sind.
 */
/*---------------------------------------------------------------------------*/
deverror(bp, o1, o2)
register struct buf *bp;
{

	prdev("err", bp->b_dev);
	printf("bn=%D er=%x, %x\n", bp->b_blkno, o1, o2);
}


/*---------------------------------------------------------------------------*/
/*
 *prsave
 * wird nicht benutzt !!!
 */
/*---------------------------------------------------------------------------*/
prsave(plow, phigh, adr)
int	*adr;
{
	int i;

	printf("\n Resume p = %x, @%X\n", plow, adr);
	i=0;
	do {
	    printf("\t%x:\t%x\n", 2*i, adr[i]);
	    i++; }
	while (i < 11);
}

 
/*---------------------------------------------------------------------------*/
/*
 *prstate
 * Print U8000 Status
 * U8000 PC, FCW und alle Register an Konsole ausgeben
 */
/*---------------------------------------------------------------------------*/
prstate(state)
register struct state *state;
{
	register i;

	printf ("\nSTATE @%X ", state);
	printf ("eventid=%x, fcw=%x, pcseg=%x, pcoff=%x",
			          eventid, ps, pcseg, pc);
	for (i = 0; i < NUMREG+1; i++) {
		if (i % 8 == 0)
			putchar('\n');
		printf("r%d:%x ", i, sreg[i]);
	}
	printf("\nSystem sp= ");
	prsp();
	putchar('\n');
	if (hpcpu)
		printf("CIO error count = %d\n", cerrcnt);
	proc_disp();
}


/*---------------------------------------------------------------------------*/
/*
 *proc_display
 */
/*---------------------------------------------------------------------------*/

proc_disp()
{
	extern last_int_serv, numterms;
	extern sioaddrs[][2];
	extern zd_flag, smd_flag, md_flag, mt_flag, ct_flag;

	int idle;
	int i;
	int unit;
	int pend;
	int seg;

	pend = 0;
	idle = (u.u_procp == &proc[0]);
	if (last_int_serv)
		printf("Last vectored interrupt serviced: %s", msg[last_int_serv]);

	/* the result is never shown: issue #711 */
	for (i = 0; pend == 0 && i < numterms; i++) {
		unit = (hpcpu && minor(i) > 1) ? i+6 : i;
		sccflg = (hpcpu && minor(i) <= 1) ? 1 : 0;
		if (sccflg)
			outb(sioaddrs[unit][0] | 0x0004, 3);
		pend = inb(sioaddrs[unit][0] | 0x0004) & sccmask[sccflg];
	}

	printf("\nPending I/O interrupts- ");
	if (zd_flag == 0 && smd_flag == 0 && md_flag == 0 && mt_flag == 0 && ct_flag == 0)
		printf("none");
	else {
		if (zd_flag)
			printf(" zd");
		if (smd_flag)
			printf(" smd");
		if (md_flag)
			printf(" md");
		if (ct_flag)
			printf(" ct");
		if (mt_flag)
			printf(" mt");
	}

	printf(".\nScheduler-\tst: %x fl: %x wchan: %x",
			proc[0].p_stat, proc[0].p_flag, proc[0].p_wchan);

	if (idle)
		printf("\nScheduling or idle");
	else {
		putchar('\n');
		if (*u.u_comm)
			printf("Command: %s.", u.u_comm);
		if (u.u_segmented)
			printf("  Segmented program.   ");
		else
			printf("  Non-segmented program.   ");
		printf("Real user id= %d\n", u.u_ruid);

		printf("Proc ptr: %X  Break addr: %x  tsize: %x  dsize: %x.",
			u.u_procp, u.u_break, u.u_tsize, u.u_dsize); 
	}
	if (u.u_segmented) {
		printf("sgmnts:");
		for (seg = 1; seg <= 8 && seg < u.u_nsegs; seg++) {
			pr_seg(seg);
			if (seg % 2 == 0)
				printf("\n       ");
			else
				printf("|");
		}
	}
	else if (idle == 0) {
		printf("\n       Code segment-");
		pr_seg(TEXT);
		printf("\n       Data segment-");
		pr_seg(DATA);
		printf("\n       Stack segment:");
		pr_seg(STAK);
	}
	putchar('\n');
}


/*---------------------------------------------------------------------------*/
/*
 *pr_seg
 * Print ein Segment der MMU's
 */
/*---------------------------------------------------------------------------*/
pr_seg(seg)
char seg;
{
	printf("base:%x", u.u_segmts[seg].sg_base);
	printf(" size:%x", u.u_segmts[seg].sg_limit+1);
	printf(" attr:%x", u.u_segmts[seg].sg_attr);
}


/*---------------------------------------------------------------------------*/
/*
 *prstack
 * Print Stack
 * Ausgabe des Stacks ab 0xFFFE an die Konsole
 */
/*---------------------------------------------------------------------------*/
prstack(adr)
register int *adr;
{
	register *addr;
	register *ad;
	unsigned i, j;

	j = 0;
	ad = adr+(int)0x14;
	if ((unsigned long)ad < (unsigned long)adr)
		printf("Empty stack before interrupt.");
	else {
		addr = ad;
		i = ((0xfffe-(int)ad)>>1)+1;
		if (i > 16)
			i = 16;
		for (; i >= 1; addr++, j++, i--) {
			if ((j & 7) == 0)
				printf("\n%x: ", (int)addr);
			printf ("%x   ", *(int *)addr);
		}
	}
	putchar('\n');
}


/*---------------------------------------------------------------------------*/
/*
 *prpsa
 * Print PSA
 * wird nicht benutzt !!!
 */
/*---------------------------------------------------------------------------*/
prpsa()
{
	int i;
	long *a;

	a = 0;
	for (i = 0; i < 100; i++)
		printf("%X ", a[i]);
	putchar('\n');
}
