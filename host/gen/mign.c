/* mign (host only): ../../src/common/cmd/cref/mign.c built for the host (hrun of ../release/hbin.sh; port rules:
   ../HANDOFF_wega_disasm.md): the int of WEGA as int16_t (the hash wraps there), the file written big-endian */
# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>
# include <fcntl.h>
# include <unistd.h>
# include "mcons.h"

struct htab;
int search(char *symbol, int length, struct htab *params, int install);
void err(char *a, char *b) __attribute__((noreturn));
int gen(void);
FILE	*ibuf;
struct	htab	{
		int	hsiz;
		short	ssiz;
		int	nsym;
		int	curb;
		short	*hptr;
		char	*symt;
		};

struct	htab	xtab;

short	ipsp[PTRI];
char	issp[CHARI];
/* host: a 16 bit word big-endian, as the write(ofile, &i, 2) of the Z8000 */
static int put16(int fd, int v)
{
	unsigned char b[2];

	b[0] = (unsigned)v >> 8;
	b[1] = v;
	return write(fd, b, 2);
}

int search(char *symbol, int length, struct htab *params, int install)
{
	char	*sp,*p;
	int	curb,hsiz,nsym;
	short	*hptr,ssiz;
	char	*symt;
	int16_t	h;	/* host: the int of WEGA */
	int	i,j;

	hptr = params->hptr;
	hsiz = params->hsiz;
	symt = params->symt;
	ssiz = params->ssiz;
	curb = params->curb;
	nsym = params->nsym;

	symbol[length] = '\0';
	sp = symbol;

	i = length;
	h = 1;
	while(i--)
		h = (int16_t)(h * *sp++);	/* host: the product of WEGA (16 bits) */

	if(h == -0100000)h = 1;	/* host: 0100000 is the int -32768 of WEGA */
	h = h<0?(int16_t)(-h)%hsiz:h%hsiz;	/* host: -(-32768) stays -32768 on WEGA (excluded above) */
	if(h == 0)	h++;
/*	printf("%s %d\n",symbol,h);	 *DEBUG*/

	while((p = &symt[hptr[h]]) > symt) {
		j = length + 1;
		sp = symbol;
		while(j--) {
			if(*p++ != *sp++)	goto no;
		}
		return(*p);
no:
		h = (h + h)%hsiz;
	}
	if(install) {
		if(++nsym >= hsiz)	err("too many","symbols");

		hptr[h] = curb;
		length++;
		if((short)(curb + length) >= ssiz)	err("too many","chars");

		while(length--)
			symt[curb++] = *symbol++;
		symt[curb++] = install;
		params->curb = curb;
		params->nsym = nsym;
	}
	return(0);
}

int main(int argc, char **argv)
{

	int	ofile,i,error,val;
	char t[20];

	if(argc != 3)exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */

	if((ibuf = fopen(argv[1],"r")) == NULL)err("open",argv[1]);

	ofile = creat(argv[2],0644);
	if(ofile < 0)err("creat",argv[2]);

	xtab.hptr = ipsp;
	xtab.symt = issp;
	xtab.hsiz = PTRI;
	xtab.ssiz = CHARI;
	xtab.nsym = 0;
	xtab.curb = 1;

	i = xtab.hsiz;
	while(i)xtab.hptr[--i] = 0;

	i = -1;
	while((t[++i] = getc(ibuf)) >= 0){
		if(t[i] == '\n'){
			i = search(t,i,&xtab,1);
			i = -1;
		} else {
			if(t[i] == '\t') {
				val = gen();
				search(t,i,&xtab,val);
				i = -1;
			}
		}
	}

/*	printf("collisions = %d\nsymbols = %d\n",ncol,nsym);  *INSTR*/
	i = 0100200;
	error = put16(ofile,i);	/* host: big-endian */
	if(error < 0)err("write",argv[2]);
	i = 2*xtab.hsiz;
	error = put16(ofile,i);	/* host: big-endian */
	if(error < 0)err("write",argv[2]);
	error = put16(ofile,xtab.ssiz);	/* host: big-endian */
	if(error < 0)err("write",argv[2]);
	{ int k; for(k=0; k<i/2 && error>=0; k++) error = put16(ofile,xtab.hptr[k]); }	/* host: the shorts big-endian */
	if(error < 0)err("write",argv[2]);
	error = write(ofile,xtab.symt,xtab.ssiz);
	if(error < 0)err("write",argv[2]);
	exit(0);
}

void err(char *a, char *b)
{
	printf("%s %s\n",a,b);
	exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */
}

int gen(void)
{
	int i,v;

	v = 0;
	while((i = getc(ibuf)) != EOF) {
		if(i == '\n')	break;
		v = v*10 + (i - '0');
	}
	return(v);
}
