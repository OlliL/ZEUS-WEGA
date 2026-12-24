char zdwstr[] = "@[$]zd.d.c		Rev : 4.3	06/14/84 19:55:34";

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

zdopen()
{
	u.u_error = ENODEV;
}

zdclose()
{
	u.u_error = ENODEV;
}

zdstrategy()
{
	u.u_error = ENODEV;
}

zdint(s)
register struct state *s;
{
	prstate(s);
	panic("zd: unexpected interrupt");
	evi();
}

zdread()
{
	u.u_error = ENODEV;
}

zdwrite()
{
	u.u_error = ENODEV;
}
