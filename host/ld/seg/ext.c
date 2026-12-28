/*
 * ext.c - part of sld (WEGA 3.1), reconstructed from /bin/sld; the code range is in tools/module_ranges.txt.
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

static char sccsid[] __attribute__((unused)) = "@[$]ext.c\t3.3  08/30/84 09:08:08 - Zilog Inc";
int16_t nblks = -1;
struct p1seg **blktab = 0;

/* get_block: allocate a block of the work area (malloc), fatal when it fails (0x06c6..0x0762 of /bin/sld) */
struct p1seg *get_block(int16_t n)
{
	register struct p1seg *p;

	if (n < 0 || n >= maxblk)
		error(2, "Too many pass 1 segment table entries --try -Ap option");
	if (n > nblks) {
		while (n > nblks) {
			p = blktab[++nblks] = (struct p1seg *) calloc(1, sizeof (struct p1seg));
			if (p == 0)
				error(2, "malloc unable to allocate enough memory");
		}
		return p;
	}
	return blktab[n];
}

/* segtab_alloc: allocate the segment table (0x0762..0x078c of /bin/sld) */
void segtab_alloc(int16_t a)
{
	blktab = (struct p1seg **) calloc(a, sizeof (struct p1seg *));
	if (!blktab)
		error(2, "malloc unable to allocate enough memory");
}
