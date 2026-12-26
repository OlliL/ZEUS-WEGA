/*
 * wait3.c, seteuid, setegid: system calls of BSD in the kernel for the network
 */

wait3(status, options, rusage)
int *status;
char *rusage;
{
	struct {
		int	*status;
		int	options;
		char	*rusage;
	} u;

	u.status = status;
	u.options = options;
	u.rusage = rusage;
	return(netcall(151, (char *)&u));
}

seteuid(uid)
{

	return(netcall(152, (char *)&uid));
}

setegid(gid)
{

	return(netcall(153, (char *)&gid));
}
