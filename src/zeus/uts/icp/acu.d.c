char acuwstr[] = "@[$]acu.d.c		Rev : 1.2	05/17/84 10:59:16";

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

acuopen()
{
	u.u_error = ENODEV;
}

acuclose()
{
	u.u_error = ENODEV;
}

acuioctl()
{
	u.u_error = ENODEV;
}

acuread()
{
	u.u_error = ENODEV;
}

acuwrite()
{
	u.u_error = ENODEV;
}
