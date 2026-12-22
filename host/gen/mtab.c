/* mtab (host only): ../../src/common/cmd/cref/mtab.c built for the host (hrun of ../release/hbin.sh; port rules:
   ../HANDOFF_wega_disasm.md): the table of shorts written big-endian */
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>
# include "econs.h"

void error(int a) __attribute__((noreturn));
int find(char *a[], char b[], int c);
int rword(void);
void move(char *a, char *b);
struct	{
		short	cl[NUMC];
	}tab[NUMS];
char	state[NUMS][8];
char	class[NUMC][8];
char	act[NUMA][8];
char	def[NUMS][8];
char	temp[8];

char	*st[NUMS];
char	*df[NUMS];
char	*cl[NUMC];
char	*ac[NUMA];

FILE *fin;
int	t1;
int	t2;


int main(int argc, char **argv)
{

	char	fl,nlfl,c,bfl,fo,brk;
	int	cs,ca,cc,i,j,cd;

	if(argc != 3) {
		printf("Usage: mtab input output\n");
		exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */
	}

	if((fo = creat(argv[2],0644)) < 0) {
		printf("Output file.\n");
		exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */
	}
	if((fin = fopen(argv[1],"r")) == NULL ){
		printf("Input file.\n");
		exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */
	}



	nlfl = 1;
	i = -1;
	while((brk = rword())) {
		switch (brk) {
			case '\n':
				if(nlfl) {
					move(temp,state[++i]);
					st[i] = state[i];
				} else {
					move(temp,def[i]);
					df[i] = def[i];
					nlfl = 1;
				}
				continue;
			case ' ':
				if(nlfl) {
					move(temp,state[++i]);
					st[i] = state[i];
					nlfl = 0;
				} else {
					error(7);
				}
				continue;
		}
	}


	i = 128;
	while(--i) {
		class[i][0] = i;
		class[i][1] = '\0';
		cl[i] = class[i];
	}
	cl[0] = class[0];


	bfl = nlfl = 0;
	t1 = 0;
	t2 = -1;
	while((c = getc(fin))!=EOF) {

		switch(c) {

			default:
				if(t1 >= NUMA)	error(4);
				bfl = nlfl = 0;
				act[t1][++t2<8?t2:7] = c;
				continue;

			case '\n':
				if(nlfl)	break;
				nlfl = 1;
				/* FALLTHROUGH */

			case ' ':
				if(bfl)	continue;
				bfl = 1;
				act[t1][++t2<8?t2:7] = '\0';
				ac[t1] = act[t1];
				t1++;
				t2 = -1;
				continue;
		}
	break;
	}
	if(c == '\0')	exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */

	i = -1;
	while(++i < NUMS) {
		if(df[i]) {
			cd = find(ac,df[i],NUMA);
			j = -1;
			while(++j < NUMC)
				tab[i].cl[j] = cd;
		}
	}


	fl = 0;
	i = -1;
	while((c = getc(fin)) != EOF) {

		switch(c) {

			case '\\':
				temp[++i] = getc(fin);
				continue;

			case '\n':
				if(fl != 1)	continue;
				/* FALLTHROUGH */

			default:
				temp[++i] = c;
				continue;

			case '/':
				temp[++i] = '\0';
				i = -1;
				switch(fl) {
					case 0:
						cs = find(st,temp,NUMS);
						fl = 1;
						continue;

					case 1:
						cc = find(cl,temp,NUMC);
						fl = 2;
						continue;

					default:
						error(1);

				}

			case ';':

				if(fl != 2)	error(2);

				temp[++i] = '\0';
				i = -1;
				ca = find(ac,temp,NUMA);

/*printf("%o %o %o\n",cs,cc,ca);  *DEBUG*/
				tab[cs].cl[cc] = ca;

				fl = 0;
				continue;


		}
	}

	i = -1;
	while(++i < NUMS) {	/* host: the shorts big-endian, as the write(fo, tab[i].cl, 256) of the Z8000 */
		unsigned char b[2*NUMC];
		for(j = 0; j < NUMC; j++) {
			b[2*j] = (unsigned short)tab[i].cl[j] >> 8;
			b[2*j+1] = tab[i].cl[j];
		}
		if(write(fo,b,sizeof b) != (int)sizeof b)
			error(9);	/* host: the status of write (the original does not look at it) */
	}
	return 0;	/* host: the end of main (WEGA: what r7 holds) */

}

void error(int a)
{

	printf("Error %d\n",a);
	exit(1);	/* host: 1 (exit() of WEGA: what r7 holds) */

}

int find(char *a[], char b[], int c)
{
	int	i,j;

/*	printf("%s\n",b);  *DEBUG*/
	i = -1;
	while(++i < c) {
/*	printf("	%s\n",a[i]);  *DEBUG*/
		j = 0;
		while(b[j] == a[i][j]) {
			if(b[j] == '\0')	goto found;
			j++;
		}
	}
found:
	return(i);
}

int rword(void)
{

	char	c;
	int	ct;

	ct = -1;
	while((c = getc(fin)) != EOF) {
		switch(c) {

			default:
				temp[++ct] = c;
				continue;

			case '\n':
				if(ct == -1)	return('\0');
				/* FALLTHROUGH */
			case ' ':
				temp[++ct] = '\0';
				return(c);
		}
	}
	return 0;	/* host: the end of the input (WEGA: what r7 holds, 0 as the loop of main ends) */
}

void move(char *a, char *b)
{
	while((*b++ = *a++) != '\0');
}

