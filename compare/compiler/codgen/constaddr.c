/* objects at constant addresses: read, write, read-modify-write, members, initializers (the host port of codgen died in
   oregfix, 2026-12-24; issue #149) */
struct s { int a, b; long c; int d[4]; };
int *p1 = (int *) 0x8000;
int *p2 = &((int *) 0x8000)[3];
int *p3 = &((int *) 0x4000)[3];

f1(i)
{
	((unsigned *) 0x8000)[1] ^= 1;
	((unsigned *) 0x4000)[1] |= 1;
	((char *) 0x8000)[3] &= 7;
	((long *) 0x8000)[2] += 5;
	((unsigned *) 0x8000)[300] += i;
	((unsigned *) 0x8000)[i] ^= i;
	((int *) 0x100)[2]++;
	((int *) 0x8000)[2] <<= 3;
	((int *) 0x8000)[1] = ~((int *) 0x8000)[1];
	((int *) 0x8000)[2] /= 3;
}

f2(a, b)
{
	register int i;

	for (i = 0; i < a; i++)
		((int *) 0x9000)[4] -= b;
	while (((int *) 0xfff0)[1] == 0)
		;
	return ((int *) 0x9000)[4];
}

f3(i)
{
	((struct s *) 0x8000)->b |= 2;
	((struct s *) 0x8000)[1].a--;
	((struct s *) 0x8000)[1].c = 5;
	((struct s *) 0x4000)->d[i] ^= 3;
	return ((struct s *) 0xfff0)->b;
}

f4()
{
	((int **) 0x8000)[1][2] += 5;
	((unsigned *) 0)[1] ^= 1;
	return !((int *) 0x8000)[1] || ((int *) 0x8000)[2] && --((int *) 0x8000)[3];
}

f5(i)	/* the last one: behind gopt codgen stops here, no table entry for op "=" (issue #707) */
{
	((int *) 0x8000)[2] *= i;
}
