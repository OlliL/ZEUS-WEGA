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

/* a new node, cleared; every statement has room for NNODES of them */
static NODE *
newnode(int type)
{
	NODE *np;

	if (nalloc >= NNODES)
		error(4, "Out of nodes\n");
	np = &nodes[nalloc++];
	memset(np, 0, sizeof *np);
	np->n_type = type;
	return (np);
}

/* end of a statement: all nodes must have been written */
void
chknodes(void)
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
synnode(void)
{
	return (mknode25(6, 0x1A, mknode1(3, 0), mknode1(3, 0)));
}

/* a node with one long value */
NODE *
mknode1(int type, int32_t val)
{
	NODE *np;

	np = newnode(type);
	np->n_val = val;
	return (np);
}

/* type 6: a word and a node */
NODE *
mknode6(int w, NODE *a)
{
	NODE *np;

	np = newnode(6);
	np->n_w = w;
	np->n_a = a;
	return (np);
}

/* type 7: a word */
NODE *
mknode7(int w)
{
	NODE *np;

	np = newnode(7);
	np->n_w = w;
	return (np);
}

/* a node with two operands */
NODE *
mknode2(int type, NODE *a, NODE *b)
{
	NODE *np;

	np = newnode(type);
	np->n_a = a;
	np->n_b = b;
	return (np);
}

static const char *strend;		/* the closing delimiter of the string that is made into nodes */

/* the character after a backslash in a string; *sp is left behind it */
static int
escape(const char **sp)
{
	int i;
	char buf[3];

	if (*sp >= strend)		/* a backslash at the end */
		return ('\\');
	switch (*(*sp)++) {
	case '0':
		return (0);
	case 'l':
	case 'n':
		return (10);
	case 't':
		return (9);
	case 'b':
		return (8);
	case 'r':
		return (13);
	case 'f':
		return (12);
	case '%':
		for (i = 0; i < 2 && *sp < strend; i++)
			buf[i] = *(*sp)++;
		buf[i] = '\0';
		return ((unsigned char)xtol(buf, 16));
	default:
		return ((unsigned char)(*sp)[-1]);
	}
}

/* a string constant (the last token): a list of one character nodes, empty for "" */
NODE *
mkstring(const char *s)
{
	NODE *tail, *np;
	int c;

	np = newnode(0x16);
	strend = s + toklen - 1;
	tail = np;
	for (s++; s < strend; ) {
		c = (unsigned char)*s++;
		if (c == '\\')
			c = escape(&s);
		tail->n_next = mknode1(1, c);
		tail = tail->n_next;
		locadv(1);
	}
	np->n_a = tail;
	return (np);
}

/* type 25: a binary operation on two expressions */
NODE *
mknode25(int c1, int c2, NODE *a, NODE *b)
{
	NODE *np;

	np = newnode(0x19);
	np->n_c1 = c1;
	np->n_c2 = c2;
	np->n_a = a;
	np->n_b = b;
	return (np);
}
