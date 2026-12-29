char olywstr[] = "@[$]oly.d.c		Rev : 1.2	05/17/84 11:29:31";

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

olyopen()
{
	u.u_error = ENODEV;
}

olyclose()
{
	u.u_error = ENODEV;
}

olyioctl()
{
	u.u_error = ENODEV;
}

olyread()
{
	u.u_error = ENODEV;
}

olywrite()
{
	u.u_error = ENODEV;
}
