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
int	ctstrategy(), ctopen(), ctclose(), ctcommand();
int	smdstrategy(), smdopen(), smdcommand();
int	mdstrategy(), mdopen(), mdcommand();
int	mtstrategy(), mtopen(), mtclose(), mtcommand();

struct devsw devsw[] = {
	"zd",	zdstrategy,	nullsys,	nullsys,	nullsys,
	"ct",	ctstrategy,	ctopen,		ctclose,	ctcommand,
	"smd",	smdstrategy,	smdopen,	nullsys,	smdcommand,
	"md",	mdstrategy,	mdopen,		nullsys,	mdcommand,
	"mt",	mtstrategy,	mtopen,		mtclose,	mtcommand,
	0,	0,		0,		0,		0
};

/* the serial ports of the console, the addresses of the controllers */
struct {
	int	s_port, s_x;		/* s_x: not used */
} ttyaddrs[2] = {
	0xff81, 0xffa1,
	0xff83, 0xffa3
};
int	pdisk = 0;			/* not used */
int	console = 1;
int	ctioaddr = 0x40;			/* not used: ct has the number itself */
unsigned zdioaddr = 0x8000;
