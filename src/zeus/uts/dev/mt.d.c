char mtdwstr[] = "@[$]mt.d.c		Rev : 4.2 	06/14/84 19:48:59";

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

mtopen()
{
	u.u_error = ENODEV;
}

mtclose()
{
	u.u_error = ENODEV;
}

mtioctl()
{
	u.u_error = ENODEV;
}

mtstrategy()
{
	u.u_error = ENODEV;
}

mtint(s)
register struct state *s;
{
	prstate(s);
	panic("mt: unexpected interrupt");
	evi();
}

mtread()
{
	u.u_error = ENODEV;
}

mtwrite()
{
	u.u_error = ENODEV;
}
