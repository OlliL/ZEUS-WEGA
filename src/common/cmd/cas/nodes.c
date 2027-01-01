static char sccsid[] = "@[$]/as/as/nodes.c\t1.2  07/31/84 11:49:44 Copr. 1981 Zilog Inc.";

/*
 * nodes - the node pool
 *
 * Nodes are taken from a pool of NNODES and handed back all at once when a
 * statement is finished: ifile.c counts the nodes it has written in nfreed.
 */
#include "cas.h"

unsigned nfreed = 0;
unsigned nalloc = 0;
NODE nodes[NNODES];

/* a new node; every statement has room for NNODES of them */
static NODE *
newnode(type)
char type;
{
	register NODE *np;

	if (nalloc >= NNODES)
		error(4, "Out of nodes\n");
	np = &nodes[nalloc++];
	np->n_type = type;
	np->n_next = 0;
	return(np);
}

/* end of a statement: all nodes must have been written */
chknodes()
{
	if (nalloc != nfreed)
		error(2, "Nodes allocated at end of statement\n");
	nfreed = nalloc = 0;
	plist = 0;
}

/*
 * The value of a rule that ended in a syntax error: an expression of the invalid type 6, with
 * which nothing is folded or defined.
 */
NODE *
synnode()
{
	register NODE *np;

	np = mknode25(6, 0x1A, (long)mknode1(3, 0L), (long)mknode1(3, 0L));
	return(np);
}

/* a node with one long value */
NODE *
mknode1(type, val)
char type;
long val;
{
	register NODE *np;

	np = newnode(type);
	np->n_u.l = val;
	return(np);
}

/* type 6: a word and a node */
NODE *
mknode6(w, l)
int w;
long l;
{
	register NODE *np;

	np = newnode(6);
	np->n_u.wl.w = w;
	np->n_u.wl.l = l;
	return(np);
}

/* type 7: a word */
NODE *
mknode7(w)
int w;
{
	register NODE *np;

	np = newnode(7);
	np->n_u.pw.w = w;
	return(np);
}

/* a node with two long values */
NODE *
mknode2(type, l1, l2)
char type;
long l1, l2;
{
	register NODE *np;

	np = newnode(type);
	np->n_u.ll.l1 = l1;
	np->n_u.ll.l2 = l2;
	return(np);
}

static char *strend;			/* the closing delimiter of the string that is made into nodes */

/* the character after a backslash in a string; *sp is left behind it */
static char
escape(sp)
char **sp;
{
	register int i;
	char buf[3];

	if (*sp >= strend)		/* a backslash at the end */
		return('\\');
	switch (*(*sp)++) {
	case '0':
		return(0);
	case 'l':
	case 'n':
		return(10);
	case 't':
		return(9);
	case 'b':
		return(8);
	case 'r':
		return(13);
	case 'f':
		return(12);
	case '%':
		for (i = 0; i < 2 && *sp < strend; i++)
			buf[i] = *(*sp)++;
		buf[i] = '\0';
		return(xtol(buf, 16));
	default:
		return((*sp)[-1]);
	}
}

/* a string constant (the last token): a list of one character nodes, empty for "" */
NODE *
mkstring(s)
char *s;
{
	register NODE *tail;
	register NODE *np;
	char c;

	np = newnode(0x16);
	strend = s + toklen - 1;
	tail = np;
	for (s++; s < strend; ) {
		c = *s++;
		if (c == '\\')
			c = escape(&s);
		tail->n_next = mknode1(1, (long)c);
		tail = tail->n_next;
		locadv(1);
	}
	np->n_u.p = tail;
	return(np);
}

/* type 25: a binary operation on two expressions */
NODE *
mknode25(c1, c2, l1, l2)
char c1, c2;
long l1, l2;
{
	register NODE *np;

	np = newnode(0x19);
	np->n_u.cc.c1 = c1;
	np->n_u.cc.c2 = c2;
	np->n_u.cc.l2 = l2;
	np->n_u.cc.l1 = l1;
	return(np);
}
