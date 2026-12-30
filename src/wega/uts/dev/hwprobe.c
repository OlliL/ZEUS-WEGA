/* hwprobe.c: what hardware is there, looked up once at the start: hwopt, which getsw (system call 67) gives as c_spare1 */

#define	HWCLOCK	01		/* a clock module: clock/ */
#define	HWCPU2	02		/* the card of the second CPU */
/*	HWTIME	04		   the time at the start came from the clock module: iinit in main.c */
#define	CPU2RAM	0x700000L	/* its memory, physical (RAMSTART in cpu2.c) */

int	hwopt = 0;

hwprobe()
{
	char old, new;

	if (u130fnd() || r421fnd())
		hwopt |= HWCLOCK;
	new = 0;
	if (fpbyte(CPU2RAM, &old) == 0 && spbyte(CPU2RAM, 0x19) == 0
	    && fpbyte(CPU2RAM, &new) == 0 && new == 0x19) {
		spbyte(CPU2RAM, old);
		hwopt |= HWCPU2;
	}
}
