/* disasm(3): known instructions, then a list over the first words: every first byte with three second bytes, nonsegmented and segmented; every system call
   case: libs: -lz8000 */
#include <stdio.h>
#include <disasm.h>
unsigned *code;
int bad;

unsigned get(a, space) ADDR *a; { return code[(int)(a->a_offset - 0x1000L) >> 1]; }
sym(a, type, s) ADDR *a; char *s; { sprintf(s, "%s_%d_%04x", type == ISYMBOL ? "i" : "d", a->a_segno, (int)a->a_offset); }

char *text(w, len) unsigned *w; int *len; {
	static char b[200];
	INSTR in;
	ADDR a, *next;
	int i, n;

	code = w; a.a_segno = 1; a.a_offset = 0x1000L;
	next = disasm(&a, ISYMBOL, &in); n = 0;
	strcpy(b, in.d_opcode);
	for (i = 0; i < 4; i++) if (in.d_operand[i] && *in.d_operand[i]) { strcat(b, n++ ? "," : " "); strcat(b, in.d_operand[i]); }
	if (in.d_comment && *in.d_comment) { strcat(b, " "); strcat(b, in.d_comment); }
	*len = next ? (int)(next->a_offset - 0x1000L) : 0;
	return b;
}

known(a, b, c, want, len) unsigned a, b, c; char *want; {
	unsigned w[8];
	int n;
	char *t;

	w[0] = a; w[1] = b; w[2] = c; w[3] = w[4] = w[5] = 0x1234;
	t = text(w, &n); printf("%s (%d)", t, n);
	if (strcmp(t, want) || n != len) { printf(" WRONG, not %s (%d)", want, len); bad++; }
	printf("\n");
}

list(name) char *name; {
	static int low[] = { 0x12, 0x89, 0xc0 };
	unsigned w[8];
	int i, j, n;
	char *t;

	printf("%s\n", name);
	for (i = 0; i < 256; i++) {
		if (i == 0x7f) continue;
		for (j = 0; j < 3; j++) {
			w[0] = (i << 8) | low[j]; w[1] = 0x0238; w[2] = 0x8104; w[3] = 0x5678; w[4] = w[5] = w[6] = 0x0102;
			t = text(w, &n); printf("%04x %d %s\n", w[0], n, t);
		}
	}
}

main() {
	int i, n;
	unsigned w[8];
	char *t;

	disinit(get, sym, NON_SEG);
	known(0x2102, 0x1234, 0, "ld r2,#%1234", 4); known(0xa123, 0, 0, "ld r3,r2", 2); known(0x9e08, 0, 0, "ret", 2); known(0x8d07, 0, 0, "nop", 2); known(0x7f05, 0, 0, "sc #5 !open!", 2);
	known(0x6102, 0x1234, 0, "ld r2,d_0_1234", 4); known(0x5f00, 0x1234, 0, "call i_0_1234", 4); known(0x93f2, 0, 0, "push @sp,r2", 2); known(0xe8ff, 0, 0, "jr i_1_1000", 2);
	list("nonsegmented");
	disinit(get, sym, SEG);
	known(0x6102, 0x8300, 0x1234, "ld r2,d_3_1234", 6); known(0x6102, 0x0312, 0, "ld r2,|d_3_0012|", 4); known(0x93e2, 0, 0, "push @rr14,r2", 2);
	list("segmented");
	for (i = 0; i < 256; i++) { w[0] = 0x7f00 | i; t = text(w, &n); printf("%s\n", t); }
	printf("result: %d wrong\n", bad);
	return 0;
}
