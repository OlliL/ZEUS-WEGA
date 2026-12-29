char icpwstr[] = "@[$]icp.d.c		Rev : 4.2	05/16/84 19:04:12";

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

icpopen()
{
	u.u_error = ENODEV;
}

icpclose()
{
	u.u_error = ENODEV;
}

icpioctl()
{
	u.u_error = ENODEV;
}

icpint(s)
register struct state *s;
{
	prstate(s);
	panic("Unexpected interrupt");
	evi();
}

icpread()
{
	u.u_error = ENODEV;
}

icpwrite()
{
	u.u_error = ENODEV;
}
