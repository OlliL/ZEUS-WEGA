static	char	Zid[] = "@[$]search.c	1.1  05/27/84 11:32:58 - Zilog Inc";
#include	"crash.h"

struct	s_nlist	*stbl;
unsigned  symcnt;
extern	char	*namelist;

struct	s_nlist	*
search(addr, m1, m2)
	long	addr;
	register  int  m1, m2;
{
	register  struct  s_nlist  *sp;
	register  struct  s_nlist  *save;
	long	value;

	value = 0;
	save = 0;
	for(sp = stbl; sp != &stbl[symcnt]; NEXTSYM(sp))
		if((m1 == (sp->sn_type & 077) || m2 == (sp->sn_type & 077)) &&
			sp->sn_value <= addr && sp->sn_value > value) {
			value = sp->sn_value;
			save = sp;
		}
	return(save);
}

#ifdef SHIPPED
/* the name of a symbol as text, without the _ in front (issue #673) */
char	*
symname(sp)
	register  struct  s_nlist  *sp;
{
	static	char	name[LONGNAME + 1];
	register  char  *cp;

	if(sp->sn_name[0] & ~0177)
		strncpy(name, &sp->sn_name[1], sp->sn_name[0] & 0177);
	else {
		strncpy(name, sp->sn_name, SHORTNAME);
		name[SHORTNAME] = '\0';
	}
	cp = name;
	if(*cp == '_')
		cp++;
	return(cp);
}
#endif

struct	s_nlist	*
symsrch(s)
	register  char  *s;
{
	register  struct  s_nlist  *sp;
	register  struct  s_nlist  *save;

	save = 0;
	for(sp = stbl; sp != &stbl[symcnt]; NEXTSYM(sp)) {
		if(sp->sn_name[0] & ~0177) {
			if(strncmp(&sp->sn_name[1], s, sp->sn_name[0] & 0177) == 0) {
				save = sp;
				break;
			}
		} else if(strncmp(sp->sn_name, s, 8) == 0) {
			save = sp;
			break;
		}
	}
	return(save);
}

struct	s_nlist	*
nmsrch(s)
	register  char  *s;
{
	char	ct[128];
	register  struct  s_nlist  *sp;

	if(strlen(s) > 127)
		return(0);
	if((sp = symsrch(s)) == NULL) {
		strcpy(ct, "_");
		strcat(ct, s);
		sp = symsrch(ct);
	}
	return(sp);
}

prnm(s)
	register  char  *s;
{
	register  char  *cp;
	register  struct  s_nlist  *sp;

	printf("%-10.10s ", s);
	if(strlen(s) > 127) {
		printf("bad name\n");
		return;
	}
	if((sp = nmsrch(s)) == NULL) {
		printf("no match\n");
		return;
	}
	printf("%08.8lx  ", sp->sn_value);
	switch(sp->sn_type & 077) {
	case 000:
	case 040: cp = "undefined"; break;
	case 001:
	case 041: cp = "absolute"; break;
	case 002:
	case 042: cp = "text"; break;
	case 003:
	case 043: cp = "data"; break;
	case 004:
	case 044: cp = "bss"; break;
	case 037: cp = "ld file name"; break;
	default:  cp = "unknown?"; break;
	}
	printf("%s\n", cp);
}

/* the addresses before the lines of long values run too slowly (issue #671) */
#ifdef SHIPPED
#define	LSTEP	sizeof (long)
#else
#define	LSTEP	sizeof (int)
#endif

prod(addr, units, style, phys)
	long	addr;
	int	units;
	char	*style;
	int	phys;
{
	register  int  i;
	register  struct  prmode  *pp;
	char	*cp;
	int	n;
	int	word;
	long	lword;
	char	ch;
	int	fd;
	extern	struct	prmode	prm[];

	if(units == -1)
		return;
	for(pp = prm; pp->pr_sw != 0; pp++)
		if(strcmp(pp->pr_name, style) == 0)
			break;
	if(phys == 1) {
		fd = kmem;
		if(KSEEK(fd, addr) == -1) {
			printf("addr %lx\n", addr);
			error("bad seek of addr");
		}
	} else {
		fd = mem;
		if(PSEEK(fd, addr) == -1) {
			printf("addr %lx\n", addr);
			error("bad seek of addr");
		}
	}
	switch(pp->pr_sw) {
	default:
	case NULL:
		error("invalid mode");
		break;

	case OCTAL:
	case DECIMAL:
	case HEX:
		if(addr & 01) {
			printf("warning: word alignment performed\n");
			addr &= ~01;
			if(phys == 1) {
				if(KSEEK(fd, addr) == -1) {
					printf("addr %lx\n", addr);
					error("bad seek of addr");
				}
			} else {
				if(PSEEK(fd, addr) == -1) {
					printf("addr %lx\n", addr);
					error("bad seek of addr");
				}
			}
		}
		for(i = 0; i < units; i++) {
			if(i % 8 == 0) {
				if(i != 0)
					putc('\n', stdout);
				printf("%7.7lx:", addr + i * sizeof (int));
			}
			if(read(fd, &word, sizeof (int)) != sizeof (int)) {
				printf("  read error");
				break;
			}
			switch(pp->pr_sw) {
			case OCTAL:
				printf(" %07o", word);
				break;
			case DECIMAL:
				printf("  %5u", word);
				break;
			case HEX:
				printf(" %04x", word);
				break;
			}
		}
		break;

	case LONGOCT:
	case LONGDEC:
	case LONGHEX:
		if(addr & 01) {
			printf("warning: word alignment performed\n");
			addr &= ~01;
			if(phys == 1) {
				if(KSEEK(fd, addr) == -1) {
					printf("addr %lx\n", addr);
					error("bad seek of addr");
				}
			} else {
				if(PSEEK(fd, addr) == -1) {
					printf("addr %lx\n", addr);
					error("bad seek of addr");
				}
			}
		}
		for(i = 0; i < units; i++) {
			if(i % 4 == 0) {
				if(i != 0)
					putc('\n', stdout);
				printf("%7.7lx:", addr + i * LSTEP);
			}
			if(read(fd, &lword, sizeof (long)) != sizeof (long)) {
				printf("  read error");
				break;
			}
			switch(pp->pr_sw) {
			case LONGOCT:
				printf(" %12.12lo", lword);
				break;
			case LONGDEC:
				printf("  %10lu", lword);
				break;
			case LONGHEX:
				printf(" %9lx", lword);
				break;
			}
		}
		break;

	case CHAR:
	case BYTE:
	case HEXBYTE:
		for(i = 0; i < units; i++) {
			if(i % (pp->pr_sw == CHAR ? 16 : 8) == 0) {
				if(i != 0)
					putc('\n', stdout);
				printf("%7.7lx: ", addr + i * sizeof (char));
			}
			if(read(fd, &ch, sizeof (char)) != sizeof (char)) {
				printf("  read error");
				break;
			}
			if(pp->pr_sw == CHAR)
				putch(ch);
			else
				printf(pp->pr_sw == BYTE ? " %04o" : " %02x", ch & 0377);
		}
		break;

	}
	putc('\n', stdout);
}
