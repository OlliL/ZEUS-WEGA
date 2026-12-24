char smdwstr[] = "@[$]smd.d.c		Rev : 4.4	06/14/84 19:52:48";

/*
 * The dummy of the driver, linked when the device is not configured (sysgen).
 */

#include <sys/signal.h>
#include <sys/param.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/dir.h>
#include <sys/state.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/user.h>

smdopen()
{
	u.u_error = ENODEV;
}

smdclose()
{
	u.u_error = ENODEV;
}

smdioctl()
{
	u.u_error = ENODEV;
}

smdstrategy()
{
	u.u_error = ENODEV;
}

smdint(s)
register struct state *s;
{
	prstate(s);
	panic("smd: unexpected interrupt");
	evi();
}

smdread()
{
	u.u_error = ENODEV;
}

smdwrite()
{
	u.u_error = ENODEV;
}
