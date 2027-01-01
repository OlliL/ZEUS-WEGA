static char Sccsid[] = "@[$]setline.c\t2.1 05/31/84 16:47:36 -Zilog Inc";
/***
 *	setline - optimize line setting for sending or receiving files
 *
 *	return code - none
 */

#include "uucp.h"
#include <termio.h>

#define PACKSIZE	64
#define SNDFILE	'S'
#define RCVFILE 'R'
#define RESET	'X'

setline(type)
char type;
{
	struct termio tbuf;
	static struct termio sbuf;	/* the settings in front of the first file received */
	static int set = 0;

	DEBUG(2, "setline - %c\n", type);
	switch(type) {
	case SNDFILE:
		break;
	case RCVFILE:
		ioctl(Ifn, TCGETA, &tbuf);
		if (set == 0)
			sbuf = tbuf;
		tbuf.c_cc[VMIN] = PACKSIZE;
		ioctl(Ifn, TCSETAW, &tbuf);
		set = 1;
		break;
	case RESET:
		if (set == 0) break;
		ioctl(Ifn, TCSETAW, &sbuf);
		set = 0;
		break;
	}
}
