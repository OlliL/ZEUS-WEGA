#include <stdio.h>

static char sccsid[] = "@[$]printname.c\t1.5  05/26/84 22:23:23 - Zilog Inc";

#include "ld.h"

int pnflag = 0;

/* put_name: print a symbol name to stderr; the number of characters (sld put_name; 0x23e2..0x249a of /bin/ld) */
put_name(p)
char *p;
{
	register char *q;
	register int n;
	register int k;
	char flag;

	q = p;
	flag = 0;
	n = *q & 0x7f;
	if (n != *q) {
		q++;
		n--;
		if (nlflag == 0) {
			n = 8;
			if (pnflag == 0) {
				pnflag++;
				error(0, "Warning - only 8 characters of name are significant");
			}
		} else if (n > 0x2c) {
			flag++;
			n = 0x28;
		}
	} else
		n = 8;
	k = 0;
	while (n-- != 0) {
		if (*q == 0)
			break;
		putc(*q, stderr);
		k++;
		q++;
	}
	if (flag) {
		fprintf(stderr, "...");
		k += 3;
	}
	return k;
}
