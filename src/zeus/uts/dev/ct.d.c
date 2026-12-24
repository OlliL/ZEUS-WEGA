char ctcwstr[] = "@[$]ct.d.c		Rev : 4.2	06/14/84 19:37:52";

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

ctopen()
{
	u.u_error = ENODEV;
}

ctclose()
{
	u.u_error = ENODEV;
}

ctioctl()
{
	u.u_error = ENODEV;
}

ctstrategy()
{
	u.u_error = ENODEV;
}

ctint(s)
struct state *s;
{
	prstate(s);
	panic("ct: unexpected interrupt\n");
}

ctread()
{
	u.u_error = ENODEV;
}

ctwrite()
{
	u.u_error = ENODEV;
}
