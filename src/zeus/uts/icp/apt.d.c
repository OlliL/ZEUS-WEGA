char aptwstr[] = "@[$]apt.d.c		Rev : 1.2	05/17/84 11:28:30";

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

aptopen()
{
	u.u_error = ENODEV;
}

aptclose()
{
	u.u_error = ENODEV;
}

aptioctl()
{
	u.u_error = ENODEV;
}

aptread()
{
	u.u_error = ENODEV;
}

aptwrite()
{
	u.u_error = ENODEV;
}
