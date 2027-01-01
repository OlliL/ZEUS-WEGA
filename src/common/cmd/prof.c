static char sccsid[] = "@[$]prof.c\t1.2  07/24/82 02:33:32 - Zilog Inc";

/*
 *  Print execution profile
 */

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <s.out.h>

typedef	short UNIT;		/* unit of profiling */

struct stat stbuf;
struct	nl {
	char	name[8];
	unsigned value;
	float	time;
	long	ncall;
};

struct hdr {
	UNIT	*lowpc;
	UNIT	*highpc;
	int	ncount;
};

struct nl nl[1200];

struct cnt {
	unsigned cvalue;
	long	cncall;
} cbuf[350];

FILE	*pfile, *nfile;
unsigned highpc;
unsigned lowpc;
unsigned pcl;
unsigned pch;
unsigned bufs;
int	nname;
double	ftime;
double	actime;
double	totime;
double	scale;
struct nl *np;
struct nl *npe;
int	aflg;
int	lflg;
long	symoff;

main(argc, argv)
char **argv;
{
	char *namfil;
	int timcmp(), valcmp();
	int i, overlap;
	struct cnt *cp;
	struct s_exec xbuf;
	struct hdr h;

	argv++;
	namfil = "a.out";
	while (argc>1) {
		if (**argv == '-') {
			if (*++*argv == 'l')
				lflg++;
			if (**argv == 'a')
				aflg = 040;
		} else
			namfil = *argv;
		argc--;
		argv++;
	}
	if((nfile=fopen(namfil,"r"))==NULL) {
		fprintf(stderr, "%s: not found\n", namfil);
		done();
	}
	fread((char *)&xbuf, 1, sizeof(xbuf), nfile);
	if (xbuf.s_magic!=N_MAGIC1 && xbuf.s_magic!=N_MAGIC3) {
		fprintf(stderr, "%s: bad format\n", namfil);
		done();
	}
	symoff = (long)xbuf.s_segt + xbuf.s_imsize;
	if ((xbuf.s_flag&01) == 0)
		symoff += xbuf.s_imsize;
	fseek(nfile, symoff+sizeof(xbuf), 0);
	if((pfile = fopen("mon.out","r")) == NULL) {
		fprintf(stderr, "No mon.out\n");
		done();
	}
	fstat(fileno(pfile), &stbuf);
	fread((char *)&h, sizeof(struct hdr), 1, pfile);
	lowpc = (unsigned)h.lowpc;
	highpc = (unsigned)h.highpc;
	bufs = stbuf.st_size - sizeof(struct hdr) - h.ncount*sizeof(struct cnt);
	fread((char *)cbuf, sizeof(struct cnt), h.ncount, pfile);
	npe = nl;
	for (nname = 0; xbuf.s_syms > 0; xbuf.s_syms -= sizeof(struct s_nlist)) {
		struct s_nlist nbuf;
		fread((char *)&nbuf, sizeof(nbuf), 1, nfile);
		if (nbuf.sn_name[0] & 0200)
			xbuf.s_syms -= longname(&nbuf);
		if (nbuf.sn_type!=N_CODE && nbuf.sn_type!=N_CODE+N_EXT)
			continue;
		if (aflg==0 && nbuf.sn_type!=N_CODE+N_EXT)
			continue;
		npe->value = nbuf.sn_value;
		for (i=0; i<8; i++)
			npe->name[i] = nbuf.sn_name[i];
		npe++;
		nname++;
	}
	if (nname == 0) {
		fprintf(stderr, "%s: no symbols\n", namfil);
		done();
	}
	npe->value = -1;
	npe++;
	for (cp = cbuf; cp < &cbuf[h.ncount]; cp++)
		for (np = nl; np < npe; np++)
			if ((unsigned)(cp->cvalue - np->value) <=10) {
				np->ncall = cp->cncall;
				break;
			}
	qsort(nl, nname, sizeof(struct nl), valcmp);
	scale = highpc - lowpc;
	scale /= bufs/sizeof(UNIT);
	for(i=0;;i++) {
		register j;
		unsigned UNIT ccnt;
		fread((char *)&ccnt, sizeof(ccnt), 1, pfile);
		if(feof(pfile))
			break;
		if (ccnt == 0)
			continue;
		pcl = lowpc + scale*i;
		pch = lowpc + scale*(i+1);
		ftime = ccnt;
		totime += ftime;
		for (j=0; j<nname; j++) {
			if (pch < nl[j].value)
				break;
			if (pcl >= nl[j+1].value)
				continue;
			overlap=(min(pch,nl[j+1].value)-max(pcl,nl[j].value));
			nl[j].time += overlap*ftime/scale;
		}
	}
	if (totime==0.0) {
		fprintf(stderr, "No time accumulated\n");
		done();
	}
	actime = 0;
	printf("    name %%time  cumsecs  #call  ms/call\n");
	if (!lflg)
		qsort(nl, nname, sizeof(struct nl), timcmp);
	for (np = nl; np<npe-1; np++) {
		ftime = np->time/totime;
		actime += np->time;
		printf("%8.8s%6.1f%9.2f", np->name, 100*ftime, actime/60);
		if(np->ncall!=0) {
			printf("%6ld", np->ncall);
			printf(" %7.2f\n", np->time/(np->ncall*.06));
		} else
			printf("\n");
	}
	done();
}

min(a, b)
unsigned a, b;
{
	if (a<b)
		return(a);
	return(b);
}

max(a, b)
unsigned a, b;
{
	if (a>b)
		return(a);
	return(b);
}

valcmp(p1, p2)
struct nl *p1, *p2;
{
	if (p1->value < p2->value)
		return(-1);
	if (p1->value > p2->value)
		return(1);
	return(0);
}

timcmp(p1, p2)
struct nl *p1, *p2;
{
	float d;

	d = p2->time - p1->time;
	if (d > 0.0)
		return(1);
	if (d < 0.0)
		return(-1);
	return(0);
}

/* a name of more than 8 characters: its length is the first byte, the rest stands in the entries behind; the first 8
   characters go into the entry; the size of what was read is returned */
longname(p)
register struct s_nlist *p;
{
	struct s_nlist more[9];
	register int i, n;

	n = ((p->sn_name[0] & 0177) + 5) / 14;
	if (n < 1 || n > 9)
		return(0);
	for (i = 0; i < 7; i++)
		p->sn_name[i] = p->sn_name[i+1];
	fread((char *)more, sizeof(more[0]), n, nfile);
	p->sn_name[7] = more[0].sn_name[0];
	return(n * sizeof(more[0]));
}

done()
{

	exit(0);
}
