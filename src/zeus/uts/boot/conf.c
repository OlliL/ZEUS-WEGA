/*
 * the device switch of the boot program (ZEUS 3.21)
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

char	confwstr[] = "@[$]conf.c		Rev : 4.6	06/28/84 17:42:52";

devread(io)
register struct iob *io;
{
	return((*devsw[io->i_ino.i_dev].dv_strategy)(io, READ));
}

devwrite(io)
register struct iob *io;
{
	return((*devsw[io->i_ino.i_dev].dv_strategy)(io, WRITE));
}

devioctl(io, cmd)
register struct iob *io;
{
	return((*devsw[io->i_ino.i_dev].dv_ioctl)(io, cmd));
}

devopen(io)
register struct iob *io;
{
	return((*devsw[io->i_ino.i_dev].dv_open)(io));
}

devclose(io)
register struct iob *io;
{
	return((*devsw[io->i_ino.i_dev].dv_close)(io));
}

nullsys()
{
}

int	zdstrategy();
int	ctstrategy(), ctopen(), ctclose(), ctioctl();
int	smdstrategy(), smdopen(), smdioctl();
int	mdstrategy(), mdopen(), mdioctl();
int	mtstrategy(), mtopen(), mtclose(), mtioctl();

struct devsw devsw[] = {
	"zd",	zdstrategy,	nullsys,	nullsys,	nullsys,
	"ct",	ctstrategy,	ctopen,		ctclose,	ctioctl,
	"smd",	smdstrategy,	smdopen,	nullsys,	smdioctl,
	"md",	mdstrategy,	mdopen,		nullsys,	mdioctl,
	"mt",	mtstrategy,	mtopen,		mtclose,	mtioctl,
	0,	0,		0,		0,		0
};

/* the serial ports of the console, the addresses of the controllers */
struct {
	int	s_port, s_x;		/* s_x: not used */
} sioport[2] = {
	0xff81, 0xffa1,
	0xff83, 0xffa3
};
int	sioauto = 0;			/* not used; its name is guessed */
int	console = 1;
int	ctbase = 0x40;			/* not used: ct has the number itself */
unsigned zdbase = 0x8000;
