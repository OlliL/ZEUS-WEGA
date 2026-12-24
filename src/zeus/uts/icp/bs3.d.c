char bs3wstr[] = "@[$]bs3.d.c		Rev : 1.2	05/17/84 11:28:33";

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

bs3open()
{
	u.u_error = ENODEV;
}

bs3close()
{
	u.u_error = ENODEV;
}

bs3ioctl()
{
	u.u_error = ENODEV;
}

bs3read()
{
	u.u_error = ENODEV;
}

bs3write()
{
	u.u_error = ENODEV;
}
