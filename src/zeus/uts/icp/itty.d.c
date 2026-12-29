char ittywstr[] = "@[$]itty.d.c		Rev : 1.2	05/17/84 11:29:27";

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

ttzopen()
{
	u.u_error = ENODEV;
}

ttzclose()
{
	u.u_error = ENODEV;
}

ttzioctl()
{
	u.u_error = ENODEV;
}

ttzread()
{
	u.u_error = ENODEV;
}

ttzwrite()
{
	u.u_error = ENODEV;
}
