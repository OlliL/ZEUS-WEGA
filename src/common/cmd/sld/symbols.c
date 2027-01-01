/*
 * symbols.c - part of sld (WEGA 3.1), reconstructed from /bin/sld; the code range is in tools/module_ranges.txt.
 */

#include <stdio.h>
#include "ld.h"

static char sccsid[] = "@[$]symbols.c\t3.5  08/30/84 09:18:13 - Zilog Inc";

/* read_entry_hdr: read the header of an entry of the symbol table (0x6684..0x6800 of /bin/sld) */
read_entry_hdr()
{
	register int i;
	register int result;
	register char *q;
	int cnt;
	struct ssym r;

	mget(&r, 14);
	cursym.svalue = r.ssval;
	cursym.stype = r.sstyp;
	cursym.sseg = r.ssseg & 0xff;
	for (i = 0; i < 8; i++)
		cursym.sname[i] = r.ssnam[i];
	if (swapflg)
		swap_pair(&cursym);
	result = 0;
	if (cursym.sname[0] & 0x80) {
		cnt = cursym.sname[0] & 0x7f;
		q = lnbuf;
		for (i = 8; i < cnt; i += 14) {
			mget(q, 14);
			q += 14;
			result++;
		}
	}
	cursym.svalue &= 0xff00ffffL;
	cursym.stype &= ~0x40;
	return result;
}

/* ldrsym: define a symbol of the linker: _etext (type 0x22), _edata (0x23), _end (0x24): the end of the last text, data and bss, _stkseg (0x21):
   the segment of the stack. Without data _edata is the end of the text, without bss _end is the end of the data. */
int ldrsym(a, c)
struct symbol *a;
char c;
{
	register struct symbol *p;
	register struct p2seg *q;
	unsigned off;

	p = a;
	if (!p)
		return;
	if (p->stype != 0x20 || p->svalue != 0) {
		if (put_name(p->sname) < 8)
			putc('\t', stderr);
		putc(' ', stderr);
		error(1, "-- Multiply defined");
		return;
	}
	p->stype = c;
	if (c == 0x21) {
		p->sseg = stksegn;
		p->svalue = (long)stksegn << 24;
		return;
	}
	q = 0;
	if (c == 0x24 && (q = lastb) != 0)
		off = q->borig + q->s_bss;
	else if (c != 0x22 && (q = lastd) != 0)
		off = q->dorig + q->s_data;
	else if ((q = lastt) != 0)
		off = q->torig + q->s_code;
	else {
		p->svalue = 0;
		p->sseg = 0;
		return;
	}
	p->svalue = SEGADDR(q, off);
	p->sseg = q->segidx;
}

/* mkfsym: make the file symbol of a symbol (0x6a08..0x6a58 of /bin/sld) */
mkfsym(s)
char *s;
{
	if (sflag)
		return;
	if (xflag)
		return;
	unpack_run(s, cursym.sname);
	cursym.stype = 0x1f;
	cursym.svalue = 0;
	cursym.sseg = 0;
	map_sym();
	put_sym(&soutb, &cursym);
}

/* lookup_name: look up a name in the hash table of symbols (0x6a58..0x6b5a of /bin/sld) */
struct symbol **lookup_name()
{
	register struct symbol **slot;
	register char *cur;
	register char *rec;
	int h;
	int flag;
	char *start;
	char *end;

	h = 0;
	cur = cursym.sname;
	start = cur;
	end = lnbuf;
	if (*cur & 0x80) {
		start++;
		if (nlflag == 0)
			end++;
		else
			end = cursym.sname + (*cur & 0x7f);
	}
	for (cur = start; cur < end; cur++)
		h = h * 2 + *cur;
	slot = &hshtab[(h & 0x7fff) % 0x0ffa + 2];
	while (*slot) {
		rec = (*slot)->sname;
		flag = 0;
		if (nlflag == 0)
			goto l1;
		cur = cursym.sname;
		goto l2;
l1:
		cur = start;
		if (*rec & 0x80)
			rec++;
l2:
		while (cur < end) {
			if (*cur++ != *rec++) {
				flag = 1;
				break;
			}
		}
		if (!flag)
			break;
		slot++;
		if (slot >= &hshtab[NHASH])
			slot = hshtab;
	}
	return slot;
}

/* slookup: look up a symbol by name (packs the name first) (0x6b5a..0x6b84 of /bin/sld) */
struct symbol **slookup(p)
char *p;
{
	cp8c(p, cursym.sname);
	cursym.stype = 0x20;
	cursym.svalue = 0;
	return(lookup_name());
}

/* pslookup: look up a symbol by a name already packed (0x6b84..0x6bae of /bin/sld) */
struct symbol **pslookup(p)
char *p;
{
	unpack_run(p, cursym.sname);
	cursym.stype = 0x20;
	cursym.svalue = 0;
	return(lookup_name());
}

/* enter: enter a symbol into the symbol table (0x6bae..0x6c6a of /bin/sld) */
enter(hp)
struct symbol **hp;
{
	register struct symbol *sp;
	register int n;

	if (*hp == 0) {
		n = cursym.sname[0] & 0x80 ? ((cursym.sname[0] & 0x7f) + 5) / 14 : 0;	/* entries for a long name */
		if (symindex + n >= NSYMB)
			error(2, "Symbol table overflow");
		if (symindex + n >= nsym)
			error(2, "Symbol table overflow --try -As option");
		symhash[symindex] = hp;
		*hp = lastsym = sp = table16_entry(symindex++);
		for (n = unpack_run(cursym.sname, sp->sname); n; n--) {
			symhash[symindex] = 0;
			symindex++;
		}
		sp->stype = cursym.stype;
		sp->svalue = cursym.svalue;
		sp->sseg = cursym.sseg;
		return 1;
	}
	lastsym = *hp;
	return 0;
}

/* map_sym: map a symbol of the object to its entry in the symbol table (0x6c6a..0x6da8 of /bin/sld) */
map_sym()
{
	register struct p1seg *p;
	register struct p2seg *q;
	unsigned off;
	int i;

	off = cursym.svalue;
	i = fblk + cursym.sseg;
	switch (cursym.stype) {
	case 0x1f:
		for (; i < nblk; i++)
			if (get_block(i)->s_code)
				break;
		if (i >= nblk) {
			cursym.sseg = 0;
			cursym.svalue = 0;
			return;
		}
	case 2:
	case 0x22:
		p = obj_block(i);
		q = p->ncode;
		off += p->ctrel + p->ncoff + q->torig;
		break;
	case 3:
	case 0x23:
		p = obj_block(i);
		q = p->ndata;
		off += p->cdrel + p->ndoff + q->dorig;
		break;
	case 4:
	case 0x24:
		p = obj_block(i);
		q = p->nbss;
		off += p->cbrel + p->nboff + q->borig;
		break;
	default:
		if (cursym.stype != 0x20 && cursym.stype & 0x20)
			cursym.stype = 0x21;
		cursym.sseg = 0;		/* no segment */
		return;
	}
	cursym.svalue = SEGADDR(q, off);
	cursym.sseg = q->segidx;
}

/* obj_block: the block i, one of the object that is read */
struct p1seg *obj_block(i)
int i;
{
	if (i < fblk || i >= nblk)
		error(2, "bad segment number in object");
	return get_block(i);
}

/* symreloc: relocate the value of cursym by the text, data or bss relocation of the object (0x6da8..0x6e1a of /bin/sld) */
symreloc()
{
	switch (cursym.stype) {
	case 2:
	case 0x22:
		cursym.svalue = (unsigned)((unsigned)cursym.svalue + ctrel);
		return;
	case 3:
	case 0x23:
		cursym.svalue = (unsigned)((unsigned)cursym.svalue + cdrel);
		return;
	case 4:
	case 0x24:
		cursym.svalue = (unsigned)((unsigned)cursym.svalue + cbrel);
		return;
	case 0x20:
		return;
	}
	if (cursym.stype & 0x20)
		cursym.stype = 0x21;
}

/* put_sym: write one symbol to the symbol output (0x6e1a..0x6efe of /bin/sld) */
put_sym(a, b)
struct buf *a;
struct symbol *b;
{
	char cnt;
	struct ssym r;
	register char *q;
	register int k;
	register int i;

	r.ssval = b->svalue;
	r.sstyp = b->stype;
	r.ssseg = b->sseg;
	for (i = 0; i < 8; i++)
		r.ssnam[i] = b->sname[i];
	if (swapflg)
		swap_pair(&r.ssval);
	mput(a, &r, 14);
	nwsym++;
	if (b->sname[0] & 0x80) {
		q = (char *)(b + 1);
		cnt = (b->sname[0] & 0x7f) - 8;
		k = 1;
		while (cnt > 0) {
			mput(a, q, 14);
			nwsym++;
			q += 14;
			k++;
			cnt -= 14;
		}
		return k;
	}
	return 1;
}

/* put_all: write all symbols of the table (0x6efe..0x6f46 of /bin/sld) */
put_all()
{
	register struct symbol *p;
	register struct symbol *end;

	p = table16_entry(0);
	end = table16_entry(symindex);
	while (p < end) {
		p->stype |= 0x40;
		put_sym(&toutb, p);
		p->stype &= ~0x40;
		p = next_entry(p);
	}
}

/* chk_ranlib: check an archive member against the ranlib table (0x6f46..0x6fd0 of /bin/sld) */
chk_ranlib(p, n)
struct rlent *p;
int n;
{
	struct rlent *e;
	char *q;
	struct symbol *q2;

	q = (char *)p;
	for (e = p + n; p < e; p++) {
		if ((char *)p >= q) {
			if ((p->rname[0] & 0x80) != 0)
				q = p->rname + (p->rname[0] & 0x7f);
			q2 = *pslookup(p->rname);
			if (q2 == 0)
				continue;
			if (q2->stype != 0x20)
				warn_sym_redef((struct symbol *)0, q2);
		}
	}
}

/* table16_entry: address of entry x of the symbol table, error beyond nsym (0x6fd0..0x6ffe of /bin/sld) */
struct symbol *table16_entry(x)
unsigned x;
{
	if (x <= nsym)			/* nsym: the end of the table */
		return symtab + x;
	error(2, "Symbol table overflow --try -As option");
}

/* symtab_alloc: allocate the symbol table (0x6ffe..0x702a of /bin/sld) */
symtab_alloc(a)
int a;
{
	symtab = (struct symbol *) calloc(a, 16);
	if (!symtab)
		error(2, "malloc unable to allocate enough memory for symbol table");
}

/* resize_symtab: change the size of the symbol table; the entries made by -u and -e move along */
resize_symtab(a)
int a;
{
	register int i;
	int k;

	if (symindex >= a)
		error(2, "Symbol table size specification is too small");
	k = entrypt ? entrypt - symtab : -1;
	symtab = (struct symbol *) realloc(symtab, a << 4);
	if (!symtab)
		error(2, "realloc unable to allocate enough memory for symbol table");
	for (i = 0; i < symindex; i++)
		if (symhash[i])
			*symhash[i] = symtab + i;
	if (k >= 0)
		entrypt = symtab + k;
	nsym = a;
}

/* next_entry: next entry of the symbol table (a long name occupies several entries) (0x705e..0x70ce of /bin/sld) */
struct symbol *next_entry(p)
register struct symbol *p;
{
	register int b;

	b = p->sname[0];
	if (b & 0x80)
		p += ((b & 0x7f) - 9) / 14 + 1;
	p++;
	if (p >= symtab && p <= symtab + nsym)
		return p;
	error(2, "Error in stepsym");
}

/* index16: index of an entry of the symbol table (byte offset / 16) (0x70ce..0x7112 of /bin/sld) */
int index16(x)
struct symbol *x;
{
	if (symtab <= x && symtab + nsym > x)
		return ((int)x - (int)symtab) >> 4;
	error(2, "Error in getindex");
}

/* ensure_buf: make sure the ranlib buffer is large enough (0x7112..0x7186 of /bin/sld) */
long ensure_buf(n)
unsigned long n;
{
	if (rlsize < n) {
		if (n > 0xffff)
			error(2, "ranlib table of contents too large");
		if (rlsize != 0)
			free(rlbuf);
		rlbuf = calloc(1, (int)n);
		if (rlbuf == 0)
			error(2, "malloc unable to allocate enough memory for ranlib contents");
		rlsize = (unsigned)n;
	}
	return rlbuf;
}

unsigned rlsize = 0;
