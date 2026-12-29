/* save (III)   J. Gillogly
 * save user core image for restarting
 * usage: save(<command file (argv[0] from main)>,<output file>)
 * bugs
 *   -  impure code (i.e. changes in instructions) is not handled
 *      (but people that do that get what they deserve)
 */

#include <s.out.h>
#include "hdr.h"

long filesize;                  /* accessible to caller         */

char *sbrk();

save(cmdfile,outfile)                   /* save core image              */
char *cmdfile,*outfile;
{       register int i,fd;
	char *c;
	int fdaout;
	long counter;
	char buff[512],pwbuf[120];
	struct s_exec header;
	struct segt seg;
	fdaout=getcmd(cmdfile);         /* open command wherever it is  */
	if (fdaout<0) return(-1);       /* can do nothing without text  */
	if ((fd=open(outfile,0))>0)     /* this restriction is so that  */
	{       printf("Can't use an existing file\n"); /* we don't try */
		close(fd);              /* to write over the commnd file*/
		return(-1);
	}
	if ((fd=creat(outfile,0755))== -1)
	{       printf("Cannot create %s\n",outfile);
		return(-1);
	}
	/* can get the text segment from the command that we were
	 * called with, and change all data from uninitialized to
	 * initialized.  It will start at the top again, so the user
	 * is responsible for checking whether it was restarted
	 * could ignore sbrks and breaks for the first pass
	 */
	read(fdaout,&header,sizeof header);/* get the header       */
	read(fdaout,&seg,sizeof seg);
	header.s_bss = 0;                  /* no data uninitialized        */
	header.s_syms = 0;                 /* throw away symbol table      */
	seg.sg_data = 0;
	seg.sg_bss = 0;
	switch (header.s_magic)            /* find data segment            */
	{   case N_MAGIC1:                 /* non sharable code            */
		c = (char *) seg.sg_code;  /* data starts right after text */
		seg.sg_data=sbrk(0)-c;     /* current size (incl allocs)   */
		break;
	    case N_MAGIC3:                 /* sharable with split i/d      */
		c = 0;                     /* can't reach text             */
		seg.sg_data=(int)sbrk(0);  /* current size (incl allocs)   */
		break;
	    default:
		printf("you are not here\n");
		exit(3);
	}
	header.s_imsize=(long)(unsigned)seg.sg_code+(unsigned)seg.sg_data;
	filesize=header.s_imsize+sizeof header+sizeof seg;
	write(fd,&header,sizeof header);   /* make the new header          */
	write(fd,&seg,sizeof seg);
	counter=(unsigned)seg.sg_code;               /* size of text                 */
	while (counter>512)                /* copy 512-byte blocks         */
	{       read(fdaout,buff,512);     /* as long as possible          */
		write(fd,buff,512);
		counter -= 512;
	}
	read(fdaout,buff,(int)counter);         /* then pick up the rest        */
	write(fd,buff,(int)counter);
	write(fd,c,seg.sg_data);           /* write all data in 1 glob     */
	close(fd);
}

getcmd(command)         /* get command name (wherever it is) like shell */
char *command;
{       register char *s,*t;
	char buf[120],fname[120];
	int fd,uid;
	if ((fd=open(command,0))>=0) return(fd);
	uid=getuid();
	if (getpw(uid,buf)!=0)
	{       printf("Couldn't open password file to get bin directory\n");
		return(-1);
	}
	s=buf;
	while (*s++!=':');
	while (*s++!=':');
	while (*s++!=':');
	while (*s++!=':');
	while (*s++!=':');              /* the home directory           */
	for (t=fname; *s!=':';) *t++ = *s++;
	for (s="/bin/"; *s;) *t++ = *s++;
	for (s=command; *s;) *t++ = *s++;
	*t=0;
	if ((fd=open(fname,0))>0) return(fd);
	t=fname;
	for (s="/bin/"; *s;) *t++ = *s++;
	for (s=command; *s;) *t++ = *s++;
	*t=0;
	if ((fd=open(fname,0))>0) return(fd);
	t=fname;
	for (s="/usr/bin/"; *s;) *t++ = *s++;
	for (s=command; *s;) *t++ = *s++;
	*t=0;
	if ((fd=open(fname,0))>0) return(fd);
	printf("Couldn't open %s\n",fname);
	return(-1);
}
