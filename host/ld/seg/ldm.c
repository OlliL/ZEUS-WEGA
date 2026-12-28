/*
 * ldm.c - part of sld: the options of the memory layout (-M, -R, -Ms) and the layout: which section goes into which segment
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <stdarg.h>
#include <errno.h>
#include <ctype.h>
#include <sys/stat.h>
#include "ld.h"

static char sccsid[] __attribute__((unused)) = "@[$]ldm.c\t3.11  01/21/85 11:03:38 - Zilog Inc";

static char resv[128];		/* the segments of -R */
static char used[128];		/* the segment numbers given out */

/* number: the value of the number s (0x...: hexadecimal, 0...: octal) into *vp; 0 when it is none or has more than 16 bits */
int16_t number(char *s, uint16_t *vp)
{
	register int16_t c;
	int16_t base;
	int32_t n;

	base = 10;
	if (*s == '0') {
		base = 8;
		if (s[1] == 'x' || s[1] == 'X') {
			base = 16;
			s += 2;
		}
	}
	n = 0;
	do {
		c = *s++;
		if (c >= '0' && c <= '9')
			c -= '0';
		else if ((c |= 0x20) >= 'a' && c <= 'f')
			c -= 'a' - 10;
		else
			return 0;
		if (c >= base || (n = n * base + c) > 0xffffL)
			return 0;
	} while (*s);
	*vp = n;
	return 1;
}

/* scan_m_opt: a -M option (s: from the M on): the segment of the sections that follow, or of the files between + and +; *ip is the index
   of the argument, curarg points to the next one */
void scan_m_opt(char *s, int *ip, int argc)
{
	char *p;
	char type;
	char digs[4];
	int16_t k;
	int16_t m;
	int16_t v;
	int16_t w = 0;

	if (s[1] <= '9' && s[1] >= '0') {
		type = 'a';
		k = 1;
	} else {
		k = 2;
		type = s[1];
		mcnt++;
	}
	if (type == 0 || s[k] == 0)
		error(2, "usage error: -%s", s);
	for (m = 0; m < 3 && s[k] >= '0' && s[k] <= '9'; m++)
		digs[m] = s[k++];
	digs[m] = 0;
	if (m == 0 || (s[k] != 0 && s[k] != ':'))
		error(2, "usage error: -%s", s);
	v = atoi(digs);
	if (zflag && v == 127)
		error(2, "segment number in illegal range with %d", v);
	if (v > 127)
		error(2, "segment number out of range with %d", v);
	if (s[k] == ':') {
		secspec++;
		k++;
		switch (type) {
		case 'a':
			w = 0;
			break;
		case 't':
			w = 1;
			break;
		case 'd':
			w = 2;
			break;
		case 'b':
			w = 3;
			break;
		default:
			error(2, "-%s: invalid section selector (must be t, d or b)", s);
		}
		if (s[k] != 't' && s[k] != 'b')
			error(2, "-%s: invalid location selector (must be t or b)", s);
		if (secflg[v][w] != 0)
			error(2, "-%s: section already specified", s);
		secflg[v][w] = s[k++];
		p = s + k;
		if (*p == 0) {
			if (*ip + 1 >= argc)
				error(2, "-%s: arg missing", s);
			p = *curarg++;
			(*ip)++;
		}
		if (!number(p, &secorg[v][w]))
			error(2, "-%s: bad offset", s);
	}
	if (*ip + 1 < argc && **curarg == '+') {
		if (type == 's')
			error(2, "invalid -Ms option ");
		curarg++;
		(*ip)++;
		while (*ip + 1 < argc && **curarg != '+') {
			p = strrchr(*curarg, '/');
			mlist_add(type, p ? p + 1 : *curarg, v);
			curarg++;
			(*ip)++;
		}
		if (*ip + 1 >= argc)
			error(2, "no closing + for M file list");
		curarg++;
		(*ip)++;
		return;
	}
	switch (type) {
	case 't':
		tseg = v;
		break;
	case 'd':
		dseg = v;
		break;
	case 'b':
		bseg = v;
		break;
	case 'a':
		tseg = v;
		if (iflag && ++v > (zflag ? 126 : 127))
			error(2, "segment number out of range with %d", v);
		dseg = bseg = v;
		break;
	case 's':
		if (zflag)
			error(2, "cannot use -Ms option after -z");
		resv_seg(v, 's');
		break;
	default:
		error(2, "%c illegal type for M; not s, t,d or b", type);
	}
}

/* mlist_add: the segment x for the sections c of the file y (-M with + +) */
void mlist_add(char c, char *y, int16_t x)
{
	register struct mlist *m;

	m = find_file(y);
	if (m == 0) {
		if (mlcnt >= NMLIST)
			error(2, "-M list overflow, maximum number is %d", NMLIST);
		m = &mlist[mlcnt++];
		m->mname = y;
		m->mtext = m->mdata = m->mbss = -1;
	}
	if (c == 'a' || c == 't')
		m->mtext = x;
	if (c == 'a' || c == 'd')
		m->mdata = x;
	if (c == 'a' || c == 'b')
		m->mbss = x;
}

/* find_file: the entry of the file name in the list of -M, 0 when there is none */
struct mlist *find_file(char *name)
{
	register struct mlist *m;

	for (m = mlist; m < &mlist[mlcnt]; m++)
		if (strncmp(m->mname, name, 14) == 0)
			return m;
	return 0;
}

/* resv_seg: the segment x is reserved: r for -R, s for the stack */
void resv_seg(int16_t x, char c)
{
	if (x < 0 || x > 127)
		error(2, "reserved segment is out of range with %d", x);
	if (c == 'r')
		resv[x] = 1;
	else
		stksegn = x;
	if (stksegn >= 0 && resv[stksegn]) {
		error(0, "warning: stack seg has been moved because seg is reserved");
		stksegn = -1;
	}
}

/* middle: end of pass one: the common symbols, the layout, _etext, _edata, _end, _stkseg and the values of all symbols */
void middle(void)
{
	register struct p1seg *blk;
	register struct p2seg *a;
	register struct symbol *ep;
	uint32_t total;
	uint32_t size;
	struct symbol *end;
	int16_t i;
	int16_t j;

	if (nblk == 0) {
		filname = 0;
		error(2, "nothing to load");
	}
	p_etext = *slookup("_etext");
	p_edata = *slookup("_edata");
	p_end = *slookup("_end");
	p_stkseg = *slookup("_stkseg");
	end = table16_entry(symindex);
	if (!rflag) {
		for (ep = table16_entry(0); ep < end; ep = next_entry(ep)) {
			if (ep->stype == ' ' && ep->svalue == 0 && ep != p_end && ep != p_edata && ep != p_etext && ep != p_stkseg) {
				rflag++;
				dflag = 0;
				break;
			}
		}
	}
	if (p_stkseg == 0) {
		if (stksegn > -1)
			error(0, "warning: _stkseg undefined");
		else
			stksegn = NOSTACK;
	} else if (rflag || (!nrflag && !iflag && stksegn == -1 && mcnt < 2 && !zflag))
		stksegn = LASTSEG;
	if (rflag) {
		Oflag = 0;
		sflag = 0;
		secspec = 0;
		for (i = 0; i < 128; i++)
			for (j = 0; j < 4; j++)
				secflg[i][j] = 0;
	}
	if (dflag || !rflag) {
		blk = 0;
		total = 0;
		for (ep = table16_entry(0); ep < end; ep = next_entry(ep)) {
			if (ep->stype != ' ')
				continue;
			size = ep->svalue & 0xffff;
			if (size == 0)
				continue;
			size = (size + 1) & 0x1fffeL;
			if (size > SEGMAX)
				error(2, "common symbol too large");
			if (blk == 0 || total + size > SEGMAX) {
				if (nblk >= maxblk)
					error(2, "pass one segment table overflow -- Try -Ap option");
				blk = get_block(nblk++);
				blk->s_code = 0;
				blk->s_data = 0;
				blk->ncoff = blk->ndoff = blk->nboff = bseg;
				total = 0;
			}
			ep->sseg = nblk - 1;
			ep->svalue = total;
			ep->stype = '%';
			total += size;
			blk->s_bss = total;
		}
	}
	lay_out();
	if (dflag || !rflag) {
		ldrsym(p_etext, 0x22);
		ldrsym(p_edata, 0x23);
		ldrsym(p_end, 0x24);
		if (!rflag)
			ldrsym(p_stkseg, 0x21);
	}
	nundef = 0;
	for (ep = table16_entry(0); ep < end; ep = next_entry(ep)) {
		if (ep == p_etext || ep == p_edata || ep == p_end || ep == p_stkseg)
			continue;
		switch (ep->stype) {
		case 0x20:
			if (arflag)
				break;
			errlev |= 1;
			if (ep->svalue)
				break;
			if (nundef == 0)
				fprintf(stderr, "Undefined:\n");
			nundef++;
			put_name(ep->sname);
			putc('\n', stderr);
			break;
		case 0x22:
			blk = get_block(ep->sseg);
			a = blk->ncode;
			ep->svalue = SEGADDR(a, (uint16_t)ep->svalue + blk->ncoff + a->torig);
			ep->sseg = a->segidx;
			break;
		case 0x23:
			blk = get_block(ep->sseg);
			a = blk->ndata;
			ep->svalue = SEGADDR(a, (uint16_t)ep->svalue + blk->ndoff + a->dorig);
			ep->sseg = a->segidx;
			break;
		case 0x25:
			ep->stype = '$';
		/* fall through */
		case 0x24:
			blk = get_block(ep->sseg);
			a = blk->nbss;
			ep->svalue = SEGADDR(a, (uint16_t)ep->svalue + blk->nboff + a->borig);
			ep->sseg = a->segidx;
			break;
		}
	}
	if (sflag || xflag)
		symbytes = 0;
	nsymf = (uint16_t)symbytes >> 4;
}

/*
 * The layout. Every section of an object has a segment it is meant for (its home: tseg, dseg, bseg when the object was read). The
 * sections of a home go into one segment, text, data, bss, as long as they fit (with -i text apart from data and bss); what does
 * not fit goes into further segments. The first segment of a home has its number, the further ones get the lowest free numbers.
 */

/* new_seg: a new entry of the segment table of the output */
struct p2seg *new_seg(int16_t home)
{
	register struct p2seg *p;

	if (np2seg >= NP2SEG)
		error(2, "Pass 2 segment table overflow");
	p = &p2tab[np2seg++];
	p->home = home;
	p->segno = -1;
	p->tfirst = p->tlast = p->dfirst = p->dlast = -1;
	return p;
}

/* find_seg: the segment for a section of the kind bit (ATEXT, ADATA, ABSS) with size bytes: the first one of the home with room. Data go behind the
   last text only as long as the home has no other data; bss go behind data. */
struct p2seg *find_seg(int16_t bit, uint16_t size, int16_t home)
{
	register struct p2seg *p;
	struct p2seg *last;
	int with;

	last = 0;
	with = bit == ABSS ? ABSS | ADATA : bit;
	if (bit != ATEXT && !iflag) {
		for (p = p2tab; p < &p2tab[np2seg]; p++) {
			if (p->home != home)
				continue;
			if (p->atr & ADATA) {
				last = 0;
				break;
			}
			if (p->atr & ATEXT)
				last = p;
		}
	}
	for (p = p2tab; p < &p2tab[np2seg]; p++)
		if (p->home == home && ((p->atr & with) || p == last)
		    && size <= SEGMAX - (uint16_t)(p->s_code + p->s_data + p->s_bss))
			return p;
	return new_seg(home);
}

/* free_seg: the lowest free segment number */
int16_t free_seg(void)
{
	register int16_t i;

	for (i = 0; i < 128; i++)
		if (!used[i])
			return i;
	error(2, "No more segments");
	return 0;
}

/* set_num: the entry p gets the segment number n */
void set_num(struct p2seg *p, int16_t n)
{
	p->segno = p->segidx = n;
	used[n] = 1;
}

/* number_segs: the segment numbers, and the segments of -R and of the stack */
void number_segs(void)
{
	register struct p2seg *p;
	register int16_t i;
	struct p2seg *end;
	struct p2seg *head[128];

	end = &p2tab[np2seg];
	for (i = 0; i < 128; i++)
		head[i] = 0;
	for (p = p2tab; p < end; p++)
		if (head[p->home] == 0) {
			head[p->home] = p;
			if (!resv[p->home])
				set_num(p, p->home);
		}
	for (i = 0; i < 128; i++)
		if (resv[i]) {
			p = new_seg(-1);
			p->atr = ABSS;
			set_num(p, i);
		}
	if (stksegn >= 0) {
		if (used[stksegn])
			head[stksegn]->atr |= ASTACK;
		else if (!(zflag && stksegn == 127)) {
			p = new_seg(-1);
			p->atr = ASTACK;
			set_num(p, stksegn);
		} else
			used[stksegn] = 1;
	}
	for (i = 0; i < 128; i++)
		if (resv[i] && head[i]) {
			set_num(head[i], free_seg());
			head[i]->moved = 1;
			error(0, "warning: image in seg %d has been moved to seg %d because of -R; origins are reset", i, head[i]->segidx);
		}
	for (i = 0; i < 128; i++)
		for (p = p2tab; p < end; p++)
			if (p->home == i && p->segno == -1)
				set_num(p, free_seg());
	if (stksegn == -1 || stksegn == LASTSEG) {
		for (i = 127; i > 0 && !used[i]; i--)
			;
		if (stksegn == -1) {
			p = new_seg(-1);
			p->atr = ASTACK;
			set_num(p, i < 127 ? i + 1 : free_seg());
			i = p->segidx;
		}
		stksegn = i;
	}
}

/* get_flags: the letters (t, b) of the options for the addresses of the sections of p into fl; an error when a section with an
   address does not fit into one segment */
void get_flags(struct p2seg *p, char *fl)
{
	register struct p2seg *q;
	register char *f;
	register int16_t j;
	int16_t seen;

	for (j = 0; j < 4; j++)
		fl[j] = 0;
	if (p->moved)
		return;
	f = secflg[p->home];
	seen = 0;
	for (q = p2tab; q < p; q++)
		if (q->home == p->home)
			seen |= q->had;
	for (j = 1; j < 4; j++) {
		if (!f[j] || !(p->had & (1 << (j - 1))))
			continue;
		if (seen & (1 << (j - 1)))
			error(2, "overflow in offset segment %d, %s section", p->home, secnam[j]);
		fl[j] = f[j];
	}
	if (f[0] && (!iflag || (p->had & ATEXT) || !(seen & ATEXT))) {
		if (seen)
			error(2, "overflow in offset segment %d, %s section", p->home, secnam[0]);
		fl[0] = f[0];
		for (j = 1; j < 4; j++)
			if (fl[j]) {
				fprintf(stderr, "%s: warning, -%c overrides -%c%c\n", pname, fl[0], fl[j], *secnam[j]);
				fl[j] = 0;
			}
	}
}

/* origin: the start of size bytes placed with the letter c (t: they end at most at org, b: they start at org) */
int32_t origin(char c, uint16_t org, int32_t size, int16_t j, int16_t seg)
{
	int32_t r;

	if (c == 't') {
		r = org & 0xff00;
		if (r != org)
			fprintf(stderr, "%s: warning, top address of %s in segment %d relocated to 0x%x\n", pname, secnam[j], seg, (uint16_t)r);
		if (size > r) {
			error(1, "top address of %s in segment %d too low", secnam[j], seg);
			return 0;
		}
		return (r - size) & 0xff00;
	}
	r = ((int32_t)org + 255) & 0x1ff00L;
	if (r > 0xff00) {
		error(1, "bottom address of %s in segment %d too high", secnam[j], seg);
		return 0;
	}
	if (r != org)
		fprintf(stderr, "%s: warning, bottom address of %s in segment %d relocated to 0x%x\n", pname, secnam[j], seg, (uint16_t)r);
	return r;
}

/* fill_page: the end of a section up to the end of its page of 256 bytes; the last word of a segment stays free */
int32_t fill_page(int32_t end)
{
	if (end > SEGMAX)
		return end;
	end = (end + 255) & 0x1ff00L;
	return end > SEGMAX ? SEGMAX : end;
}

/* place_sec: the addresses of the sections of p. The last section and those with a top address are filled up to a multiple of 256. A section
   that overlaps another one gets an entry of its own with the same segment number: an overlay. */
void place_sec(struct p2seg *p)
{
	register int16_t j;
	register int16_t i;
	struct p2seg *q;
	char fl[4];
	int32_t start[4];
	int32_t end[4];
	int32_t size;
	int32_t next;
	int16_t last;

	get_flags(p, fl);
	start[1] = end[1] = (uint16_t)p->s_code;
	start[2] = end[2] = (uint16_t)p->s_data;
	start[3] = end[3] = (uint16_t)p->s_bss;
	next = 0;
	if (fl[0])
		next = origin(fl[0], secorg[p->home][0], end[1] + end[2] + end[3], 0, p->segidx);
	last = 0;
	for (j = 1; j < 4; j++) {
		q = p;
		size = end[j];
		start[j] = end[j] = next;
		if (size == 0)
			continue;
		if (fl[0]) {
			fl[j] = fl[0];		/* the first section has the address */
			fl[0] = 0;
		} else if (fl[j]) {
			if (fl[j] == 't')
				size = (size + 255) & 0x1ff00L;
			start[j] = origin(fl[j], secorg[p->home][j], size, j, p->segidx);
		}
		end[j] = start[j] + size;
		for (i = 1; i < j; i++)
			if (start[j] < end[i] && end[j] > start[i]) {
				fprintf(stderr, "%s: warning, %s and %s overlap in segment %d - creating overlay segment\n", pname, secnam[i], secnam[j], p->segidx);
				start[j] = (start[j] + 255) & 0x1ff00L;
				end[j] = start[j] + size;
				if (!rflag)
					end[j] = fill_page(end[j]);
				q = split_seg(p, j, (int16_t)start[j], (int16_t)(end[j] - start[j]));
				Oflag++;
				break;
			}
		if (end[j] > SEGMAX)
			error(1, "%s area wrap around", secnam[j]);
		if (q == p) {
			next = end[j];
			if (last == 0 || end[j] > end[last])
				last = j;
			if (fl[j]) {
				p->atr |= AORG << (j - 1);
				(&p->segno)[j] = high_byte((int16_t)start[j]);
			}
		} else
			start[j] = end[j] = next;
	}
	if (last && !rflag)
		end[last] = fill_page(end[last]);
	p->torig = start[1];
	p->s_code = end[1] - start[1];
	p->dorig = start[2];
	p->s_data = end[2] - start[2];
	p->borig = start[3];
	p->s_bss = end[3] - start[3];
}

/* split_seg: the section j (2: data, 3: bss) of p into an entry of its own with the origin org and size bytes */
struct p2seg *split_seg(struct p2seg *p, int16_t j, int16_t org, int16_t size)
{
	register struct p2seg *q;
	register struct p1seg *blk;
	register int16_t i;

	q = new_seg(p->home);
	q->segno = q->segidx = p->segidx;
	q->moved = 1;
	if (j == 2) {
		q->dorig = org;
		q->s_data = size;
		q->s_doff = high_byte(org);
		q->atr = ADATA | (AORG << 1);
		p->atr &= ~ADATA;
		q->dfirst = p->dfirst;
		p->dfirst = -1;
	} else {
		q->borig = org;
		q->s_bss = size;
		q->s_boff = high_byte(org);
		q->atr = ABSS | (AORG << 2);
		p->atr &= ~ABSS;
	}
	for (i = 0; i < nblk; i++) {
		blk = get_block(i);
		if (j == 2 && blk->ndata == p)
			blk->ndata = q;
		if (j == 3 && blk->nbss == p)
			blk->nbss = q;
	}
	return q;
}

/* seg_of: the segment for the symbols of an empty section with the given home */
struct p2seg *seg_of(int16_t home)
{
	register struct p2seg *p;

	for (p = p2tab; p < &p2tab[np2seg]; p++)
		if (p->home == home)
			return p;
	return p2head;
}

/* lay_out: the segments, their numbers, the addresses, the sizes of the output */
void lay_out(void)
{
	register struct p1seg *blk;
	register struct p2seg *p;
	register int16_t i;
	struct p2seg **tail;
	int16_t h;
	int16_t n;

	np2seg = 0;
	for (i = 0; i < nblk; i++) {
		blk = get_block(i);
		blk->ncode = blk->ndata = blk->nbss = 0;
		if (blk->s_code == 0)
			continue;
		p = blk->ncode = find_seg(ATEXT, (uint16_t)blk->s_code, blk->ncoff);
		blk->ncoff = p->s_code;
		p->s_code += blk->s_code;
		p->atr |= ATEXT;
		blk->xtnext = -1;
		if (p->tfirst == -1)
			p->tfirst = i;
		else
			get_block(p->tlast)->xtnext = i;
		p->tlast = i;
	}
	for (i = 0; i < nblk; i++) {
		blk = get_block(i);
		if (blk->s_data == 0)
			continue;
		p = blk->ndata = find_seg(ADATA, (uint16_t)blk->s_data, blk->ndoff);
		blk->ndoff = p->s_data;
		p->s_data += blk->s_data;
		p->atr |= ADATA;
		blk->datnext = -1;
		if (p->dfirst == -1)
			p->dfirst = i;
		else
			get_block(p->dlast)->datnext = i;
		p->dlast = i;
	}
	for (i = 0; i < nblk; i++) {
		blk = get_block(i);
		if (blk->s_bss == 0)
			continue;
		p = blk->nbss = find_seg(ABSS, (uint16_t)blk->s_bss, blk->nboff);
		blk->nboff = p->s_bss;
		p->s_bss += blk->s_bss;
		p->atr |= ABSS;
	}
	if (np2seg == 0)
		new_seg(0);		/* only absolute symbols or empty sections */
	n = np2seg;
	for (p = p2tab; p < &p2tab[n]; p++)
		p->had = p->atr;
	number_segs();
	for (p = p2tab; p < &p2tab[n]; p++)
		place_sec(p);

	/* the list in the order of the numbers, the totals and the last segment of each kind */
	tail = &p2head;
	for (i = 0; i < 128; i++)
		for (p = p2tab; p < &p2tab[np2seg]; p++)
			if (p->segidx == i) {
				*tail = p;
				tail = &p->nxt;
			}
	*tail = 0;
	lastt = lastd = lastb = 0;
	tsize = dsize = bsize = 0;
	for (h = 0; h < 128; h++)
		for (p = p2tab; p < &p2tab[np2seg]; p++) {
			if (p->home != h)
				continue;
			if (p->s_code)
				lastt = p;
			if (p->s_data)
				lastd = p;
			if (p->s_bss)
				lastb = p;
			tsize += (uint16_t)p->s_code;
			dsize += (uint16_t)p->s_data;
			bsize += (uint16_t)p->s_bss;
		}
	for (i = 0; i < nblk; i++) {
		blk = get_block(i);
		if (blk->ncode == 0) {
			blk->ncode = seg_of(blk->ncoff);
			blk->ncoff = 0;
		}
		if (blk->ndata == 0) {
			blk->ndata = seg_of(blk->ndoff);
			blk->ndoff = 0;
		}
		if (blk->nbss == 0) {
			blk->nbss = seg_of(blk->nboff);
			blk->nboff = 0;
		}
	}
}

/* copy_segs: text and data of all segments from the temporary files to the output */
void copy_segs(void)
{
	register struct p2seg *p;

	flush(&tmpoutb);
	flush(&doutb);
	if (rflag) {
		flush(&troutb);
		flush(&droutb);
	}
	for (p = p2head; p; p = p->nxt) {
		if (p->s_code)
			put_pad((uint16_t)p->s_code - copy_blocks(p->tfirst, 't'));
		if (p->s_data)
			put_pad((uint16_t)p->s_data - copy_blocks(p->dfirst, 'd'));
	}
}

/* copy_blocks: the text (type t) or data (d) of the blocks from idx on to the output; the number of bytes */
uint16_t copy_blocks(int16_t idx, char type)
{
	register struct p1seg *blk;
	uint16_t n;
	uint16_t total;
	int32_t q;
	int16_t fd;
	int16_t rfd;

	fd = type == 't' ? tmpoutb.fildes : doutb.fildes;
	rfd = type == 't' ? troutb.fildes : droutb.fildes;
	total = 0;
	for (; idx != -1; idx = type == 't' ? blk->xtnext : blk->datnext) {
		blk = get_block(idx);
		if (type == 't') {
			n = blk->s_code;
			q = blk->tbase;
		} else {
			n = blk->s_data;
			q = blk->dbase;
		}
		total += n;
		copy_part(fd, q, n, &toutb);
		if (rflag)
			copy_part(rfd, q, n, &routb);
	}
	return total;
}

/* copy_part: n bytes of the file fd from q on to the output buffer to */
void copy_part(int16_t fd, int32_t q, uint16_t n, struct buf *to)
{
	register int16_t m;
	int16_t buf[256];

	lseek(fd, q, 0);
	while (n) {
		m = n > 512 ? 512 : n;
		if (read(fd, buf, m) != m)
			error(2, "i/o error reading from a temporary file");
		mput(to, buf, m);
		n -= m;
	}
}

/* put_pad: n zero bytes to the output (with -r nothing is filled up) */
void put_pad(uint16_t n)
{
	for (n >>= 1; n; n--)
		put_int_buf(0, &toutb);
}
