static char sccsid[] = "@[$]setmnt.c\t2.3  05/29/84 15:22:04 - Zilog Inc";

#include <stdio.h>
#include <sys/param.h>
#include <sys/filsys.h>
#include <mnttab.h>
#define NMOUNT 64
#define LINE	80	/* two names of NAMSIZ characters and what stands between */
struct mnttab mtab[NMOUNT], *mp;
main()
{

	int	rec, i, n, setcount;
	char	*cp, inbuf[LINE], c;
	time_t	date;

	setcount = 0;
	if ((rec = creat("/etc/mnttab",0644)) < 0) {
		fprintf(stderr, "/etc/mnttab: cannot create\n");
		exit(1);
	}
	time(&date);
	for(;;) {
		/* a line; what is too long of it is left out */
		i = 0;
		while((n = read(0,&c,1)) == 1 && c != '\n')
			if(i < LINE-1)
				inbuf[i++] = c;
		inbuf[i] = '\0';
		if(n != 1)	/* a line without its newline is none */
			break;
		for(cp = inbuf; *cp && *cp != ' '; cp++);
		if(*cp)
			*cp++ = '\0';
		if(inbuf[0] == '\0' || setcount >= NMOUNT)
			continue;
		mp = &mtab[setcount++];
		strncpy(mp->mt_dev, inbuf, sizeof mp->mt_dev);
		strncpy(mp->mt_filsys, cp, sizeof mp->mt_filsys);
		mp->mt_time = date;
		mp->mt_ro_flg = 0;
	}
	write(rec,mtab, sizeof mtab[0] * setcount);
	exit(0);
}
