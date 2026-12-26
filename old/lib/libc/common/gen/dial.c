/*LINTLIBRARY*/
/***************************************************************
 *	dial() returns an fd for an open tty-line connected to the
 *	specified remote.  The caller should trap all ways to
 *	terminate, and call undial(). This will release the `lock'
 *	file and return the outgoing line to the system.  This routine
 *	would prefer that the calling routine not use the `alarm()'
 *	system call, nor issue a `signal(SIGALRM, xxx)' call.
 *	If you must, then please save and restore the alarm times.
 *	The sleep() library routine is ok, though.
 *
 *	ZEUS 3.21 (increment 210, reconstructed from the binary): the
 *	dial of System V (port/gen/dial.c 1.4) with the ACUs of the
 *	acucap data base (libacu: getconfig, get_acap, bld_telno): an
 *	ACU with IF 'P' is dialed as in System V, any other through its
 *	line with the strings of its acucap entry.
 ***************************************************************/

#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <termio.h>
#include <errno.h>
#include <dial.h>

#define ddt
#define DEV	"/dev/"
#define UPDTE	3600		/* how often to touch the lock entry */
#define ACULAST "<"		/* character which terminates dialing*/
#define YES	1		/* mnemonic */
#define NO	0		/* mnemonic */
#define DIFFER	strcmp		/* mnemonic */
#define say	(void)fprintf	/* mnemonic */

extern unsigned
	sleep(),
	alarm();

extern int errno;

extern char *strcpy(), *strcat(), *strchr(), *strrchr(), *strtok();

/* the capabilities of the ACU, filled by get_acap (libacu) */
char	acutype[5], do_num[5], md_addr[15];
char	IF, SC[20], EC[20], TA, PA, LD, EN, RD[20], AB[20];
char	RC, RB, RN, RO, RE;
int	RW, RA, SP;

static char
	cul[15+sizeof(DEVDIR)],	/* line's device-name */
	cua[15+sizeof(DEVDIR)],	/* acu's device-name */
	*find_dev(),		/* local function */
	lock[16+sizeof(LOCK)],	/* directory in which to make lockfile*/
	acuname[16],		/* the name of the ACU in L-devices */
	linename[16];		/* the name of the line in L-devices */

static int
	found=0,		/* set when device is seen legal */
	saverr,			/* hide errno during other calls */
	rlfd,			/* fd for remote comm line */
	lfd= -1,		/* fd for the device-lock file */
	intflag=NO,		/* interrupt indicator */
	connect(),		/* local function */
	intcatch(),		/* interrupt routine */
	alrmcatch(),		/* interrupt routine */
	hupcatch();		/* interrupt routine */

#ifdef ddt
static void dump();
#endif

int	_debug=0;
void	undial();

int
dial(call)
CALL call;
{
	FILE *Ldevices;		/* file pointer for Device name file */
	char dvc[30];
	int (*savint)(), (*savhup)();

#ifdef ddt
	if(_debug == YES) {
		say(stderr, "call dial(%d)\r\n", call);
		dump(&call, 0);
	}
#endif

	saverr = 0;
	savint = signal(SIGINT, intcatch);
	savhup = signal(SIGHUP, hupcatch);
	(void)signal(SIGALRM, alrmcatch);

	if(call.telno == NULL && call.line == NULL) {
		rlfd = DV_NT_K;
		goto OUT;
	}

	if((Ldevices = fopen(LDEVS, "r")) == NULL) {
		saverr = errno;
		rlfd = NO_Ldv;
		goto OUT;
	}

	while(1) {
		int xx;

		(void)strcpy(dvc, find_dev(Ldevices, &call));
		if(strlen(dvc) == 0)
			goto F1;	/* failure to find device */
		(void)strcpy(lock, LOCK);
		(void)strcat(lock, dvc);

		/* creat will always succeed if usr-id is 0,
		   so  check that case separately */
		if(geteuid() == 0 && access(lock, 0) == 0)
			goto F0;	/* device found but busy */
		if((lfd = creat(lock, 0444)) < 0)
			goto F0;	/* device found but busy */

		xx = getpid();
		(void)write(lfd, (char*)&xx, sizeof(xx));
		break;	/* we have a device get out of here */
	F0:
		if(!call.line)		/* dial device is busy */
			continue;	/* try to find another */

	F1:
		if(call.line)
			if(found)	/* specific device request */
				rlfd = DV_NT_A;
			else
				rlfd = DV_NT_K;
		else
			if(found)	/* we are dialing */
				rlfd = NO_BD_A;
			else
				rlfd = NO_BD_K;
		goto CLOUT;
	}
	if(intflag == YES)
		rlfd = INTRPT;
	else
		if((rlfd = connect(&call)) < 0)
			undial(rlfd);
		else
			(void)alarm(UPDTE);
CLOUT:
	(void)fclose(Ldevices);
OUT:
	(void)signal(SIGINT, savint);
	(void)signal(SIGHUP, savhup);
	errno = saverr;
	return(rlfd);
}

/***************************************************************
 *	connect: establish dial-out or direct connection.
 *	Negative values returned (-1...-13) are error message indices.
 ***************************************************************/
static int
connect(call)
CALL *call;
{
	struct termio *lvp, lv;
	unsigned u;
	int er=0, dum, fdac, fd=0, t, w, x=0;
	int n1, n2;	/* not used (two words of the frame; the names a guess) */
	int i;
	char *p, sp_code, b[30], c=0;

#ifdef ddt
	if(_debug == YES) {
		say(stderr, "call connect(%o)\n", call);
		dump(call, 0);
	}
#endif

	switch(call->baud) {
		case 110:
			sp_code = (B110 | CSTOPB);
			break;
		case 134:
			sp_code = B134;
			break;
		case 150:
			sp_code = B150;
			break;
		case 300:
			sp_code = B300;
			break;
		case 600:
			sp_code = B600;
			break;
		case 1200:
			sp_code = B1200;
			break;
		case 2400:
			sp_code = B2400;
			break;
		case 4800:
			sp_code = B4800;
			break;
		case 9600:
			sp_code = B9600;
			break;
		default:
			er = ILL_BD;
			goto RTN;
	}
	if((fd = open(cul, O_EXCL | O_RDWR | O_NDELAY)) < 0) {
		perror(cul);
		er = L_PROB;
		goto RTN;
	}
	if(!call->attr)
		lvp = &lv;
	else
		lvp = call->attr;
	lvp->c_cflag |= (CREAD | HUPCL);
	if(!(lvp->c_cflag & CSIZE))
		lvp->c_cflag |= CS8;
	if( (call->telno == NULL ) && (!call->modem) )
		lvp->c_cflag |= CLOCAL;
	else
		lvp->c_cflag &= ~CLOCAL;
#ifdef	ddt
	if(_debug == YES) say(stderr,"value of cflag = %o\n\r", lvp->c_cflag);
#endif
	lvp->c_cflag &= ~CBAUD;
	lvp->c_cflag |= sp_code;
	if((t = ioctl(fd, TCSETA, lvp)) < 0) {
		perror("stty for remote");
		er = L_PROB;
		goto RTN;
	}
#ifdef ddt
	if(_debug == YES)
		dump(call, fd);
#endif
	if(call->telno) {
		do_num[0] = '\0';
		acutype[0] = '\0';
		md_addr[0] = '\0';
		if(getconfig(acuname, linename) <= 0) {
			er = Err_Atyp;
			goto RTN;
		}
		if(get_acap(acutype) <= 0) {
			er = Err_Acap;
			goto RTN;
		}
		if(IF == 'P') {
			if((fdac = open(cua, O_WRONLY)) < 0) {
				perror(cua);
				er = A_PROB;
				goto RTN;
			}
			t = strlen(strcat(strcpy(b, call->telno), ACULAST));
			/* length of number (+10) is first guess for dial time,
			    add 10 sec. for each intermediate dial tone wait */
			for(u=t+10, p=b; p=strchr(p, '='); ++p ,u+=10);
#ifdef ddt
			if(_debug == YES)
				say(stderr, "dialing %s\n", b);
#endif
			(void)alarm((u>50)? 50: u);
			w = write(fdac, b, (unsigned)t); /* dial the number */
			x = errno;
			(void)alarm(0);
			if(w != t) {
				errno = x;
				if(w == -1)
					perror("write to acu");
				else
					say(stderr, "%s: Semaphore failure\n", cul);
				er = (errno == EINTR)? D_HUNG: A_PROB;
				goto RTN;
			}
			(void)close(fdac);	/* dialing is complete */
		} else {
			if((fdac = open(cua, O_EXCL | O_RDWR)) < 0) {
				perror(cua);
				er = A_PROB;
				goto RTN;
			}
			switch(SP) {
				case 110:
					sp_code = (B110 | CSTOPB);
					break;
				case 134:
					sp_code = B134;
					break;
				case 150:
					sp_code = B150;
					break;
				case 300:
					sp_code = B300;
					break;
				case 600:
					sp_code = B600;
					break;
				case 1200:
					sp_code = B1200;
					break;
				case 2400:
					sp_code = B2400;
					break;
				case 4800:
					sp_code = B4800;
					break;
				case 9600:
					sp_code = B9600;
					break;
				default:
					SP = call->baud;
					break;
			}
			lvp = &lv;
			lvp->c_iflag = 0;
			lvp->c_oflag = 0;
			lvp->c_cflag = sp_code | CS8 | CSTOPB | CREAD | HUPCL | CLOCAL;
			lvp->c_lflag = NOFLSH;
			lvp->c_line = 0;
			lvp->c_cc[VINTR] = 0177;
			lvp->c_cc[VQUIT] = 034;
			lvp->c_cc[VERASE] = 010;
			lvp->c_cc[VKILL] = 030;
			lvp->c_cc[6] = 1;
			lvp->c_cc[VTIME] = 0377;
			lvp->c_cc[7] = 0;
			lvp->c_cc[6] = 0;
			if(ioctl(fdac, TCSETA, lvp) < 0) {
				perror("problem with setting ACU port parameters");
				er = A_PROB;
				(void)close(fdac);
				goto RTN;
			}
#ifdef ddt
			if(_debug == YES)
				dump(call, fdac);
#endif
			bld_telno(call->telno, b);
#ifdef ddt
			if(_debug == YES)
				say(stderr, "dialing %s\n", call->telno);
#endif
			for(i = 0; i < RA; i++) {
				(void)alarm(30);
				if(i > 0 && strlen(RD))
					(void)write(fdac, RD, strlen(RD));
				else
					(void)write(fdac, b, strlen(b));
				(void)read(fdac, &c, 1);
				(void)alarm(0);
				if(c == RC || (x = errno) == EINTR)
					break;
				if(i != RA-1 && RW > 0)
					(void)sleep(RW);
			}
			(void)close(fdac);
#ifdef ddt
			/* b[0]: the first character of the number, not the answer c (issue #588) */
			if(_debug == YES && errno != EINTR)
				say(stderr, "`%c' was returned\n", b[0]);
#endif
			if((errno = x) == EINTR) {
				er = D_HUNG;
				say(stderr, "dial interrupted\n");
				/* fdac is closed already (issue #587) */
				(void)write(fdac, AB, strlen(AB));
				goto RTN;
			}
			if(c != RC) {
				er = A_PROB;
				goto RTN;
			}
		}
#ifdef ddt
		if(_debug == YES)
			say(stderr, "dialing complete\n");
#endif
	}
	(void)alarm(10);	/* should answer within 10 seconds */
	dum = open(cul, O_RDWR); /* wait here for carrier */
	x = errno;
	(void)alarm(0);
	if(dum < 0) {
		errno = x;
#ifdef ddt
		if(_debug == YES)
			perror(cul);
#endif
		er = (errno == EINTR)? NO_ANS: L_PROB;
		goto RTN;
	}
	(void)close(dum);	/* the dummy open used for waiting*/
	(void)fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) & ~O_NDELAY);
RTN:
	if(intflag == YES)
		er = INTRPT;
#ifdef ddt
	if(_debug == YES)
		say(stderr, "connect ends eith er=%d, fd=%d\n", er, fd);
#endif
	return(er? er: fd);
}

/***************************************************************
 *	find_dev: find a device pair with the wanted characteristics
 *	      specified in line and baud arguments.
 *	Return pointer to device name for use in lock-out semaphore.
 *	The variables 'cua' and 'cul' will be set to contain the
 *		complete path names of the corresponding devices.
 *	If the L-devices list contains a '0' entry because the
 *		line is direct, the variable 'cua' is set to '\0'.
 ***************************************************************/

static char*
find_dev(iop, call)
FILE *iop;
CALL *call;
{
	char buf[50], typ[4], temp[15], *b;
	int tspeed;

#ifdef ddt
	if(_debug == YES) {
		say(stderr, "call find_dev(%o)\n", call);
		dump(call, 0);
	}
#endif

	if(call->telno == NULL)
		(void)strcpy(typ, "DIR");
	else
		(void)strcpy(typ, "ACU");

	while(fgets(buf, 50, iop) != NULL) {

		if (strchr("# \t\n", buf[0]) != NULL)
			continue;
		if(DIFFER(typ, strtok(buf, " \t")))
			continue;

		(void)strcpy(linename, strtok((char*)0, " \t"));
		(void)strcat(strcpy(cul,DEVDIR), linename);

		if(*(b = strtok((char*)0, " \t")) == '0')
			cua[0] = '\0';
		else {
			(void)strcpy(acuname, b);
			(void)strcat(strcpy(cua, DEVDIR), acuname);
		}

		tspeed = atoi(strtok((char*)0," \t\n"));

		if(call->line) {
			if(strchr((b=call->line), '/') == 0) {
				(void)strcpy(temp, DEVDIR);
				b = strcat(temp, call->line);
			}
			if(DIFFER(b, cul))
				continue;
			call->speed = tspeed;
			if(call->baud == 0)
				call->baud = tspeed;
		}
		if(call->acu) {
			if(strchr((b=call->acu), '/') == 0) {
				(void)strcpy(temp, DEVDIR);
				b = strcat(temp, call->acu);
			}
			if(DIFFER(b, cua))
				continue;
		}
		if(call->telno) {
			if(call->speed != tspeed)
				continue;
		}
		if(call->baud < call->speed)
			continue;
		call->baud = call->speed;
		++found;
		return(1+strrchr(cul, '/'));
	}
	return("");
}

void
undial(rfd)
int rfd;
{
#ifdef ddt
	if(_debug == YES)
		say(stderr, "call undial(%d)\n", rfd);
#endif
	if(rfd > 0)
		(void)close(rfd);
	if(lfd > 0) {
		(void)close(lfd);
		lfd = -1;
		if(unlink(lock) < 0)
			say(stderr, "Can't unlink lock-file\r\n");
#ifdef ddt
		else if(_debug == YES)
			say(stderr, "Lock-file unlinked\r\n");
#endif
	}
	return;
}

static int
alrmcatch()
{
	(void)alarm(UPDTE);
	(void)utime(lock, (struct {long a,b;} *)0);
	(void)signal(SIGALRM, alrmcatch);
}

static int
hupcatch()
{
	undial(rlfd);
}

static int
intcatch()
{
	intflag = YES;
	(void)signal(SIGINT, intcatch);
}

#ifdef ddt
static void
dump(arg, fd)
CALL *arg;
int fd;
{
	struct termio xv;
	int i;

	if(fd > 0) {
		say(stderr, "\r\ndevice status for fd=%d\r\n", fd);
		say(stderr, "F_GETFL=%o\r\n", fcntl(fd, F_GETFL,1));
		if(ioctl(fd, TCGETA, &xv) < 0) {
			char buf[100];
			int x=errno;

			(void)sprintf(buf, "\rtdmp for fd=%d:", fd);
			errno = x;
			perror(buf);
			return;
		}
		say(stderr, "iflag=`%o',", xv.c_iflag);
		say(stderr, "oflag=`%o',", xv.c_oflag);
		say(stderr, "cflag=`%o',", xv.c_cflag);
		say(stderr, "lflag=`%o',", xv.c_lflag);
		say(stderr, "line=`%o'\r\n", xv.c_line);
		say(stderr, "cc[0]=`%o',", xv.c_cc[0]);
		for(i=1; i<8; ++i)
			say(stderr, "[%d]=`%o',", i, xv.c_cc[i]);
		say(stderr, "\r\n");
	}
	say(stderr,"baud=%d, ",arg->baud);
	say(stderr,"speed=%d, ",arg->speed);
	say(stderr,"line=%s, ",arg->line? arg->line: "(null)");
	say(stderr,"acu=%s, ",arg->acu? arg->acu: "(null)");
	say(stderr,"telno=%s\r\n",arg->telno? arg->telno: "(null)");
}
#endif
