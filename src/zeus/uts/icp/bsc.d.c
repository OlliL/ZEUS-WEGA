char bscwstr[] = "@[$]bsc.d.c		Rev : 1.2	05/17/84 11:28:37";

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

bscopen()
{
	u.u_error = ENODEV;
}

bscclose()
{
	u.u_error = ENODEV;
}

bscioctl()
{
	u.u_error = ENODEV;
}

bscread()
{
	u.u_error = ENODEV;
}

bscwrite()
{
	u.u_error = ENODEV;
}
