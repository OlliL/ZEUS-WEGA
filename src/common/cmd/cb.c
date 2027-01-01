static char sccsid[] = "@[$]cb.c\t2.1  07/23/82 22:19:41 - Zilog Inc";

#include <stdio.h>
#define LEVELS	40	/* { in one another */
#define IFS	20	/* if in one another */
int	slevel[LEVELS];
int	clevel	= 0;
int	spflg[LEVELS][IFS];
int	sind[LEVELS][IFS];
int	siflev[LEVELS];
int	sifflg[LEVELS];
int	iflev	= 0;
int	ifflg	= -1;
int	level	= 0;
int	ind[LEVELS];
int	eflg	= 0;
int	paren	= 0;
int	pflg[LEVELS];
char	lchar;
char	pchar;
int	aflg	= 0;
int	ct;
int	stabs[LEVELS][IFS];
int	qflg	= 0;
char	*wif[] = {
	"if",0};
char	*welse[] = {
	"else",0};
char	*wfor[] = {
	"for",0};
char	*wds[] = {
	"case","default",0};
int	j	= 0;
char	string[200];
char	cc;
int	sflg	= 1;
int	peek	= -1;
int	tabs	= 0;
int	lastchar;
int	c;
FILE	*inp;

main(argc,argv)
int argc;
char **argv;
{
	int	k;

	inp = stdin;
	if(argc > 1) {
		if((inp = fopen(argv[1], "r")) == NULL) {
			fprintf(stderr, "cb: cannot open %s\n", argv[1]);
			exit(2);
		}
	}
	while((c = getch()) != EOF){
		switch(c){
		case ' ':
		case '\t':
			if(lookup(welse) == 1){
				gotelse();
				if(sflg == 0 || j > 0)add(c);
				puts();
				sflg = 0;
				if(getnl() == 1){
					puts();
					printf("\n");
					sflg = 1;
					pflg[level]++;
					tabs++;
				}
				continue;
			}
			if(sflg == 0 || j > 0)add(c);
			continue;
		case '\n':
			if((eflg = lookup(welse)) == 1)gotelse();
			puts();
			printf("\n");
			sflg = 1;
			if(eflg == 1){
				pflg[level]++;
				tabs++;
			}
			else
				if(pchar == lchar)
					aflg = 1;
			continue;
		case '{':
			if(lookup(welse) == 1)gotelse();
			siflev[clevel] = iflev;
			sifflg[clevel] = ifflg;
			iflev = ifflg = 0;
			if(++clevel >= LEVELS)quit("too many levels of {");
			if(sflg == 1 && pflg[level] != 0){
				pflg[level]--;
				tabs--;
			}
			add(c);
			puts();
			getnl();
			puts();
			printf("\n");
			tabs++;
			sflg = 1;
			if(pflg[level] > 0){
				ind[level] = 1;
				level++;
				slevel[level] = clevel;
			}
			continue;
		case '}':
			if(clevel > 0)clevel--;
			if((iflev = siflev[clevel]-1) < 0)iflev = 0;
			ifflg = sifflg[clevel];
			if(pflg[level] >0 && ind[level] == 0){
				tabs -= pflg[level];
				pflg[level] = 0;
			}
			puts();
			tabs--;
			ptabs();
			if((peek = getch()) == ';'){
				printf("%c;",c);
				peek = -1;
			}
			else printf("%c",c);
			getnl();
			puts();
			printf("\n");
			sflg = 1;
			if(clevel < slevel[level])if(level > 0)level--;
			if(ind[level] != 0){
				tabs -= pflg[level];
				pflg[level] = 0;
				ind[level] = 0;
			}
			continue;
		case '"':
		case '\'':
			add(c);
			while((cc = getch()) != c){
				add(cc);
				if(cc == '\\'){
					add(getch());
				}
				if(cc == '\n'){
					puts();
					sflg = 1;
				}
			}
			add(cc);
			if(getnl() == 1){
				lchar = cc;
				peek = '\n';
			}
			continue;
		case ';':
			add(c);
			puts();
			if(pflg[level] > 0 && ind[level] == 0){
				tabs -= pflg[level];
				pflg[level] = 0;
			}
			getnl();
			puts();
			printf("\n");
			sflg = 1;
			if(iflev > 0)
				if(ifflg == 1){iflev--;
					ifflg = 0;
				}
				else iflev = 0;
			continue;
		case '\\':
			add(c);
			add(getch());
			continue;
		case '?':
			qflg = 1;
			add(c);
			continue;
		case ':':
			add(c);
			if(qflg == 1){
				qflg = 0;
				continue;
			}
			if(lookup(wds) == 0){
				sflg = 0;
				puts();
			}
			else{
				tabs--;
				puts();
				tabs++;
			}
			if((peek = getch()) == ';'){
				printf(";");
				peek = -1;
			}
			getnl();
			puts();
			printf("\n");
			sflg = 1;
			continue;
		case '/':
			add(c);
			if((peek = getch()) != '*')continue;
			add(peek);
			peek = -1;
			comment();
			continue;
		case ')':
			paren--;
			add(c);
			puts();
			if(getnl() == 1){
				peek = '\n';
				if(paren != 0)aflg = 1;
				else if(tabs > 0){
					pflg[level]++;
					tabs++;
					ind[level] = 0;
				}
			}
			continue;
		case '#':
			add(c);
			while((cc = getch()) != '\n' && cc != EOF)add(cc);
			add('\n');
			sflg = 0;
			puts();
			sflg = 1;
			continue;
		case '(':
			add(c);
			paren++;
			if(lookup(wfor) == 1){
				while((c = mygets()) != ';');
				ct=0;
cont:
				while((c = mygets()) != ')'){
					if(c == '(') ct++;
				}
				if(ct != 0){
					ct--;
					goto cont;
				}
				paren--;
				puts();
				if(getnl() == 1){
					peek = '\n';
					pflg[level]++;
					tabs++;
					ind[level] = 0;
				}
				continue;
			}
			if(lookup(wif) == 1){
				puts();
				stabs[clevel][iflev] = tabs;
				spflg[clevel][iflev] = pflg[level];
				sind[clevel][iflev] = ind[level];
				if(++iflev >= IFS)quit("too many levels of if");
				ifflg = 1;
			}
			continue;
		default:
			add(c);
			if(c != ',')lchar = c;
		}
	}
	if(j > 0){		/* no newline at the end of the file */
		puts();
		printf("\n");
	}
	exit(0);
}
ptabs(){
	int i;
	for(i=0; i < tabs; i++)printf("\t");
}
/* c behind what waits in string; a full one is printed */
add(c)
int c;
{
	if(c == EOF)quit("end of file in a string, a comment or a for");
	if(j >= sizeof(string)-1)puts();
	return(string[j++] = c);
}
quit(s)
char *s;
{
	puts();
	printf("\n");
	fflush(stdout);
	fprintf(stderr, "cb: %s\n", s);
	exit(1);
}
getch(){
	if(peek < 0 && lastchar != ' ' && lastchar != '\t')pchar = lastchar;
	lastchar = (peek<0) ? getc(inp):peek;
	peek = -1;
	return(lastchar);
}
puts(){
	if(j > 0){
		if(sflg != 0){
			ptabs();
			sflg = 0;
			if(aflg == 1){
				aflg = 0;
				if(tabs > 0)printf("    ");
			}
		}
		string[j] = '\0';
		printf("%s",string);
		j = 0;
	}
	else{
		if(sflg != 0){
			sflg = 0;
			aflg = 0;
		}
	}
}
lookup(tab)
char *tab[];
{
	char r;
	int l,kk,k,i;
	if(j < 1)return(0);
	kk=0;
	while(string[kk] == ' ')kk++;
	for(i=0; tab[i] != 0; i++){
		l=0;
		for(k=kk;(r = tab[i][l++]) == string[k] && r != '\0';k++);
		if(r == '\0' && (string[k] < 'a' || string[k] > 'z' || k >= j))return(1);
	}
	return(0);
}
mygets(){
	char ch;
beg:
	if((ch = add(getch())) == '\\'){
		add(getch());
		goto beg;
	}
	if(ch == '\'' || ch == '"'){
		while((cc = add(getch())) != ch)if(cc == '\\')add(getch());
		goto beg;
	}
	if(ch == '\n'){
		puts();
		aflg = 1;
		goto beg;
	}
	else return(ch);
}
gotelse(){
	tabs = stabs[clevel][iflev];
	pflg[level] = spflg[clevel][iflev];
	ind[level] = sind[clevel][iflev];
	ifflg = 1;
}
getnl(){
	while((peek = getch()) == '\t' || peek == ' '){
		add(peek);
		peek = -1;
	}
	if((peek = getch()) == '/'){
		peek = -1;
		if((peek = getch()) == '*'){
			add('/');
			add('*');
			peek = -1;
			comment();
		}
		else add('/');
	}
	if((peek = getch()) == '\n'){
		peek = -1;
		return(1);
	}
	return(0);
}
comment(){
rep:
	while((c = add(getch())) != '*')
		if(c == '\n'){
			puts();
			sflg = 1;
		}
gotstar:
	if((c = add(getch())) != '/'){
		if(c == '*')goto gotstar;
		goto rep;
	}
}
