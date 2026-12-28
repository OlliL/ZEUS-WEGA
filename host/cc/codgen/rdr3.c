/*
 * rdr3.c - the readers: numbers and trees of the intermediate file, the symbol table file and the data file
 */
#include "mfile3"

extern int firstsect;
extern long gasciibytes;
extern int gnumbytes;
extern int gnumcount;
extern long gsymbytes;
extern long nasciibytes;
extern int nglob;
extern int nmembytes;
extern int nmems;
extern int nnumbytes;
extern int nnums;
extern long nsymbytes;
extern int nsyms;
extern int numtab[];
extern int stflag;
extern long symbase;
extern struct tagent tagtab[];
static char sccsid[] __attribute__((unused)) = "@(#)rdr3.c\t1.2  8/28/84 - Zilog Inc";
/*
 * The symbol table file is written by cparse of the Z8000: big endian, 16 bit words, 32 bit longs, records of 22 bytes. It is read
 * field by field (the host struct sym has another size and byte order).
 */
int
rd16(FILE *f)
{
	int h = getc(f);

	return (short)(h << 8 | getc(f));
}

long
rd32(FILE *f)
{
	long h = rd16(f);

	return (int32_t)((uint32_t)(h & 0xFFFF) << 16 | (rd16(f) & 0xFFFF));
}

/* a record of the symbol table file (22 bytes, big endian) into a symbol */
static void
symdecode(struct sym *q, const unsigned char *r)
{
#define W16(o)	((short)(r[o] << 8 | r[(o) + 1]))
#define W32(o)	((int32_t)((uint32_t)r[o] << 24 | (uint32_t)r[(o) + 1] << 16 | (uint32_t)r[(o) + 2] << 8 | r[(o) + 3]))
	q->nameoff = W16(0);
	q->stype = (unsigned)W16(2) & 0xFFFF;
	q->sclass = (char)r[4];
	q->sbyte5 = (char)r[5];
	q->sx6 = W16(6);
	q->soffset = W32(8);
	q->ssize = W32(12);
	q->sflags = W16(16);
	q->sx12 = W16(18);
	q->sx14 = W16(20);
#undef W16
#undef W32
}

/* host: n symbol records of 22 bytes; the number of the records read */
static int
rdsyms22(struct sym *tab, int n, FILE *f)
{
	int x;
	unsigned char rec[22];

	for (x = 0; x < n; x++) {
		if (fread(rec, 22, 1, f) != 1)
			break;
		symdecode(&tab[x], rec);
	}
	return x;
}

#include "../mip/rdr"

/* copy a section of the data file to the output */
int
rddata(void)
{
	long n;
	int got, chunk;
	char buf[512];

	n = rdin2(10, dfile);
	if (getc(dfile) != '\n')
		cerror("data file format error\n");
	for (; n > 0; ) {
		if (n > 0x200) {
			chunk = 0x200;
			n -= 0x200;
		} else {
			chunk = (int)n;
			n = 0;
		}
		got = fread(buf, 1, chunk, dfile);
		if (got != chunk)
			return 0;
		got = fwrite(buf, 1, chunk, stdout);
		if (got != chunk)
			return 0;
	}
	return 1;
}

/* a leaf of the tree from the file */
void
mapnm(NODE *p)
{
	int n, t, ot;
	NODE *m;
	long ofs;

	if (p == 0)		/* gswitch passes the word lval of a REG node as a pointer: the original reads address 0, which is no NAME */
		return;
	if (eflag > 1)
		printf("mapnm, p->in.op=%d, p->tn.rval=%d\n", p->in.op, p->tn.rval);
	if (p->in.op == NAME && p->tn.rval >= 0) {
		mapsym(p);
		if (p->in.sname->sclass == REGISTER) {
			if (rflag) {
				n = p->in.sname->sbyte5;
				t = p->in.sname->stype;
				if (t == FLOAT || t == DOUBLE)
#ifdef SEG
					n -= 13;
#else
					n -= 12;
#endif
				else
					n -= 7;
			}
			if (rflag && regvar[n].sym != p->in.sname)
				p->in.sname->sclass = regvar[n].rcls;
			else {
				n = p->in.sname->sbyte5;
				if (!rflag)
					n = getreg(rclass(p->in.type, n), n, RJAM, p->in.sname);
				p->in.op = REG;
				p->tn.rval = n;
				p->tn.lval = 0;
			}
		}
		if (eflag > 1)
			printf("mapnm, p->in.sname = %d, p->global=%d\n", (int)(long)p->in.sname, SFISGLOBAL(p->in.sname->sflags));
		return;
	}
	if (p->in.op == ICON) {
		if (p->in.sname == fpsym1 || p->in.sname == fpsym2 || p->in.sname == symtab0)
			return;
	} else if (p->in.op == TEMP) {
		fixtemp(p);
		return;
	} else if (p->in.op == FLD) {
		m = p->in.right;
		mapsym(m);
		mapnm(p->in.left);
		ot = p->in.left->in.type;
		fixfld(p);
		ofs = m->in.sname->soffset / SZINT * (SZINT / SZCHAR);
		p->tn.rval = PKFIELD(m->in.sname->sclass & 0x3F, m->in.sname->soffset % SZINT);
		if (p->in.left->in.op == NAME)
			p->in.left->tn.lval += ofs;
		else if (ofs != 0) {
			t = INCREF(m->in.sname->stype);
			p->in.left->in.type = t;
			if (!ISPTR(ot) && p->in.left->in.op == UNARY MUL) {
				p->in.left->in.op = FREE;
				p->in.left = clocal(makeblock(PLUS, p->in.left->in.left, bcon(ofs << 3), t));
			} else
				p->in.left = clocal(makeblock(PLUS, p->in.left, bcon(ofs << 3), t));
			p->in.left = buildstar(UNARY MUL, p->in.left, 0);
		}
		m->in.op = FREE;
		return;
	}
	p->in.sname = 0;
}

/* the first entries of the symbol table */
void
mkhash(void)
{
	symtab = (struct sym *)getmem(3 * sizeof (struct sym));	/* 0x42 bytes in the original */
	symtab0 = symtab;
	fpsym1 = symtab + 1;	/* +0x16 */
	fpsym2 = symtab + 2;	/* +0x2C */
	symtab->nameoff = 0;
	symtab[1].nameoff = 5;
	symtab[2].nameoff = 9;
}
