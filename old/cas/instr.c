#ifdef OLD_VX
static char sccsid[] = "@[$]/as/as/instr.c\t1.2  07/31/84 11:49:01 Copr. 1981 Zilog Inc.";
#else
static char sccsid[] = "@[$]instr.c\t1.1 03/16/83 18:59:17 - 87wega3.2";
#endif

/*
 * instr - choose the form of an instruction and write it to the intermediate file
 */
#include "cas.h"

int shortaddr;				/* a short segmented address was seen in this instruction (bss a234) */

/*
 * Look for the form of the instruction op that fits the operand list: the
 * first one whose template matches.  Record 10 gets the table row and the operands.
 */
putins(op, args)
struct pst *op;
NODE *args;
{
	register unsigned i;
	unsigned char n;

	if (op == 0)
		error(2, "Illegal opcode\n");
	n = op->p_n;
	for (i = 0; i <= n - 1; i++) {
		if (opmatch(op->p_rows[i].ir_cls, args) == 0) {
			putrow(&op->p_rows[i], args);
			switch (op->p_tok) {
#ifdef OLD_VX
			case 64:
#else
			case 63:
#endif
				iputb(1);
				iputb(4);
				break;
#ifdef OLD_VX
			case 65:
#else
			case 64:
#endif
				iputb(1);
				iputb(3);
				break;
#ifdef OLD_VX
			case 66:
#else
			case 65:
#endif
				iputb(1);
				iputb(1);
				break;
#ifdef OLD_VX
			case 63:
#else
			case 62:
#endif
				iputb(1);
				iputb(0);
				break;
			}
			return(0);
		}
	}
	error(2, "Invalid operand combination\n");
	putfill();
	return(-1);
}

/* does the template at opcls[a] fit the operands p? */
opmatch(a, q)
int a;
NODE *q;
{
	register NODE *p;
	register int j;
	unsigned char c;

	for (j = 0, p = q; p; j++, p = p->n_next) {
		c = opcls[a + j];
		if (clstype[c] != p->n_type)
#ifdef OLD_VX
			if (p->n_type != '5' || c != 0x14)
#else
			if (p->n_type != '4' || c != 0x14)
#endif
				return(-1);
	}
	if (opcls[a + j] == 0x12 || opcls[a + j] == 0x1c)
		return(0);
	return(-1);
}

/* record 10: the table row and the operands, then the length of the instruction */
putrow(row, args)
struct irow *row;
NODE *args;
{
	register NODE *p;
	register int j;
	register int len;

	len = 0;
	iputb(10);
	switch (sizeof(row)) {
	case 4:
		iputl(row);
		break;
	case 2:
		iputw(row);
		break;
	}
	for (p = args; p; p = p->n_next) {
		iputnode(p->n_u.pp.p1);
		iputnode(p->n_u.pp.p2);
	}
	while (args) {
		args = args->n_next;
		nfreed++;
	}
	if (segmode) {
		if (row->ir_kind != 'Q' && row->ir_kind != 'R') {
			for (j = row->ir_cls; opcls[j] != 0x1c; j++) {
				if (opcls[j] == 0x12)
					break;
				switch (opcls[j]) {
				case 5:
				case 6:
					if (shortaddr == 0)
						len = 2;
				}
			}
		}
		shortaddr = 0;
	}
	locadv(instlen[row->ir_kind].len + len);
}

/* a record for an instruction that could not be assembled: four zero bytes */
putfill()
{
	register int i;

	iputb(10);
	for (i = 0; i < 4; i++)
		iputb(0);
}
