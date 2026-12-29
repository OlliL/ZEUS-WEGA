/* limit.c - the limits of the segments: what the MMU and the kernel do with an access outside the memory of a process (increment 175, B6)
 *
 * The memory of a program is given in clicks of 256 bytes. Nonsegmented (estabur, sys/ureg.c): the data from 0 to the break, the stack from the top
 * down, the text of separate I and D in a space of its own. Segmented (sestabur): every segment of the program, of mkseg and ssgbrk from 0 to its
 * size, the stack segment from the top down; a segment the program has not got has no memory. The text of a segmented program with separate I and
 * D is read only. The stack begins with SSIZE clicks besides the arguments (getxfile, sys1.c).
 *
 * An access outside (segvio, sys/trap.c): backup (machdep.c) takes the instruction back; when the stack pointer stands in the lowest click of
 * the stack or below it, the stack grows (grow, sys/sig.c: five clicks more than wanted, less when they do not fit) and the instruction runs again;
 * here it grows at once and the instruction goes on. Else SIGSEG. In a system call: EFAULT. */
#include "wega.h"

#define SSIZE 5
#define USIZE 10

char limit_prog[64];	/* for the trace: the program (exec) */

void limit_open(Z8K *c)	/* no limits: exec starts with it; the kernel of the EPU emulation */
{
	int i;
	for (i = 0; i < 128; i++) c->dhi[i] = c->whi[i] = c->dlo[i] = c->ihi[i] = c->ilo[i] = 0x10000;
	c->segv = c->efault = 0;
}

void limit_set(Z8K *c, unsigned seg, uint32_t size)	/* the size of a data segment (program image, break, mkseg, ssgbrk) */
{
	seg &= 127;
	size = (size + 255) & ~255u;
	c->dhi[seg] = c->whi[seg] = size;
	if (!c->sepid) c->ihi[seg] = size;
}

void limit_exec(Z8K *c, const Exec *x, int stkseg, unsigned nargc)	/* a new program: segsz and segcode are set */
{
	int i;
	for (i = 0; i < 128; i++) {
		c->dhi[i] = c->whi[i] = c->ihi[i] = 0;
		c->dlo[i] = c->ilo[i] = 0x10000;
	}
	for (i = 0; i < x->nseg; i++) {
		int no = x->segmented ? x->sg[i].no & 127 : 0;
		limit_set(c, no, segsz[no]);
		if (c->sepid) c->ihi[no] = (segcode[no] + 255) & ~255u;
		if (x->segmented && x->sep && (x->sg[i].atr & 1)) c->whi[no] = 0;	/* SG_CODE */
	}
	if (x->segmented && !c->dhi[0] && run_segment0()) c->dhi[0] = c->whi[0] = 0x10000;	/* null pointers of a program go on (README) */
	c->stkseg = x->segmented ? stkseg : 0;
	c->ssize = ((nargc + 255) >> 8) + SSIZE;
	c->dlo[c->stkseg] = (256 - c->ssize) << 8;
	if (!c->sepid) c->ilo[c->stkseg] = c->dlo[c->stkseg];
	c->segv = c->efault = 0;
}

int limit_brk(Z8K *c, unsigned end)	/* nonsegmented break: 0, or -1 when data and stack do not fit (estabur) */
{
	unsigned r = (end + 255) >> 8;
	if (r + c->ssize > 0xFF) return -1;
	limit_set(c, 0, r << 8);
	return 0;
}

int limit_grow(Z8K *c, unsigned sp)	/* grow: 1 when the stack has become larger */
{
	int j, si;
	if (sp >= (257u - c->ssize) << 8) return 0;
	for (j = 5; j > 0; j--) {
		si = 256 - (int)((sp + 255) >> 8) - c->ssize + j;
		if (si <= 0) continue;
		if (!c->segmode) {
			int nd = c->dhi[0] >> 8;
			if (c->ssize + USIZE + si + nd >= 0x100 || nd + c->ssize + si > 0xFF) continue;
		} else if (c->ssize + si > 0x100) continue;
		c->ssize += si;
		c->dlo[c->stkseg] = (256 - c->ssize) << 8;
		if (!c->sepid) c->ilo[c->stkseg] = c->dlo[c->stkseg];
		return 1;
	}
	return 0;
}

int z8k_limit(Z8K *c, unsigned seg, unsigned off)
{
	if (c->stkseg == (int)seg && off >= c->dhi[seg] && limit_grow(c, c->r[15]) && off >= c->dlo[seg]) return 1;
	if (!c->segv) c->segoff = (uint32_t)seg << 16 | off;
	c->segv = 1;
	return 0;
}

static void trace(Z8K *c, const char *what, unsigned w)	/* Z8K_SEGV_TRACE=FILE: a line for every access outside */
{
	const char *p = getenv("Z8K_SEGV_TRACE");
	unsigned s = c->segoff >> 16 & 127;
	char b[512];
	int f, n;
	if (!p || !*p) return;
	n = snprintf(b, sizeof b, "%s %s %04x at %02x:%04x access %02x:%04x size %x stack %02x:%x sp %04x\n", limit_prog, what, w, c->cur_seg, c->cur_pc, s,
		(unsigned)(c->segoff & 0xFFFF), (unsigned)c->dhi[s], (unsigned)c->stkseg, (unsigned)c->dlo[c->stkseg], c->r[15]);
	if ((f = open(p, O_WRONLY | O_APPEND | O_CREAT, 0644)) < 0) return;
	if (write(f, b, n) < 0) { /* nothing */ }
	close(f);
}

void limit_note(Z8K *c, unsigned n) { trace(c, "EFAULT of call", n); }

void limit_trap(Z8K *c)	/* behind an instruction that has met a limit: backup, then the signal */
{
	uint16_t w;
	int r, roff = c->segmode ? 1 : 0;
	c->segv = 0;
	w = (c->imem[c->cur_seg] ? c->imem[c->cur_seg][c->cur_pc] : 0) << 8 | (c->imem[c->cur_seg] ? c->imem[c->cur_seg][(uint16_t)(c->cur_pc + 1)] : 0);
	trace(c, "instruction", w);
	c->pcseg = c->cur_seg;
	c->pc = c->cur_pc;
	if ((w & 0xBF0F) == 0x1F00 || (w & 0xF000) == 0xD000) c->r[15] += c->segmode ? 4 : 2;	/* call, calr */
	else if ((w & 0xFF0F) == 0x0D09) c->r[((w >> 4) + roff) & 15] += 2;				/* push @r,#.. */
	else if ((w & 0x3900) == 0x1100) {								/* the other pushes and pops */
		r = w & 0x0200 ? 2 : 4;
		c->r[((w >> 4) + roff) & 15] += w & 0x0400 ? -r : r;
	}
	if (tr_on || (sig_kernel[11] && !(sig_kernel[11] & 1))) {
		sig_pend[11] = 1; sig_any = 1;
		return;
	}
	if (sig_kernel[11] & 1) return;	/* ignored: the instruction again, without an end as on the machine */
	tmplog("segmentation violation");
	kc_exit(11); ktab_exit(); line_exit(); cover_flush(c, 1);
	fflush(NULL);
	signal(SIGSEGV, SIG_DFL);
	kill(getpid(), SIGSEGV);
	for (;;) pause();
}
