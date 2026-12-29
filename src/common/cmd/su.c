/*
 *	su [-] [name [arg ...]] change userid, `-' changes environment
 *	if SULOG is defined, all attemts to su to uid 0 are logged there.
 *	if CONSOLE is defined, all successful attempts are also logged there.
 */
#include <stdio.h>
#include <pwd.h>
#include <time.h>

static char sccsid[] = "@[$]su.c\t2.2  11/19/84 12:43:07 - Zilog Inc";
#define SULOG	"/usr/adm/sulog"
long time();
struct	passwd *pwd, *getpwnam();
struct	tm *localtime();
char	*malloc(), *strcpy(), *getenv(), *setting();
char	*getpass(), *ttyname(), *strrchr();
char	*shell = "/bin/sh";
char	su[16] = "su";
char	*path="PATH=:/bin:/usr/bin:/z/bin";
char	*supath="PATH=/bin:/etc:/usr/bin:/z/bin";
char	*envinit[31];
extern	char **environ;
char *ttyn;

main(argc, argv)
char	**argv;
{
	char *nptr, *password;
	char	*pshell = shell;
	int badsw = 0;
	int eflag = 0;
	int uid, gid;
	char *dir, *shprog, *name;

	if (argc > 1 && *argv[1] == '-') {
		eflag++;
		argv++;
		argc--;
	}
#ifdef ZEUS
	nptr = (argc > 1)? argv[1]: "zeus";
#else
	nptr = (argc > 1)? argv[1]: "wega";
#endif
	if((pwd = getpwnam(nptr)) == NULL) {
		fprintf(stderr,"Unknown id: %s\n",nptr);
		exit(1);
	}
	uid = pwd->pw_uid;
	gid = pwd->pw_gid;
	dir = strcpy(malloc(strlen(pwd->pw_dir)+1),pwd->pw_dir);
	shprog = strcpy(malloc(strlen(pwd->pw_shell)+1),pwd->pw_shell);
	name = strcpy(malloc(strlen(pwd->pw_name)+1),pwd->pw_name);
	if((ttyn=ttyname(0))==NULL)
		if((ttyn=ttyname(1))==NULL)
			if((ttyn=ttyname(2))==NULL)
				ttyn="/dev/tty??";
	if(pwd->pw_passwd[0] == '\0' || (getuid()) == 0)
		goto ok;
	password = getpass("Password:");
	if(badsw || (strcmp(pwd->pw_passwd, crypt(password, pwd->pw_passwd)) != 0)) {
#ifdef SULOG
		log(SULOG, nptr, 0);
#endif
		fprintf(stderr,"Sorry\n");
		exit(2);
	}
ok:
	endpwent();
#ifdef SULOG
		log(SULOG, nptr, 1);
#endif
	if((setgid(gid) != 0) || (setuid(uid) != 0)) {
		printf("Invalid ID\n");
		exit(2);
	}
	if (eflag) {
		envinit[2] = setting("LOGNAME=", name);
		envinit[3] = setting("SHELL=", shprog);
		chdir(dir);
		envinit[0] = setting("HOME=", dir);
		if (uid == 0)
			envinit[1] = supath;
		else	envinit[1] = path;
		/* without TERM the original copies from the null pointer, the text at address 0 (issue #546) */
		envinit[4] = setting("TERM=", getenv("TERM") != NULL ? getenv("TERM") : "");
		environ = envinit;
		strcpy(su, "-su");
	}

	if (uid == 0)
	{
#ifdef CONSOLE
		if(strcmp(ttyn, CONSOLE) != 0)
			log(CONSOLE, nptr, 1);
#endif
		if (!eflag) envalt();
	}
	if (argc > 2) {
		argv[1] = su;
		execv(shell, &argv[1]);
	} else {
		if(shprog[0] != '\0') {
			pshell = shprog;
			strcpy(su, eflag ? "-" : "");
			dir = strrchr(pshell,'/');
			strncat(su, dir ? dir + 1 : pshell, sizeof su - 2);
		}
		execl(pshell, su, 0);
	}
	fprintf(stderr,"No shell\n");
	exit(3);
}

char *
setting(var, value)
char *var, *value;
{
	register char *p;

	if ((p = malloc(strlen(var) + strlen(value) + 1)) == NULL) {
		fprintf(stderr,"No space\n");
		exit(3);
	}
	strcpy(p, var);
	strcat(p, value);
	return(p);
}

envalt()
{
int i, pset=0, j=0;
char **eptr=environ;

	for(i=0;i<30;i++)
	{
		if(*eptr == (char *)0) break;
		if(strncmp(*eptr,"PATH=",5)==0)
		{
			envinit[i-j]=supath;
			pset++;
		}
		else if(strncmp(*eptr,"PS1=",4)==0)
			j++;
		else
  			envinit[i-j] = *eptr;

		eptr++;
	}

	if(!pset)
	{
		i -= j;		/* what was left out */
		i = (i < 29) ? i : 29;
		envinit[i++]=supath;
		envinit[i]=(char *)0;
	}

	environ = envinit;
}
log(where, towho, how)
char *where, *towho;
int how;
{
	FILE *logf;
	long now;
	struct tm *tmp;

	now = time(0);
	tmp = localtime(&now);
	if((logf=fopen(where,"a")) == NULL) return;
	fprintf(logf,"SU %.2d/%.2d %.2d:%.2d %c %s %s-%s\n",
		tmp->tm_mon+1,tmp->tm_mday,tmp->tm_hour,tmp->tm_min,
		how?'+':'-',(strrchr(ttyn,'/')+1),cuserid((char *)0),towho);
	fclose(logf);
}
