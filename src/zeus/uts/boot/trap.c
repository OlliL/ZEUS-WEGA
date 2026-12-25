/*
 * the traps of the boot program (ZEUS 3.21): each one ends it
 */
char	trapwstr[] = "@[$]trap.c		Rev : 4.1	08/22/84 14:45:58";

/* what event.s puts on the stack */
struct regs {
	int	r_r[16];
	int	r_id;
	int	r_fcw;
	int	r_pcseg;
	int	r_pcoff;
};

unimins(rp)
register struct regs *rp;
{
	dump(rp);
	panic("Unimplemented instruction");
}

privins(rp)
register struct regs *rp;
{
	dump(rp);
	panic("Privileged instruction");
}

syscall(rp)
register struct regs *rp;
{
	dump(rp);
	panic("System call");
}

segvio(rp)
register struct regs *rp;
{
	dump(rp);
	panic("Segmentation violation");
}

nmint(rp)
register struct regs *rp;
{
	dump(rp);
	panic("Nonmaskable interrupt");
}

nvint(rp)
register struct regs *rp;
{
	dump(rp);
	panic("Nonvectored interrupt");
}

unexint(rp)
register struct regs *rp;
{
	dump(rp);
	panic("Unexpected interrupt");
}

dump(rp)
register struct regs *rp;
{
	register i;

	printf("\neventid = 0x%x, fcw = 0x%x, pcseg = 0x%x, pcoff = 0x%x\n",
		rp->r_id, rp->r_fcw, rp->r_pcseg, rp->r_pcoff);
	for (i = 0; i < 16; i++)
		printf("r%d=0x%x ", i, rp->r_r[i]);
	putchar('\n');
}

panic(s)
register char *s;
{
	printf("Boot: %s\n", s);
	for (;;)
		;
}
