/*
 * ovsplit.c: a tool of the build, not a program of WEGA. ovsplit IN CODE DATA splits a nonsegmented overlay (s.out
 * E705 with separate I and D, made by ld -O -i) into the two files the overlay loader of as reads: CODE holds the
 * text only (padded with zeros to a multiple of 512, the bss kept), DATA the data only (no text, no bss). Both keep
 * the entry and have no symbols, like /lib/as2, /lib/as2d, /lib/asz2, /lib/asz2d (the way Zilog split them is not
 * known; u8as2 and u8as2d of the cross package carry the same symbol table, so they come from one link too).
 * Header (a.out(5)): magic 2, imsize 4, bss 4, segt 2, syms 2, entry 4, flag 2, codesz 2, unused 2; then the segment
 * table (per segment 16 bytes: segno, coff, doff, boff, code 2, data 2, bss 2, atr 2, unused 4).
 * A fourth argument n (plz/cg, the passes of plzcg): CODE padded to a multiple of n instead of 512.
 * Host: ../../src/common/cmd/plz/asm/ovsplit.c built for the host (hrun of ../release/hbin.sh).
 */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

unsigned get2(char *p);
void put2(char *p, unsigned v);
void put4(char *p, unsigned v);
void fail(char *s) __attribute__((noreturn));
void copy(int fd, int out, unsigned n, unsigned pad);
#define HDR	24
#define SEG	16

char	hdr[HDR + SEG];
char	buf[512];

unsigned get2(char *p)
{
	return ((p[0] & 0377) << 8) | (p[1] & 0377);
}

void put2(char *p, unsigned v)
{
	p[0] = v >> 8;
	p[1] = v;
}

void put4(char *p, unsigned v)
{
	p[0] = 0;
	p[1] = 0;
	put2(p + 2, v);
}

void fail(char *s)
{
	/* host: the message to stderr whatever the writes give (a status the original does not look at) */
	if (write(2, "ovsplit: ", 9) < 0 || write(2, s, strlen(s)) < 0 || write(2, "\n", 1) < 0)
		exit(1);
	exit(1);
}

/* copy: n bytes from fd to the file out, then zeros up to pad bytes */
void copy(int fd, int out, unsigned n, unsigned pad)
{
	register unsigned k;

	while (n > 0) {
		k = n > sizeof buf ? sizeof buf : n;
		if (read(fd, buf, k) != (int) k)	/* host: the count as the int read gives */
			fail("short input");
		if (write(out, buf, k) != (int) k)
			fail("write error");
		n -= k;
		pad -= k;
	}
	for (k = 0; k < sizeof buf; k++)
		buf[k] = 0;
	while (pad > 0) {
		k = pad > sizeof buf ? sizeof buf : pad;
		if (write(out, buf, k) != (int) k)
			fail("write error");
		pad -= k;
	}
}

int main(int argc, char **argv)
{
	char h[HDR + SEG];
	unsigned text, data, tpad, n;
	int fd, out, i;

	if (argc != 4 && argc != 5)
		fail("usage: ovsplit in code data [n]");
	n = argc == 5 ? atoi(argv[4]) : 512;
	if ((fd = open(argv[1], 0)) < 0)
		fail("cannot open input");
	if (read(fd, hdr, HDR + SEG) != HDR + SEG)
		fail("short header");
	if (get2(hdr) != 0xe705 || get2(hdr + 10) != SEG)
		fail("not a nonsegmented overlay with one segment");
	text = get2(hdr + HDR + 4);
	data = get2(hdr + HDR + 6);
	tpad = (text + n - 1) / n * n;

	for (i = 0; i < HDR + SEG; i++)
		h[i] = hdr[i];
	put4(h + 2, tpad);
	put2(h + 12, 0);
	put2(h + HDR + 4, tpad);
	put2(h + HDR + 6, 0);
	if ((out = creat(argv[2], 0644)) < 0)
		fail("cannot create code file");
	if (write(out, h, HDR + SEG) != HDR + SEG)
		fail("write error");
	copy(fd, out, text, tpad);
	close(out);

	for (i = 0; i < HDR + SEG; i++)
		h[i] = hdr[i];
	put4(h + 2, data);
	put4(h + 6, 0);
	put2(h + 12, 0);
	put2(h + HDR + 4, 0);
	put2(h + HDR + 6, data);
	put2(h + HDR + 8, 0);
	if ((out = creat(argv[3], 0644)) < 0)
		fail("cannot create data file");
	if (write(out, h, HDR + SEG) != HDR + SEG)
		fail("write error");
	copy(fd, out, data, data);
	close(out);
	exit(0);
}
