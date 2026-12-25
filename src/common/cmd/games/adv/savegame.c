/* savegame.c - save a suspended game: the advsaver, a header, the data */

#include <s.out.h>
#include "hdr.h"

char *sbrk();

savegame(cmdfile,outfile)
char *cmdfile,*outfile;
{       register int i,fd;
	char *c;
	int fdaout,size;
	int counter;
	int x[6];
	char buff[1024],pwbuf[120];
	struct s_exec header;
	struct segt seg;
	int fs;
#ifdef WEGA
	fdaout=open("/z/games/lib/advheader",0);
#else
	fdaout=open("/usr/games/lib/advheader",0);
#endif
	if (fdaout<0) return(-1);
	if ((fd=open(outfile,0))>0)
	{       printf("Can't use an existing file\n");
		close(fd);
		return(-1);
	}
	if ((fd=creat(outfile,0755))== -1)
	{       printf("Cannot create %s\n",outfile);
		return(-1);
	}
	read(fdaout,&header,sizeof header);
	read(fdaout,&seg,sizeof seg);
	header.s_bss = 0;
	header.s_syms = 0;
	seg.sg_data = 0;
	seg.sg_bss = 0;
	switch (header.s_magic)
	{   case N_MAGIC1:
		c = (char *) seg.sg_code;
		seg.sg_data=sbrk(0)-c;
		break;
	    case N_MAGIC3:
		c = 0;
		seg.sg_data=(int)sbrk(0);
		break;
	    default:
		printf("you are not here\n");
		exit(3);
	}
	if (seg.sg_data==0) return(-1);
#ifdef WEGA
	fs=open("/z/games/lib/advsaver",0);
#else
	fs=open("/usr/games/lib/advsaver",0);
#endif
	if (fs<0)
#ifdef WEGA
	{       perror("/z/games/lib/advsaver");
#else
	{       perror("/usr/games/lib/advsaver");
#endif
		close(fd);
		return(-1);
	}
	read(fs,buff,1024);
	write(fd,buff,1024);
	close(fs);
	write(fd,&header,sizeof header);
	write(fd,&seg,sizeof seg);
	write(fd,c,seg.sg_data);
	close(fd);
}
