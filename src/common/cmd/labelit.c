static char sccsid[] = "@[$]labelit.c\t3.4  06/12/84 19:33:47 - Zilog Inc";

#include <stdio.h>
#include <sys/param.h>
#include <sys/filsys.h>
#include <signal.h>
#define DEV 1
#define FSNAME 2
#define VOLUME 3
 /* write fsname, volume # on disk superblock */
struct {
	char fill1[BSIZE];
	struct filsys fs;
	char fill2[5120 - BSIZE - sizeof(struct filsys)];
} super;
#define IFTAPE(s) (equal(s,"/dev/rmt",8)||equal(s,"rmt",3) \
	|| equal(s,"/dev/rct",8)||equal(s,"rct",3) \
	|| equal(s,"/dev/srmt",9)||equal(s,"srmt",4) \
	|| equal(s,"/dev/snrmt",10)||equal(s,"snrmt",5) \
	|| equal(s,"/dev/frmt",9)||equal(s,"frmt",4) \
	|| equal(s,"/dev/fsrmt",10)||equal(s,"fsrmt",5) \
	|| equal(s,"/dev/nrmt",9)||equal(s,"nrmt",4) \
	|| equal(s,"/dev/nrct",9)||equal(s,"nrct",4) \
	|| equal(s,"/dev/fnrmt",10)||equal(s,"fnrmt",5) \
	|| equal(s,"/dev/fsnrmt",11)||equal(s,"fsnrmt",6))
struct {
	char	t_magic[8];
	char	t_volume[6];
	char	t_reels,
		t_reel;
	long	t_time;
	long	t_length;
	long	t_dens;
	char	t_ffinode[6];
	char	t_fill[478];
} Tape_hdr;
int	fsi, fso;
long	curtime;
int	i;
char	ffinode[6];

sigalrm()
{
	signal(SIGALRM, sigalrm);
}

main(argc, argv) char **argv; {

	signal(SIGALRM, sigalrm);

	if(argc!=4 && argc!=2 && argc!=5 && argc!=6)
		showusage();
	if(argc==6)
		strncpy(ffinode, argv[5], sizeof ffinode - 1);
	if(argc>=5) {
		if(strcmp(argv[4], "-n")!=0)
			showusage();
		if(!IFTAPE(argv[DEV])) {
			fprintf(stderr, "labelit: `-n' option for tape only\n");
			exit(2);
		}
		printf("Skipping label check!\n");
		label(argv);
	}

	if((fsi = open(argv[DEV],0)) < 0) {
		fprintf(stderr, "labelit: cannot open device\n");
		exit(2);
	}

	if(IFTAPE(argv[DEV])) {
		alarm(5);
		read(fsi, &Tape_hdr, BSIZE);
		alarm(0);
		if(!equal(Tape_hdr.t_magic, "Volcopy", 7)
		&& !equal(Tape_hdr.t_magic, "Finc", 4)) {
			fprintf(stderr, "labelit: tape not labelled!\n");
			exit(2);
		}
		printf("%s tape volume: %s, ff inode: %s, reel %d of %d reels\n",
			Tape_hdr.t_magic, Tape_hdr.t_volume, Tape_hdr.t_ffinode,
			Tape_hdr.t_reel, Tape_hdr.t_reels);
		printf("Written: %s", ctime(&Tape_hdr.t_time));
		if(argc==2 && Tape_hdr.t_reel>1)
			exit(0);
	}
	sleep(2);
	if((i=read(fsi, &super, 5120)) != 5120)  {
		fprintf(stderr, "labelit: cannot read superblock\n");
		exit(2);
	}

	printf("Current fsname: %.6s, Current volname: %.6s,",
		super.fs.s_fname,super.fs.s_fpack, super.fs.s_fsize);
	printf(" Blocks: %ld, Inodes: %d\nFS Units: 512b, ",
		super.fs.s_fsize, (super.fs.s_isize - 2) * 8);
	printf("Date last updated: %s", ctime(&super.fs.s_time));
	if(argc==2)
		exit(0);
	label(argv);
}

equal(s1, s2, ct)
char *s1, *s2;
int ct;
{
	register i;

	for(i=0; i<ct; ++i) {
		if(*s1 == *s2) {;
			if(*s1 == '\0') return(1);
			s1++; s2++;
			continue;
		} else return(0);
	}
	return(1);
}

label(argv)
char **argv;
{
	printf("NEW fsname = %.6s, NEW volname = %.6s, NEW ff inode = %.6s -- DEL if wrong!!\n",
		argv[FSNAME], argv[VOLUME], ffinode);
	sleep(10);
	strncpy(super.fs.s_fname, argv[FSNAME], 6);
	strncpy(super.fs.s_fpack, argv[VOLUME], 6);
	if(fsi >= 0)
		close(fsi);
	fso = open(argv[DEV],1);
	if(IFTAPE(argv[DEV])) {
		strcpy(Tape_hdr.t_magic, "Volcopy");
		sprintf(Tape_hdr.t_volume, "%.6s", argv[VOLUME]);
		strcpy(Tape_hdr.t_ffinode, ffinode);
		if(write(fso, &Tape_hdr, BSIZE) < 0) {
			fprintf(stderr, "labelit cannot write label\n");
			exit(2);
		}
	}
	if(write(fso, &super, 5120) < 0) {
		fprintf(stderr, "labelit cannot write label\n");
		exit(2);
	}
	exit(0);
}

showusage()
{
	fprintf(stderr,"Usage: labelit /dev/r??? [fsname volume [-n [ff_inode]]]\n");
	exit(2);
}
