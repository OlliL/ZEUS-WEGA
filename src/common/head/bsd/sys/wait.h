/*
 * wait.h: the status of a process, as wait gives it.
 */

#ifndef _SYS_WAIT_H_
#define	_SYS_WAIT_H_

union wait	{
	int	w_status;		/* used in syscall */
	struct {
		unsigned	w_Retcode:8;	/* exit code if w_termsig==0 */
		unsigned	w_Coredump:1;	/* core dump indicator */
		unsigned	w_Termsig:7;	/* termination signal */
	} w_T;
	struct {
		unsigned	w_Stopsig:8;	/* signal that stopped us */
		unsigned	w_Stopval:8;	/* == W_STOPPED if stopped */
	} w_S;
};
#define	w_termsig	w_T.w_Termsig
#define	w_coredump	w_T.w_Coredump
#define	w_retcode	w_T.w_Retcode
#define	w_stopval	w_S.w_Stopval
#define	w_stopsig	w_S.w_Stopsig

#define	WSTOPPED	0177

#define	WNOHANG		1	/* dont hang in wait */
#define	WUNTRACED	2	/* no job control here: nothing happens */

#define	WIFSTOPPED(x)	((x).w_stopval == WSTOPPED)
#define	WIFSIGNALED(x)	((x).w_stopval != WSTOPPED && (x).w_termsig != 0)
#define	WIFEXITED(x)	((x).w_stopval != WSTOPPED && (x).w_termsig == 0)
#define	WEXITSTATUS(x)	((x).w_retcode)

#endif
