char mdwstr[] = "@[$]md.d.c		Rev : 4.4	06/14/84 19:43:56";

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

mdopen()
{
	u.u_error = ENODEV;
}

mdclose()
{
	u.u_error = ENODEV;
}

mdioctl()
{
	u.u_error = ENODEV;
}

mdstrategy()
{
	u.u_error = ENODEV;
}

mdint(s)
register struct state *s;
{
	prstate(s);
	panic("md: unexpected interrupt");
	evi();
}

mdread()
{
	u.u_error = ENODEV;
}

mdwrite()
{
	u.u_error = ENODEV;
}
