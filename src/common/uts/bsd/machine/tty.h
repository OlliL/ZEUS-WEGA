/* tty.h: the terminal of the kernel; it has a TIMEOUT of its own */
#undef	TIMEOUT
#include <sys/tty.h>

/* those of sys/ioctl.h; the rest of it has the names of h/ioctl.h with other numbers */
#define	TIOCGETD	(('t'<<8)|0)
#define	TIOCSETD	(('t'<<8)|1)
