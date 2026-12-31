char trapwstr[] = "@[$]trap.c\t\tRev : 4.20 \t09/04/84 15:01:56";

#include <sys/param.h>
#include <sys/signal.h>
#include <sys/state.h>
#include <sys/sysinfo.h>
#include <sys/iobuf.h>
#include <sys/systm.h>
#include <sys/callo.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/dir.h>
#include <sys/user.h>
#include <sys/proc.h>
#include <sys/text.h>
#include <sys/sched.h>

#define	SCHMAG	8/10
 

#define sreg state->s_reg
#define eventid state->s_eventid
#define ps state->s_ps
#define pcseg state->s_pcseg
#define pc state->s_pc
 
extern int (*scfunc())();
extern int Nproc;
extern long nofault;
extern int last_int_serv;
extern int eccmem;
extern int fpp;
extern unsigned char hpcpu;
extern struct rq run_q[];
#ifdef WEGA
extern int console;
extern struct proc *cpu2_pproc;
#endif

/* channel 3 of the CTC of the single step (not in <sys/param.h>: that of ZEUS is the original) */
#ifdef ZEUS
#define STEPCTC	0xffa7
#else
#define STEPCTC	0xffaf
#endif

int cerrcnt = 0;

/* Interrupt der CIO (HPCPU) loeschen */
#define CIORETI	outb(0xffa1, 0x0b);\
	outb(0xffa1, 0xa4);\
	outb(0xffa1, 0x0b);\
	outb(0xffa1, 0x64);\
	outb(0xffa1, 0x0b);\
	outb(0xffa1, 0xc4)
 
/*---------------------------------------------------------------------------*/
/*
 *evntent
 * Eintritt in die Interrupt oder Trap Rountine. Diese Routine muss
 * bei allen Traps und Interrupts am Anfang durchlaufen werden
 * (realisiert in event.s). Falls User Mode: State Pointer in User Struktur
 * eintragen und Prozess Systemzeit merken
 */
/*---------------------------------------------------------------------------*/
evntent(state)
register struct state *state;
{
	if (SYSMODE(ps))
		return;
	else {
		u.u_syst = u.u_stime;
		u.u_state = state;
	}
}
 
/*---------------------------------------------------------------------------*/
/*
 *unimins
 * Trap unimlementierte Instruction
 * Dieser Trap tritt auf, wenn eine EPU Instruction auftriit und keine
 * EPU vorhanden oder im FCW zugelassen ist.
 * In den User Programmen koennen Instruction's fuer die Floating Point EPU
 * enthalten sein, die zum Aufruf der Floating Point Emulator Software
 * fuehren. EPU Instruction's im Kern sind nicht zugelassen und bewirken
 * Panic
 */
/*---------------------------------------------------------------------------*/
unimins(state)
register struct state *state;
{
	register rc;
 
	ps &= FCWBITS;
	ps |= EPUBIT;
	evi();
	if (SYSMODE(ps)) {
		prstate(state);
		panic("EPU instruction");
	}
	rc = fpepu(state, &u.u_fpstate);
	if (rc & 0x00ff)
		psignal (u.u_procp, SIGSEG);	/* segment violation */
	if (rc & 0xFF00)
		psignal (u.u_procp, SIGFPE);	/* floating point exception */
	if (u.u_fpflag & FPSTEP)
		psignal (u.u_procp, SIGTRAP);	/* trace */
 
	u.u_fpflag = 0;
}
 
#ifdef ZEUS
/*---------------------------------------------------------------------------*/
/*
 *fppeint
 * Interrupt des Floating Point Prozessors
 */
/*---------------------------------------------------------------------------*/
fppeint(state)
register struct state *state;
{
	long ffppsyscon();

	outb(0x2008, 0xaa);
	if (fpp == 0)
		panic("Floating point execption\n");
	switch ((int)((ffppsyscon() & 0x30000000L) >> 16)) {
	case 0x0000:
		psignal (u.u_procp, SIGFPE);
		break;
	case 0x1000:
		psignal (u.u_procp, SIGSEG);
		break;
	case 0x2000:
	case 0x3000:
		psignal (u.u_procp, SIGILL);
		break;
	}
}
#endif
 
/*---------------------------------------------------------------------------*/
/*
 *privins
 * Trap priviligierte Instruction
 * tritt auf, wenn eine priviligierte U8000 Instruction im User Mode
 * abgearbeitet werden soll.
 * Im System Mode tritt dieser Trap nicht auf, das Programm muss auf
 * anderen unzulaessigen Wegen in diese Routine gelaufen sein, es
 * erfolgt Panic
 */
/*---------------------------------------------------------------------------*/
privins(state)
register struct state *state;
{
	ps &= FCWBITS;
	ps |= TRPBIT;
	evi();
	if (SYSMODE(ps)) {
		prstate(state);
		panic ("Privileged instruction");
	}
	psignal (u.u_procp, SIGILL);	/* illegal instruction */
}
 
/*---------------------------------------------------------------------------*/
/*
 *syscall
 * Trap System Call
 * Ueber diesen Trap wird der gewuenschte System Call aufgerufen und
 * ausgefuehrt. Die CPU geht in den System Mode
 * Die Tabelle der Pointer zu den System Call Funktionen befindet sich
 * in sysent.c. Der Pointer zur gewuenschten Funktion wird in
 * scfunc (machdep.c) gesetzt.
 */
/*---------------------------------------------------------------------------*/
syscall(state)
register struct state *state;
{
	int (*sy_call)();
 
	ps &= FCWBITS;
	ps |= TRPBIT;
	sysinfo.syscall++;
	evi();
	if (SYSMODE(ps)) {
		if (debug(state))
			return;
		panic ("Kernel system call");
	}
	u.u_deverr = 0;
	u.u_error = 0;
	ps &= ~EBIT;
	sy_call = scfunc(state);
	u.u_dirp.left = u.u_arg[0];
	u.u_dirp.right = u.u_arg[1];
	u.u_r.r_val1 = sreg[RETRLO];
	u.u_r.r_val2 = sreg[RETRHI];
	u.u_ap = u.u_arg;
#ifdef INET
	if ((eventid & 0x00ff) >= NETSCID) {
		u.u_ap = u.u_narg;
		u.u_r.r_val1 = 0;	/* the calls of BSD count on it */
	}
#endif
	if (save(u.u_qsav)) {
		setscr();
		if (u.u_error == 0)
			u.u_error = EINTR;
	}
	else
		sy_call();
 
	if (u.u_error) {
		ps |= EBIT;
		sreg[RETRLO] = u.u_error;
		sreg[RETRHI] = u.u_deverr;
	}
	else {
		sreg[RETRLO] = u.u_r.r_val1;
		sreg[RETRHI] = u.u_r.r_val2;
	}
}

/*---------------------------------------------------------------------------*/
/*
 *segvio
 * Segment Trap von einer MMU
 * tritt der Trap im System Mode auf, erfolgt Panic. Ausnahme: Zugriff auf
 * physische Adresse mit fuiword, fu...., suiword, su...., copyiin,
 * copy.... in mch.s und im EPU Mode.
 * Liegt User Mode und Stackueberlauf vor, wird der letzte Befehl
 * rueckgaengig gemacht (in backup, machdep.c) und der Stack fuer den
 * Prozess vergroessert (in grow).
 * Liegt User Mode und keine Stackverletzung vor, wird das Signal
 * Segmentation violation an den Prozess gesendet
 */
/*---------------------------------------------------------------------------*/
segvio(state)
register struct state *state;
{
	register unsigned usp;

	ps &= FCWBITS | EPUBIT;
	ps |= TRPBIT;
	if (SYSMODE(ps)) {
		if ((u.u_state->s_ps & EPUBIT))
			;
		else {
#ifdef WEGA
			if (nofault == 0)
				prtmmu(state);
#endif
			resmmu();
			if (nofault == 0) {
				prstate(state);
				evi();
				panic ("Kernel segmentation violation");
			}
			else {
				pcseg = hiword(nofault);
				pc = loword(nofault);
				return;
			}
		}
	}
	usp = u.u_state->s_sp;
	if (backup(state) == 0) {
		resmmu();
		if (grow (usp)) {
			ps &= ~TRPBIT;
			if (u.u_trace & 1) {
				if (u.u_trace & USWARN)
					stepint();
				else {
					ps |= TBIT;
					resctc();
				}
			}
			if (SYSMODE(ps)) {
				mapustk();
				return;
			}
			evi();
			return;
		}
	}
	if (SYSMODE(ps) == 0) {
#ifdef WEGA
		if (u.u_ttyd == console) {
			putchar('\n');
			prstate(state);
			prtmmu(state);
			printf("User seg. violation\n");
		}
#endif
		resmmu();
		evi();
		psignal(u.u_procp, SIGSEG);
	} else {
#ifdef WEGA
		if (nofault == 0)
			prtmmu(state);
#endif
		resmmu();
		if (nofault == 0) {
			prstate(state);
			prstack(state);
			evi();
			panic ("Kernel/floating point segmentation violation ");
		}
		else {
			pcseg = hiword(nofault);
			pc = loword(nofault);
			return;
		}
	}
}
 
/*---------------------------------------------------------------------------*/
/*
 *nmint
 * Nichtmaskierter Interrupt
 * Je nach Implementation koennen ein oder mehrere NMI Quellen vorhanden
 * sein:
 *		- manuell (Taste)
 *		- Paritaetsfehler RAM
 *		- Spannungsausfall
 *		- Paritaetsfehler RAM 2. CPU
 * Die Unterscheidung erfolgt ueber Event Identifier.
 * Bei manuellem NMI werden Register und Stackinhalt auf der Konsole
 * ausgegeben und das unterbrochene Programm fortgesetzt. Bei Paritaets-
 * fehler erfolgt Panic, bei Spannungsausfall gibt sich der Rechner per
 * Software selbst ein Reset um noch groesseren Schaden zu vermeiden.
 * Bei Paritaetsfehler und Spannungsausfall erfolgt kein Update der Platte,
 * Platte kann inkonsistent werden !
 */
/*---------------------------------------------------------------------------*/
#ifdef ZEUS
nmint(state)
register struct state *state;
{
	register scr;
 
	switch (eventid & 0x000f) {
 
		case 0x0001:
			printf ("Nonmaskable interrupt (manual)");
			dvi();
			printf ("  ****  INTERRUPTED IN ");
			if (SYSMODE(ps))
				printf ("SYSTEM MODE  ****\n");
			else
				printf ("USER MODE  ****\n");
			prstate (state);
			debug(state);
			evi();
			break;
 
		case 0x0002:
			printf ("Nonmaskable interrupt (power fail)\n");
			in(0xffe9);	/* Soft-Reset */
			out(0x80f0, 0xf7f7);
			break;
 
		case 0x0004:
			printf ("Nonmaskable interrupt (memory error)\n");
			if (eccmem) {
				scr = in(SCR);
				out(SCR, scr & ~0x0008);
				out(SCR, scr | 0x0008);
				panic ("Uncorrectable ECC error");
			}
			else
				panic ("Parity error");
			break;

		case 0x0008:
		case 0x000f:
			if (hpcpu) {
				stepint(state);
				break;
			}
 
		default:
			printf ("NMI interrupt (unknown source - ID = %x)\n", eventid);
	}
	evi();
}
#else
nmint(state)
register struct state *state;
{
	register unsigned scr;
 
	printf ("NMI ");
	switch (eventid & 0x0007) {
 
		case 0x0001:
			printf ("(manual)");
			dvi();
			printf ("  ****  INTERRUPTED IN ");
			if (SYSMODE(ps))
				printf ("SYSTEM MODE  ****\n");
			else
				printf ("USER MODE  ****\n");
			prstate (state);
			debug(state);
			break;
 
		case 0x0002:
			printf ("(power fail)\n");
			in(0xffe9);	/* Soft-Reset */
			break;
 
		case 0x0004:
			printf ("(memory)\n");
			if (SYSMODE(ps))
				panic ("parity");
			else {
				psignal (u.u_procp, SIGBUS);
				scr = inb(SCR);
				outb(SCR, scr&0xf7);
				outb(SCR, scr);
			}
			break;
		default:	/* 7 */
			out(0xff1f, 0xfeff); /* cpu2 reset */
			printf ("(memory cpu2)\n");
			if (cpu2_pproc != NULL)
				psignal (cpu2_pproc, SIGINT);
			scr = inb(SCR);
			outb(SCR, scr&0xf7);
			outb(SCR, scr);
			break;
	}
	evi();
}
#endif
 
/*---------------------------------------------------------------------------*/
/*
 *nvi
 * Nichtvektorisierter Interrupt
 * Eine NVI Quelle ist nicht vorgesehen, es erfolgt Ausgabe der
 * U8000 Register und Panic
 */
/*---------------------------------------------------------------------------*/
nvint(state)
register struct state *state;
{
	evi();
	prstate (state);
	panic ("Nonvectored interrupt");
}
 
/*---------------------------------------------------------------------------*/
/*
 *unexint
 * nichtvorhandene vektorisierte Interrupts
 * Tritt ein VI mit einem nicht im System vorhandenen Vektor auf,
 * werden die Register ausgegeben und es erfolgt Panic
 */
/*---------------------------------------------------------------------------*/
unexint(state)
register struct state *state;
{
	last_int_serv = UNEXINT;
	prstate (state);
	printf ("ID = %x -- ", eventid);
	panic ("Unexpected interrupt");
	evi();
}

/*--------------------------------------------------------------------------*/
/*spurint
 * nichtvorhandene vektorisierte Interrupts
 */
/*--------------------------------------------------------------------------*/
spurint(state)
register struct state *state;
{
	evi();
#ifdef WEGA
	printf("WARNING: spurious int\n");
#endif
}

/*---------------------------------------------------------------------------*/
/*
 *stepint
 * VI fuer die Step (Trace) Funktion
 * Dieser Interrupt dient der schrittweisen Abarbeitung von zu testenden
 * Programmen. Dieser Interrupt wird in der Procedure GO_INT in event.s
 * aktiviert.
 */
/*---------------------------------------------------------------------------*/
stepint(state)
register struct state *state;
{
	register struct state *u_state;
 
	last_int_serv = STEPINT;
	resctc();
	evi();
	u_state = u.u_state;
	if (SYSMODE(ps) == 0 || (u_state->s_ps & TRPBIT)) {
		u_state->s_ps &= ~TBIT;
		u.u_trace &= ~1;
		psignal (u.u_procp, SIGTRAP);
	}
	else {
		if (u_state->s_ps & EPUBIT)
			u.u_fpflag |= FPSTEP;
		else {
			if (SYSMODE(ps))
				debug(state);
			u_state->s_ps |= TBIT;
		}
	}
}

/*---------------------------------------------------------------------------*/
/*
 *profint
 */
/*---------------------------------------------------------------------------*/
profint(state)
register struct state *state;
{ 
	last_int_serv = PROFINT;
}

/*---------------------------------------------------------------------------*/
struct iostat hpstat[NHPSTAT];	/* what the disks have done (sys/iobuf.h)	*/
union iobusy hpbusy;		/* the drives with a command at work		*/

/*---------------------------------------------------------------------------*/
/*
 *resctc
 * CTC der Step Funktion zuruecksetzen, reti
 */
resctc()
{
	if (hpcpu == 0)
		outb(STEPCTC, 3);
	reti0();
}

/*---------------------------------------------------------------------------*/
/*
 *clokint
 * Clock Interrupt Service Routine
 * Aufgaben bei jedem Int:
 *	reti an Interrupt Quelle
 *	Realisierung von Callouts
 *	 Timeout Zeiten decrementieren
 *	 bei abgelaufenen Zeiten Callout Routinen ausfuehren
 *	Laufzeit des aktuellen Prozesses unterteilt in User
 *	 und System Zeit incrementieren
 *	Profile incrementieren
 *	Systemzeit (und Datum) incrementieren
 *
 * jede Sekunde:
 *	Prozesswechsel anfordern
 *	Sekundenprozesse wecken
 *	Alarmzeiten der Prozesse decrementieren, bei Ablauf Alarm
 *	 Signalsenden
 *	Prozess Prioritaeten neu berechnen
 *	Scheduler aktivieren, falls erforderlich
 */
/*---------------------------------------------------------------------------*/
clokint(state)
register struct state *state;
{
	register struct callo *p1, *p2;
	struct proc *pp;
	int b;
	int a;
	extern unsigned waitloc;
	static int inclock = 0;
	struct rq *rq;
	long cpu;

	last_int_serv = CLOCKINT;
	if (hpcpu) {
		CIORETI;
	}
	reti0();
	reti1();
	lifetime++;
	lbolt++;
	/*
	 * a tick for each disk at work; nearly always there is none. No loop:
	 * the addresses are fixed, and there is no register left (NHPSTAT is 8)
	 */
	if (hpbusy.io_any[0]) {
		if (hpbusy.io_drive[0])
			hpstat[0].io_ticks++;
		if (hpbusy.io_drive[1])
			hpstat[1].io_ticks++;
		if (hpbusy.io_drive[2])
			hpstat[2].io_ticks++;
		if (hpbusy.io_drive[3])
			hpstat[3].io_ticks++;
	}
	if (hpbusy.io_any[1]) {
		if (hpbusy.io_drive[4])
			hpstat[4].io_ticks++;
		if (hpbusy.io_drive[5])
			hpstat[5].io_ticks++;
		if (hpbusy.io_drive[6])
			hpstat[6].io_ticks++;
		if (hpbusy.io_drive[7])
			hpstat[7].io_ticks++;
	}
	if (inclock)
		return;
	inclock++;
 
	/*
	 * callouts (timeouts)
	 * wenn keine vorhanden, schnell weiter
	 * sonst erste Zeit aktualisieren
	 */
 
	if(callout[0].c_func == NULL)
		goto out;
	p2 = &callout[0];
	while(p2->c_time<=0 && p2->c_func!=NULL)
		p2++;
	p2->c_time--;

	/*
	 * callout Routinen bei abgelaufener Zeit ausfuehren
	 * und aus Callout (Timeout) Tabelle streichen
	 */

	if(callout[0].c_time <= 0) {
		p1 = &callout[0];
		while(p1->c_func != 0 && p1->c_time <= 0) {
			(*p1->c_func)(p1->c_arg);
			p1++;
		}
		p2 = &callout[0];
		while(p2->c_func = p1->c_func) {
			p2->c_time = p1->c_time;
			p2->c_arg = p1->c_arg;
			p1++;
			p2++;
		}
	}

	/*
	 * Laufzeit aktueller Prozess incrementieren
	 * Profile
	 * Systemzeit und Datum
	 */
 
out:
	inclock = 0;
#ifdef INET
	evi();		/* the rest is only of this interrupt; with the interrupts off a line at 19200 baud lost characters (issue #906) */
#endif
	if (SYSMODE(ps) == 0) {
		u.u_utime++;
		a = CPU_USER;
		if(u.u_prof[0].pr_scale) {
			saddr_t upc;
			unsigned i;
			unsigned seg;

			if (u.u_segmented) {
				for (i = 0; i < u.u_nprof; i++) {
					seg = (pcseg & MASKSEG) >> 8;
					if (((unsigned char)u.u_pr_segno[i] | 0) == seg) {	/* | 0: odd form, for the register */
						upc.left = pcseg;
						upc.right = pc;
						addupc (upc.l, &u.u_prof[i], 1);
						break;
					}
				}
			}
			else {
				upc.left = pcseg;
				upc.right = pc;
				addupc (upc.l, &u.u_prof[0], 1);
			}
		}
	} else {
		if ((((long)((pcseg&MASKSEG)) <<16) | (long)pc) == (long)&waitloc) {
			u.u_stime++;
			a = CPU_IDLE;
			if (syswait.iowait)
				sysinfo.wait[W_IO]++;
			if (syswait.swap)
				sysinfo.wait[W_SWAP]++;
			if (syswait.physio)
				sysinfo.wait[W_PIO]++;
		}
		else {
			u.u_stime++;
			a = CPU_KERNAL;
		}
	}
	sysinfo.cpu[a]++;

	pp = u.u_procp;
	if(pp->p_stat == SRUN) {
		u.u_mem += (unsigned)pp->p_size;
		if (pp->p_textp) {
			b = pp->p_textp->x_ccount;
			if (b == 0)
				b++;
			u.u_mem += pp->p_textp->x_size / b;
		}
	}
	if(++pp->p_cpu == 0)
		pp->p_cpu--;
	if (pp->p_pid) {
		rq = pp->p_rqh;
		rq->rq_cpu++;
		if (rq->rq_cpu > 32000)
			rq->rq_cpu--;
	}
	if(lbolt >= HZ) {
		lbolt -= HZ;
		time++;
		evi();
 
	/*
	 * Prozesswechsel fordern
	 * Sekundenprozesse wecken (lightning bolt time-out)
	 */
 
		runrun++;
		wakeup((caddr_t)&lbolt);
 
	/*
	 * Prozesszeiten incrementieren
	 * Alarm Funktion
	 * Prioritaeten neu festlegen
	 */
 
		for(pp = &proc[0]; pp < &proc[Nproc]; pp++)
		if (pp->p_stat && pp->p_stat<SZOMB) {
			if(pp->p_time != 127)
				pp->p_time++;
			if(pp->p_clktim)
				if(--pp->p_clktim == 0)
					psignal(pp, SIGALRM);
			b = (pp->p_cpu & 0377)*SCHMAG + pp->p_nice - NZERO;
			if(b < 0)
				b = 0;
			else if(b > 255)
				b = 255;
			pp->p_cpu = b;
			if(pp->p_pri >= PUSER)
				setpri(pp);
		}
		for (rq = &run_q[1]; rq != 0; rq = rq->rq_nxt) {
			cpu = rq->rq_cpu*SCHMAG;
			if (cpu < 0)
				cpu = 0;
			else if (cpu > 32000)
				cpu = 32000;
			rq->rq_cpu = cpu;
		}
 
	/* Scheduler aktivieren */
 
		if(runin!=0) {
			runin = 0;
			wakeup((caddr_t)&runin);
		}
	}
}
 
#ifdef ZEUS
/*---------------------------------------------------------------------------*/
/*
 *ct1int, ct3int
 * die Zaehler 1 und 3 der CIO geben keinen Interrupt
 */
/*---------------------------------------------------------------------------*/
ct1int(state)
register struct state *state;
{
	panic ("CT1 CIO interrupt -- should not happen");
}

ct3int(state)
register struct state *state;
{
	panic ("CT3 CIO interrupt -- should not happen");
}

/*---------------------------------------------------------------------------*/
/*
 *cerrint
 * Fehler Interrupt der CIO: zaehlen
 */
/*---------------------------------------------------------------------------*/
cerrint(state)
register struct state *state;
{
	cerrcnt++;
	CIORETI;
}
#endif
 
/*---------------------------------------------------------------------------*/
/*
 *evntret
 * Austritt aus allen Interrupts und Traps
 * wenn Signal an aktuellen Prozess vorhanden, an Prozess senden
 * Prioritaet des aktuellen Prozesses neu festlegen
 * wenn Prozesswechsel gefordert, Prozesswechsel ausfuehren
 * Profile des aktuellen Prozesses (korrigieren)
 */
/*---------------------------------------------------------------------------*/
evntret(state)
register struct state *state;
{
	if (SYSMODE(ps))
		return;
	else {
		evi();
		if (u.u_procp->p_sig) {
			if (issig())
				psig();
		}
		if (runrun) {
			curpri = setpri(u.u_procp);
			if (runrun) {
				sysinfo.preempt++;
				qswtch();
			}
			else
				printf ("runrun cleared\n");
		}
		setscr();
		dvi();
		if (u.u_segmented)
			ps |= SEGFCW;
		else
			ps &= ~SEGFCW;

		if(u.u_prof[0].pr_scale) {
			saddr_t upc;
			unsigned i;
			unsigned seg;

			if (u.u_segmented) {
				for (i = 0; i < u.u_nprof; i++) {
					seg = (pcseg & MASKSEG) >> 8;
					if (((unsigned char)u.u_pr_segno[i] | 0) == seg) {	/* | 0: odd form, for the register */
						upc.left = pcseg;
						upc.right = pc;
						addupc (upc.l, &u.u_prof[i], (int)(u.u_stime-u.u_syst));
						break;
					}
				}
			}
			else {
				upc.left = pcseg;
				upc.right = pc;
				addupc (upc.l, &u.u_prof[0], (int)(u.u_stime-u.u_syst));
			}
		}
	}
}
