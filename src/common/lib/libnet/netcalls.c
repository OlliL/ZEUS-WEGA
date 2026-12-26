/*
 * netcalls.c: the system calls of the network. The kernel fetches the arguments from memory, as they stand in the parameter list
 * of C, packed (src/common/uts/net/netsys.c: netent).
 */

#include <netnames.h>

socket(af, type, protocol)
int af;
int type;
int protocol;
{
	struct {
		int a0;
		int a1;
		int a2;
	} u;

	u.a0 = af;
	u.a1 = type;
	u.a2 = protocol;
	return(netcall(128, (char *)&u));
}

bind(s, name, namelen)
int s;
char *name;
int namelen;
{
	struct {
		int a0;
		char *a1;
		int a2;
	} u;

	u.a0 = s;
	u.a1 = name;
	u.a2 = namelen;
	return(netcall(129, (char *)&u));
}

listen(s, backlog)
int s;
int backlog;
{
	struct {
		int a0;
		int a1;
	} u;

	u.a0 = s;
	u.a1 = backlog;
	return(netcall(130, (char *)&u));
}

accept(s, name, anamelen)
int s;
char *name;
char *anamelen;
{
	struct {
		int a0;
		char *a1;
		char *a2;
	} u;

	u.a0 = s;
	u.a1 = name;
	u.a2 = anamelen;
	return(netcall(131, (char *)&u));
}

connect(s, name, namelen)
int s;
char *name;
int namelen;
{
	struct {
		int a0;
		char *a1;
		int a2;
	} u;

	u.a0 = s;
	u.a1 = name;
	u.a2 = namelen;
	return(netcall(132, (char *)&u));
}

shutdown(s, how)
int s;
int how;
{
	struct {
		int a0;
		int a1;
	} u;

	u.a0 = s;
	u.a1 = how;
	return(netcall(133, (char *)&u));
}

socketpair(domain, type, protocol, rsv)
int domain;
int type;
int protocol;
char *rsv;
{
	struct {
		int a0;
		int a1;
		int a2;
		char *a3;
	} u;

	u.a0 = domain;
	u.a1 = type;
	u.a2 = protocol;
	u.a3 = rsv;
	return(netcall(134, (char *)&u));
}

send(s, buf, len, flags)
int s;
char *buf;
int len;
int flags;
{
	struct {
		int a0;
		char *a1;
		int a2;
		int a3;
	} u;

	u.a0 = s;
	u.a1 = buf;
	u.a2 = len;
	u.a3 = flags;
	return(netcall(135, (char *)&u));
}

sendto(s, buf, len, flags, to, tolen)
int s;
char *buf;
int len;
int flags;
char *to;
int tolen;
{
	struct {
		int a0;
		char *a1;
		int a2;
		int a3;
		char *a4;
		int a5;
	} u;

	u.a0 = s;
	u.a1 = buf;
	u.a2 = len;
	u.a3 = flags;
	u.a4 = to;
	u.a5 = tolen;
	return(netcall(136, (char *)&u));
}

sendmsg(s, msg, flags)
int s;
char *msg;
int flags;
{
	struct {
		int a0;
		char *a1;
		int a2;
	} u;

	u.a0 = s;
	u.a1 = msg;
	u.a2 = flags;
	return(netcall(137, (char *)&u));
}

recv(s, buf, len, flags)
int s;
char *buf;
int len;
int flags;
{
	struct {
		int a0;
		char *a1;
		int a2;
		int a3;
	} u;

	u.a0 = s;
	u.a1 = buf;
	u.a2 = len;
	u.a3 = flags;
	return(netcall(138, (char *)&u));
}

recvfrom(s, buf, len, flags, from, fromlenaddr)
int s;
char *buf;
int len;
int flags;
char *from;
char *fromlenaddr;
{
	struct {
		int a0;
		char *a1;
		int a2;
		int a3;
		char *a4;
		char *a5;
	} u;

	u.a0 = s;
	u.a1 = buf;
	u.a2 = len;
	u.a3 = flags;
	u.a4 = from;
	u.a5 = fromlenaddr;
	return(netcall(139, (char *)&u));
}

recvmsg(s, msg, flags)
int s;
char *msg;
int flags;
{
	struct {
		int a0;
		char *a1;
		int a2;
	} u;

	u.a0 = s;
	u.a1 = msg;
	u.a2 = flags;
	return(netcall(140, (char *)&u));
}

setsockopt(s, level, name, val, valsize)
int s;
int level;
int name;
char *val;
int valsize;
{
	struct {
		int a0;
		int a1;
		int a2;
		char *a3;
		int a4;
	} u;

	u.a0 = s;
	u.a1 = level;
	u.a2 = name;
	u.a3 = val;
	u.a4 = valsize;
	return(netcall(141, (char *)&u));
}

getsockopt(s, level, name, val, avalsize)
int s;
int level;
int name;
char *val;
char *avalsize;
{
	struct {
		int a0;
		int a1;
		int a2;
		char *a3;
		char *a4;
	} u;

	u.a0 = s;
	u.a1 = level;
	u.a2 = name;
	u.a3 = val;
	u.a4 = avalsize;
	return(netcall(142, (char *)&u));
}

getsockname(fdes, asa, alen)
int fdes;
char *asa;
char *alen;
{
	struct {
		int a0;
		char *a1;
		char *a2;
	} u;

	u.a0 = fdes;
	u.a1 = asa;
	u.a2 = alen;
	return(netcall(143, (char *)&u));
}

getpeername(fdes, asa, alen)
int fdes;
char *asa;
char *alen;
{
	struct {
		int a0;
		char *a1;
		char *a2;
	} u;

	u.a0 = fdes;
	u.a1 = asa;
	u.a2 = alen;
	return(netcall(144, (char *)&u));
}

select(nd, in, ou, ex, tv)
int nd;
char *in;
char *ou;
char *ex;
char *tv;
{
	struct {
		int a0;
		char *a1;
		char *a2;
		char *a3;
		char *a4;
	} u;

	u.a0 = nd;
	u.a1 = in;
	u.a2 = ou;
	u.a3 = ex;
	u.a4 = tv;
	return(netcall(145, (char *)&u));
}
