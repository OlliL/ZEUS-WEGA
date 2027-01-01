static char sccsid[] = "@[$]selsub.c\t1.1  09/13/83 15:41:49 - Zilog Inc";
#include "stdio.h"
#include "messages.h"
#include "lrnref"

selsub(argc,argv)
char *argv[];
{
	char ans1[100], *cp;
	static char ans2[30];
	static char dirname[20];
	static char subname[20];

	if (argc > 1 && argv[1][0] == '-') {
		direct = argv[1]+1;
		argc--;
		argv++;
	}
	chknam(direct);
	if (chdir(direct) != 0) {
		fprintf(stderr, M_NODIR, direct);
		exit(1);
	}
	sname = argc > 1 ? argv[1] : 0;
	if (argc > 2)
		strcpy (level=ans2, argv[2]);
	else
		level = 0;
	if (argc > 3 )
		speed = atoi(argv[3]);
	if (!sname) {
		printf(M_COURSES);
		list("Linfo");
		printf(M_INFO1);
		printf(M_INFO2);
		printf(M_INFO3);
		fflush(stdout);
		answer(sname=subname);
		if (sname[0] == '\0') {
			list("Xinfo");
			do {
				printf(M_WHICH);
				fflush(stdout);
				answer(sname=subname);
			} while (sname[0] == '\0');
		}
	}
	chknam(sname);
	if (!level) {
		printf(M_START1);
		printf(M_START2);
		printf(M_START3);
		printf(M_START4);
		fflush(stdout);
		answer(ans2);
		if (ans2[0]==0)
			strcpy(ans2,"0");
		for (cp=ans2; *cp; cp++)
			if (*cp == '(' || *cp == ' ')
				*cp= 0;
		level=ans2;
	}

	/* make new directory for user to play in */
	if (chdir("play") != 0) {
		fprintf(stderr, M_NOPLAY);
		exit(1);
	}
	sprintf(dir=dirname, "pl%da", getpid());
	sprintf(ans1, "mkdir %s", dir);
	system(ans1);
	if (chdir(dir) < 0) {
		fprintf(stderr, M_NOWORK);
		exit(1);
	}
	/* after this point, we have a working directory. */
	/* have to call wrapup to clean up */
	if (access(sprintf(ans1, "%s/%s/Init", direct, sname), 04)==0)
		if (system(sprintf(ans1, "%s/%s/Init %s", direct,sname, level)) != 0) {
			printf(M_LEAVE1);
			wrapup(1);
		}
	if (level[0] == '-')	/* no lesson names start with - */
		ask = 1;
	start(level);
}

/* a line of the input; learn ends with it, and its directory goes away when it is made */
answer(s)
char *s;
{
	if (gets(s) != NULL)
		return;
	printf("\n");
	if (dir != 0)
		wrapup(1);
	exit(1);
}

chknam(name)
char *name;
{
	if (access(name, 05) < 0) {
		printf(M_NOCOURSE, name);
		exit(1);
	}
}
