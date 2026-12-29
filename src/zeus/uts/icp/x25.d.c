char x25wstr[] = "@[$]x25.d.c		Rev : 1.2	05/17/84 11:29:38";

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

x25open()
{
	u.u_error = ENODEV;
}

x25close()
{
	u.u_error = ENODEV;
}

x25ioctl()
{
	u.u_error = ENODEV;
}

x25read()
{
	u.u_error = ENODEV;
}

x25write()
{
	u.u_error = ENODEV;
}
