char lp_wstr[] = "@[$]lpr.d.c		Rev : 4.2 	06/14/84 19:40:41";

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

lp_open()
{
	u.u_error = ENODEV;
}

lp_close()
{
	u.u_error = ENODEV;
}

lp_write()
{
	u.u_error = ENODEV;
}

lpr_int(s)
register struct state *s;
{
	prstate(s);
	panic("lpr: unexpected interrupt");
	evi();
}

lp_sgtty()
{
	u.u_error = ENODEV;
}
