/* @[$]signal.h	1.1  06/11/84 12:31:19 - Zilog Inc */
/*
 * signals: dont change
 */

#ifdef INET
# define NSIG		32
#else
# define NSIG		20
#endif

/*
 * No more than 32 signals (1-32) because they are stored in bits in a long.
 */
# define SIGHUP		1	/* hangup 			*/
# define SIGINT		2	/* interrupt (rubout) 		*/
# define SIGQUIT	3	/* quit (FS) 			*/
# define SIGILL		4	/* illegal instruction 		*/
# define SIGTRAP	5	/* trace or breakpoint 		*/
# define SIGIOT		6	/* iot 				*/
# define SIGEMT		7	/* emt 				*/
# define SIGFPE		8	/* floating exception 		*/
# define SIGKILL	9	/* kill, uncatchable termination*/
# define SIGBUS		10	/* bus error 			*/
# define SIGSEG		11	/* segmentation violation 	*/
# define SIGSEGV	11	/* segmentation violation 	*/
# define SIGSYS		12	/* bad system call 		*/
# define SIGPIPE	13	/* end of pipe 			*/
# define SIGALRM	14	/* alarm clock 			*/
# define SIGTRM		15	/* catchable termination 	*/
# define SIGTERM	15	/* catchable termination 	*/
# define SIGUSR1	16	/* user defined signal 1 	*/
# define SIGUSR2	17	/* user defined signal 2 	*/
# define SIGCLD		18	/* child death 			*/
# define SIGPWR		19	/* power fail 			*/
#ifdef INET
# define SIGCHLD	SIGCLD	/* the name in BSD		*/
# define SIGURG		20	/* urgent data on a socket	*/
# define SIGIO		21	/* a file is ready		*/
# define SIGTSTP	22	/* no job control: ignored	*/
# define SIGCONT	23	/* the same			*/
# define SIGTTIN	24	/* the same			*/
# define SIGTTOU	25	/* the same			*/
# define SIGWINCH	26	/* new size of the window	*/
	/* what does nothing when there is no handler */
# define SIGNOOP	((1L<<(SIGURG-1))|(1L<<(SIGIO-1))|(1L<<(SIGTSTP-1))|\
			(1L<<(SIGCONT-1))|(1L<<(SIGTTIN-1))|(1L<<(SIGTTOU-1))|(1L<<(SIGWINCH-1)))

# ifndef SIG_BLOCK		/* sys/param.h of WEGA includes this file too */
	/* sigaction, sigprocmask */
typedef	unsigned long	sigset_t;
struct	sigaction
{
	int		(*sa_handler)();
	sigset_t	sa_mask;	/* held back while it runs	*/
	int		sa_flags;
};
# define sigmask(n)	(1L<<((n)-1))
# define SIG_BLOCK	1
# define SIG_UNBLOCK	2
# define SIG_SETMASK	3
# endif
#endif

#if RT
#define	SIGQIT	3	/* quit 				*/
#define	SIGTRC	5	/* trace trap (not reset when caught) 	*/
#endif
