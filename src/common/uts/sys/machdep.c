char machdwstr[] = "@[$]machdep.c	Rev: 4.11 	08/22/84 12:05:16";

#include <sys/param.h>
#include <sys/signal.h>
#include <sys/state.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/acct.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/user.h>
#include <sys/inode.h>
#include <sys/proc.h>
#include <sys/map.h>
#include <sys/buf.h>

extern unsigned char hpcpu, cache;
 
#define sreg state->s_reg
#define stp state->s_sp
#define eventid state->s_eventid
#define ps state->s_ps
#define pcseg state->s_pcseg
#define pc state->s_pc
 

/*---------------------------------------------------------------------------*/
/*
 *icode
 * hexadezimales Bootstrap Programm fuer das Hochfahren des
 * Wega Systems nachdem der Wega Kern geladen ist. Prozess 1
 * wird aktiviert (etc/init wird gestartet), icode ist das erste
 * Programm, das im User Mode abgearbeitet wird.
 * C Aequivalent fuer icode:
 *	main() {
 *	 execle ("/etc/INIT", "init  -s", 0);
 *	 while (1);
 *	}
 */
/*---------------------------------------------------------------------------*/
 
int	icode[] =
{
	0x7600,		/* lda r0, %0016 ; Filename Pointer */
	0x0016,
	0x7601,		/* lda r1, %0010 ; Pointer zu Argument Pointern */
	0x0010,
	0x7602,		/* lda r2, %0014  */
	0x0014,
	0x7f3b,		/* sc %3b ; exec syscall */
	0xe8ff,		/* loop: jr loop ; while (1) */
	0x0020,		/* Pointer zu 1. Argument ab Adresse %0020 */
	0x0000,
	0x0000,		/* Adresse %0014 */
	0x2f65, 0x7463, 0x2f49, 0x4e49, 0x5400,	/* "/etc/INIT" */
	0x696e, 0x6974, 0x2020, 0x2020, 0x0000,	/* "init    " */
};
int	bfoff = 32; /* Adresse in icode */
int	szicode = sizeof(icode);
#ifdef ZEUS
char	ctc22[] = { 0x03, 0x47, 0x00 };
char	ctc23[] = { 0x03, 0xc7, 0x50 };

/*---------------------------------------------------------------------------*/
/*
 *clkstart
 * start the clock: the CIO of the HPCPU, else the CTCs
 */
/*---------------------------------------------------------------------------*/
clkstart()
{
	if (hpcpu)
		cioinit();
	else {
		outb(0xffb1, 0x10);
		otirb(0xffb7, ctc23, 3);
		otirb(0xffb5, ctc22, 3);
	}
}

#endif
/*---------------------------------------------------------------------------*/
/*
 *setscr
 * System-Configuration-Register (SCR) fuer segmentierten oder
 * nichtsegmentierten User setzen
 */
/*---------------------------------------------------------------------------*/
setscr()
{
#ifdef ZEUS
	register segon, segoff;

	segon = SUSRON;
	segoff = SUSROFF;
	if (hpcpu && cache) {
		segon |= CASHON;
		segoff |= CASHON;
	}
	if (u.u_segmented == 0)
		out(SCR, segoff);
	else
		out(SCR, segon);
#else
	if (u.u_segmented)
		outb(SCR, SUSRON);
	else
		outb(SCR, SUSROFF);
#endif
}

/*---------------------------------------------------------------------------*/
/*
 *sendsig
 * Signal an Prozess senden durch Simulation eines Interrupts
 * PC und FCW (ps) werden im Userstack gerettet (analog Interrupt)
 * Stackpointer wird dercrementiert, PC wird auf Adresse
 * der Signal (Interrupt) Routine im Userprogramm (in Userstruktur enthalten)
 * gesetzt
 */
/*---------------------------------------------------------------------------*/
sendsig(p, n)
saddr_t p;
{
	saddr_t a;
	register unsigned stoff;

	stoff = u.u_state->s_sp - 6;
	grow(stoff);
	if (u.u_segmented)
		a.left = u.u_stakseg <<8;
	else
		a.left = nsseg(u.u_state->s_sp);
	a.right = stoff;

	if (suword(a.l+4, u.u_state->s_ps)
	 || suword(a.l+2, u.u_state->s_pc)
	 || suword(a.l, u.u_state->s_pcseg))
		u.u_error = EFAULT;
	u.u_state->s_sp = stoff;
	u.u_state->s_pcseg = p.left;
	u.u_state->s_pc = p.right;
}

#ifdef INET
/*
 * For a handler set by sigaction: the signal mask it finds below the frame of sendsig. The library takes it off with
 * sigprocmask, then comes system call 0.
 */
sendmask(mask)
long mask;
{
	saddr_t a;
	register unsigned stoff;

	stoff = u.u_state->s_sp - 4;
	grow(stoff);
	if (u.u_segmented)
		a.left = u.u_stakseg <<8;
	else
		a.left = nsseg(u.u_state->s_sp);
	a.right = stoff;
	if (suword(a.l, hiword(mask)) || suword(a.l+2, loword(mask)))
		u.u_error = EFAULT;
	u.u_state->s_sp = stoff;
}
#endif
 
/*---------------------------------------------------------------------------*/
/*
 *sysiret
 * System Call 0
 * Exit von User Signal Service Routine
 * (reti von simuliertem Interrupt)
 * PC und FCW (ps) auf alten Wert (im Stack abgelegt) setzen
 */
/*---------------------------------------------------------------------------*/
sysiret()
{
	saddr_t a;
	unsigned fcw;

	if (u.u_segmented)
		a.left = u.u_stakseg <<8;
	else
		a.left = nsseg(u.u_state->s_sp);
	a.right = u.u_state->s_sp;

	if (fuword(a.l, &u.u_state->s_pcseg)
	 || fuword(a.l+2, &u.u_state->s_pc)
	 || fuword(a.l+4, &fcw))
		u.u_error = EFAULT;
	u.u_state->s_ps = (u.u_state->s_ps & 0xff00) | (fcw & 0x00ff);
	u.u_state->s_sp += 6;
}
 
/*---------------------------------------------------------------------------*/
/*
 *scfunc
 * Pointer zur Systemfunktion laden
 * Die Nummer der Systemfunktion wird aus der Struktur state (beim
 * Trap im Stack abgelegt) ermittelt und aus der Tabelle sysent
 * (sysent.c) die Adresse der Systemfunktion entnommen
 */
/*---------------------------------------------------------------------------*/
 
typedef int (*sy_call)();
 
#ifdef INET
extern sy_call netfunc();

#endif
sy_call
scfunc(state)
register struct state *state;
{
	register struct sysent *sy;
	register func;
	register n;
 
	func = eventid & 0x00ff;
#ifdef INET
	if (func >= NETSCID)
		return(netfunc(sreg, func));
#endif
	if (func > MAXSCID )
		func = BADSCID;
	sy = &sysent[func];
	if (u.u_segmented) {
		for (n = 0; n < sy->sy_nreg; n++)
			u.u_arg[n] = sreg[n];
		switch(func) {
		case OPENS:
		case CREAT:
		case UNLINK:
		case CHDIR:
		case MKNOD:
		case CHMOD:
		case CHOWN:
		case BRK:
		case UMOUNT:
		case ACCESS:
		case FTIME:
		case TIMES:
		case PROFIL:
		case SYSACCT:
		case UTSSYS:
		case CHROOT:
		case GETSW:
			u.u_arg[0] &= 0x7f00;
			break;
		case READS:
		case WRITES:
		case FSTAT:
		case STTY:
		case GTTY:
		case SIGNAL:
		case MDMCTL:
			u.u_arg[1] &= 0x7f00;
			break;
		case SREAD:
		case SWRITE:
			u.u_arg[1] &= 0x7f00;
			u.u_arg[5] &= 0x7f00;
			break;
		case LINK:
		case EXEC:
		case STATS:
		case MOUNT:
		case UTIME:
			u.u_arg[0] &= 0x7f00;
			u.u_arg[2] &= 0x7f00;
			break;
		case EXECE:
			u.u_arg[0] &= 0x7f00;
			u.u_arg[2] &= 0x7f00;
			u.u_arg[4] &= 0x7f00;
			break;
		case LKDATA:
		case UNLK:
		case IOCTL:
		case SPTRACE:
			u.u_arg[2] &= 0x7f00;
			break;
		case PTRACE:
			u.u_arg[2] = 0;
			u.u_arg[3] = sreg[2];
			u.u_arg[4] = sreg[3];
			break;
		}
	}
	else {
		switch(func) {
		case OPENS:
		case CREAT:
		case MKNOD:
		case CHMOD:
		case CHOWN:
		case BRK:
		case ACCESS:
		case PROFIL:
		case UTSSYS:
			u.u_arg[0] = nsseg(sreg[0]);
			for (n = 1; n < sy->sy_nreg; n++)
				u.u_arg[n] = sreg[n-1];
			break;
		case READS:
		case WRITES:
		case MDMCTL:
			u.u_arg[0] = sreg[0];
			u.u_arg[1] = nsseg(u.u_arg[2] = sreg[1]);
			u.u_arg[3] = sreg[2];
			break;
		case UNLINK:
		case CHDIR:
		case UMOUNT:
		case FTIME:
		case TIMES:
		case SYSACCT:
		case CHROOT:
		case GETSW:
			u.u_arg[0] = nsseg(u.u_arg[1] = sreg[0]);
			break;
		case MOUNT:
			u.u_arg[0] = nsseg(u.u_arg[1] = sreg[0]);
			u.u_arg[2] = nsseg(u.u_arg[3] = sreg[1]);
			u.u_arg[4] = sreg[2];
			break;
		case LINK:
		case EXEC:
		case STATS:
		case UTIME:
			u.u_arg[0] = nsseg(u.u_arg[1] = sreg[0]);
			u.u_arg[2] = nsseg(u.u_arg[3] = sreg[1]);
			break;
		case EXECE:
			u.u_arg[0] = nsseg(u.u_arg[1] = sreg[0]);
			u.u_arg[2] = nsseg(u.u_arg[3] = sreg[1]);
			u.u_arg[4] = nsseg(u.u_arg[5] = sreg[2]);
			break;
		case LKDATA:
		case UNLK:
		case IOCTL:
			u.u_arg[0] = sreg[0];
			u.u_arg[1] = sreg[1];
			u.u_arg[2] = nsseg(u.u_arg[3] = sreg[2]);
			break;
		case PTRACE:
			u.u_arg[0] = sreg[0];
			u.u_arg[1] = sreg[1];
			u.u_arg[2] = 0;
			u.u_arg[3] = sreg[2];
			u.u_arg[4] = sreg[3];
			break;
		case FSTAT:
		case STTY:
		case GTTY:
			u.u_arg[0] = sreg[0];
			u.u_arg[1] = nsseg(u.u_arg[2] = sreg[1]);
			break;
		case SIGNAL:
			u.u_arg[0] = sreg[0];
			if ((u.u_arg[2] = sreg[1]) == 0 || u.u_arg[2] & 0x0001)
				u.u_arg[1] = 0;
			else
				u.u_arg[1] = 0x3f00;
			break;
		default:
			for (n = 0; n < sy->sy_nreg; n++)
				u.u_arg[n] = sreg[n];
			if (func == SPTRACE)
				u.u_arg[2] &= 0x7f00;
			break;
		}
	}
	return(sy->sy_call);
}
 
/*---------------------------------------------------------------------------*/
/*
 *backup
 * wird von segvio (in trap.c) aufgerufen, wenn ein MMU Trap
 * ausgeloest wurde.
 * backup macht die (letzte) Instruction, wenn sie zum Stack Trap gefuehrt
 * hat, rueckgaengig (call, calr, push ...).
 * Return 0 = backup war erfolgreich
	 -1 = backup nicht moeglich
 */
/*---------------------------------------------------------------------------*/
backup(state)
register struct state *state;
{
	register i;
	register id;
	register bits;
	unsigned instr1;
	unsigned instr2;
	int roff;
	saddr_t a;
	char *addr;
 
	id = eventid;
	i = SYSMODE(ps) == 0
	 && ((id & 0x0e00) == 0x0800 && pwwarn3()	/* trap von stack mmu ? */
	  || (id & 0x0e00) == 0x0400 && pwwarn2());	/* data mmu */
	if (i || SYSMODE(ps) && (id & 0x0e00) == 0x0200 && pwwarn1()) {
		if (i)
			u.u_trace |= USWARN;
		else
			u.u_trace &= ~USWARN;
		return(0);
	}
	if (u.u_segmented == 0) {
		if ((id & 0x0e00) == 0x0200) { /* text mmu */
			pc = Cbupc();
			if (SYSMODE(ps) == 0) {
				stp += 1;
				return(0);
			}
		}
		else if ((id & 0x0e00) == 0x0400) /* data mmu */
			pc = Dbupc();
		else
			pc = Sbupc();
	}
	else {
		if ((id & 0x0e00) == 0x0200) { /* text mmu */
			bits = 0;
			pcseg = Cbupcseg();
			pc = Cbupc();
		}
		else {
		if ((id & 0x0e00) == 0x0400) { /* data mmu */
			bits = getdbcs() & 0x000f;
			pcseg = Dbupcseg();
			pc = Dbupc();
		}
		else {
		if ((id & 0x0e00) == 0x0800) { /* stack mmu */
			bits = getsbcs() & 0x000f;
			pcseg = Sbupcseg();
			pc = Sbupc();
		}
		}}
		if (bits == 0x000c || bits == 0x000d) {
			stp += 1;
			return(0);
		}
	}

	roff = (ps & SEGFCW) ? 1 : 0; /* segmentierter Mode ? */

	if (SYSMODE(ps)) {
		addr = (char *)((((long)pcseg<<16) + (long)pc) & 0x7f00ffff);
#ifdef ZEUS
		instr1 = (*addr << 8) | *addr;	/* twice the same byte: issue #709 */
		addr++;
		addr++;
		instr2 = (*addr << 8) | *addr;
		addr++;
		addr++;
#else
		instr1 = *(unsigned *)addr;
		instr2 = *(unsigned *)(addr+2);
#endif
	}
	else {
		a.left = pcseg;
		a.right = pc;
		if (u.u_segmented) {
			if (fuword(a.l, &instr1) || fuword(a.l+2, &instr2))
				u.u_error = EFAULT;
		}
		else {
			if (fuiword(a.right, &instr1) || fuiword(a.right+2, &instr2))
				u.u_error = EFAULT;
		}
	}

/* Test violation bei call oder calr */
 
	if (((instr1 & 0xbf0f) == 0x1f00) || ((instr1 & 0xF000) == 0xd000)) {
		if (u.u_segmented || SYSMODE(ps))
			stp += 4;
		else
			stp += 2;
		return(0);
	}
 
/* Test violation bei push immidate */
 
	if ((instr1 & 0xff0f) == 0x0d09) {
		sreg[((instr1 >> 4) & 0x000f) + roff] += 2;
		return(0);
	}
 
/* Test violation bei sonstigem push oder pop: word oder long, pop ? */
 
	if ((instr1 & 0x3900) == 0x1100) {
		i = ((instr1 & 0x0200) ? 2 : 4) * ((instr1 & 0x0400) ? -1 : 1);
		sreg[((instr1 >> 4) & 0x000f) + roff] += i;
		return(0);
	}
 
/* Test violation bei Translate oder Compare: word oder byte, auto decrement ? */
 
	if ((instr1 & 0xfc00) == 0xb800) {
		i = ((instr1 & 0x0100) ? 2 : 1) * ((instr1 & 0x0008) ? 2 : -2);
 
		sreg[((instr1 >> 4) & 0x000f) + roff] += i;
		sreg[((instr2 >> 8) & 0x000f)] += 2;
 
/* Test Compare mit Register */
 
		if ((instr1 & 0x0203) > 0x0200)
			sreg[((instr2 >> 4) & 0x000f) + roff] += i;
	}
	return(0);
}

int	eccmem = 0;

#ifdef ZEUS
/*---------------------------------------------------------------------------*/
/*
 *eccinit
 * is there an ECC memory controller: switch it on, watch its errors
 */
/*---------------------------------------------------------------------------*/
eccinit()
{
	register status;

	out(0, 1);
	out(0, 0x1b);
	status = in(0);
	if (status != 0x1a)
		eccmem = 0;
	else {
		out(0, 0x61);
		out(1, 0);
		eccmem = 1;
		chkecc(10L);
	}
}

/*---------------------------------------------------------------------------*/
/*
 *chkecc
 * every hour: the soft errors the ECC controller has counted
 */
/*---------------------------------------------------------------------------*/
chkecc(n)
register long n;
{
	register unsigned status;
	register unsigned count;

	if ((int)n)
		timeout(chkecc, n-1, 360*60);
	else {
		status = in(1);
		count = status & 0xff;
		out(1, 0);
		if (count >= 0x80) {
			printf("Warning: ECC error count high\n");
			printf("Soft errors encountered in last hour = %d\n", count);
			printf("Memory bank error bit map = 0x%x\n\n", (status>>8) & 0xff);
		}
		timeout(chkecc, 9L, 360*60);
	}
}
#endif
