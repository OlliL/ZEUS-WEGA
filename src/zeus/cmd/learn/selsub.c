static char sccsid[] = "@[$]selsub.c\t1.1  09/13/83 15:41:49 - Zilog Inc";
#include "stdio.h"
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
		fprintf(stderr, "Can't cd to %s\n", direct);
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
		printf("--The available courses are:\n");
		list("Linfo");
		printf("--If you want more information about the courses,\n");
		printf("--press the (RETURN) key. Otherwise type the name\n");
		printf("--of the course you want, followed by (RETURN).\n");
		fflush(stdout);
		gets(sname=subname);
		if (sname[0] == '\0') {
			list("Xinfo");
			do {
				printf("\n--Which subject?  ");
				fflush(stdout);
#ifdef SHIPPED
				if (gets(sname=subname) == NULL)	/* no end without it (issue #680) */
					exit(1);
#else
				gets(sname=subname);
#endif
			} while (sname[0] == '\0');
		}
	}
	chknam(sname);
	if (!level) {
		printf("--To start at the beginning, simply press the\n");
		printf("--(RETURN) key. To continue a course, type the\n");
		printf("--appropriate lesson number, or the last lesson\n");
		printf("--number you saw, followed by (RETURN).\n");
		fflush(stdout);
		gets(ans2);
		if (ans2[0]==0)
			strcpy(ans2,"0");
		for (cp=ans2; *cp; cp++)
			if (*cp == '(' || *cp == ' ')
				*cp= 0;
		level=ans2;
	}

	/* make new directory for user to play in */
	if (chdir("play") != 0) {
		fprintf(stderr, "Can't cd to playpen\n");
		exit(1);
	}
	sprintf(dir=dirname, "pl%da", getpid());
	sprintf(ans1, "mkdir %s", dir);
	system(ans1);
	if (chdir(dir) < 0) {
		fprintf(stderr, "Couldn't create working directory\n");
		exit(1);
	}
	/* after this point, we have a working directory. */
	/* have to call wrapup to clean up */
	if (access(sprintf(ans1, "%s/%s/Init", direct, sname), 04)==0)
		if (system(sprintf(ans1, "%s/%s/Init %s", direct,sname, level)) != 0) {
			printf("Leaving learn.\n");
			wrapup(1);
		}
	if (level[0] == '-')	/* no lesson names start with - */
		ask = 1;
	start(level);
}

chknam(name)
char *name;
{
	if (access(name, 05) < 0) {
		printf("--Sorry, there is no course named %s. Bye.\n", name);
		exit(1);
	}
}
