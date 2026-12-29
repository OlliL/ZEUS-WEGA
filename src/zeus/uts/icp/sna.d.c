char snawstr[] = "@[$]sna.d.c		Rev : 1.2	05/17/84 11:29:34";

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

snaopen()
{
	u.u_error = ENODEV;
}

snaclose()
{
	u.u_error = ENODEV;
}

snaioctl()
{
	u.u_error = ENODEV;
}

snaread()
{
	u.u_error = ENODEV;
}

snawrite()
{
	u.u_error = ENODEV;
}
