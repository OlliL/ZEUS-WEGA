char ilpwstr[] = "@[$]ilp.d.c		Rev : 4.2	05/17/84 11:28:41";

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

ilpopen()
{
	u.u_error = ENODEV;
}

ilpclose()
{
	u.u_error = ENODEV;
}

ilp_sgtty()
{
	u.u_error = ENODEV;
}

ilpwrite()
{
	u.u_error = ENODEV;
}
