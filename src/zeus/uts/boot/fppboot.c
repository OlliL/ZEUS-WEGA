/*
 * the floating point board: load its microcode and try its instructions (the boot program of ZEUS 3.21)
 */
char	fppwstr[] = "@[$]fppboot.c	4.1  08/22/84 14:41:55 - Zilog Inc ";

/* registers of the board */
#define	FPPCMD	0x2000
#define	FPPDATA	0x2002
#define	FPPRUN	0x2004
#define	FPPTEST	0x2006
#define	FPPRST	0x200e

extern int fppins[];		/* fpp.s: the instruction to try */

/* not used */
bozo1()
{
	printf("BOZO1\n");
}

bozo2()
{
	printf("BOZO2\n");
}

bozo3()
{
	printf("BOZO3\n");
}

bozo4()
{
	printf("BOZO4\n");
}

bozo5()
{
	printf("BOZO5\n");
}

/* is there a board? */
fppthere()
{
	int out1, in1;

	out1 = 0xc55c;
	out(FPPRST, 0);
	out(FPPCMD, 0);
	out(FPPDATA, out1);
	out(FPPRST, 0);
	out(FPPCMD, 0);
	in1 = in(FPPDATA);
	out(FPPRST, 0);
	return(out1 == in1);
}

fppload(fd)
{
	epaon();
	fppcode(fd);
	fpptest();
}

fppcode(fd)
{
	out(FPPCMD, 0);
	fppcopy(fd);
	out(FPPRUN, 0);
}

fppcopy(fd)
{
	int w, n;

	n = 0;
	while (getw(fd, &w) == 0) {
		out(FPPDATA, w);
		n++;
	}
	printf("(%d/0x%x)", n, n);
}

fpptest()
{
	int n;

	out(FPPCMD, 0);
	fppinit(FPPTEST, 4);
	out(FPPRUN, 0);
	fppwait();
	out(FPPCMD, 0);
	fppldst();
	out(FPPCMD, 0);
	n = fppops(FPPTEST);
	out(FPPRUN, 0);
	printf("+(%d/0x%x)", n, n);
}

/* the loads and stores, with every register */
fppldst()
{
	fppins[0] = 0x0f5c;
	fppins[1] = 0;
	fppregs(2);
	fppins[0] = 0x0f54;
	fppins[1] = 0;
	fppregs(2);
	fppins[0] = 0x8f00;
	fppins[1] = 0x0500;
	fppregs(2);
	fppins[0] = 0x8f08;
	fppins[1] = 0x0500;
	fppregs(2);
	fppins[0] = 0x8e04;
	fppins[1] = 0;
	fppregs(2);
	fppins[0] = 0x8e08;
	fppins[1] = 0;
	fppregs(2);
	fppins[0] = 0x8e00;
	fppins[1] = 0;
	fppregs(2);
	fppins[0] = 0x8e0c;
	fppins[1] = 0;
	fppregs(2);
	fppins[0] = 0x0f5f;
	fppins[1] = 0;
	fppregs(1);
	fppins[0] = 0x0f57;
	fppins[1] = 0;
	fppregs(1);
	fppins[0] = 0x8f03;
	fppins[1] = 0x0500;
	fppregs(1);
	fppins[0] = 0x8f0b;
	fppins[1] = 0x0500;
	fppregs(1);
	fppins[0] = 0x8e07;
	fppins[1] = 0;
	fppregs(1);
	fppins[0] = 0x8e0b;
	fppins[1] = 0;
	fppregs(1);
	fppins[0] = 0x8e03;
	fppins[1] = 0;
	fppregs(1);
	fppins[0] = 0x8e0f;
	fppins[1] = 0;
	fppregs(1);
}

fppregs(n)
{
	int i, j, buf;

	i = 0;
	fppins[1] &= 0xff0f;
	fppins[1] -= 0x10;
	do {
		fppins[1] += 0x10;
		j = 0;
		fppins[1] &= 0x3fff;
		fppins[1] -= 0x4000;
		do {
			fppins[1] += 0x4000;
			fppexec(FPPTEST, n, &buf);
			j++;
		} while (j < 4);
		i++;
	} while (i < 16);
}
