static	char	Zid[] = "@[$]main.c	1.1  05/27/84 11:28:53 - Zilog Inc";
#include	"crash.h"
#include	"cmd.h"
#include	<setret.h>

int	kmem;
int	mem;
char	*namelist = "/zeus";
char	*dumpfile = "/dev/kmem";
char	*memfile = "/dev/mem";
char	line[256], *p = line;
int	tok;
ret_buf	jmp;
int	virt;
long	Ustk, Nfilea, Ninodea, Mount, Nmounta, Swap, Core, Nproca, Sys, Time,
	Panic, Etext, Ntexta, Text, Nbuf1a, Nbuf2a, Nbuf3a, Nbuf4a, Nbuf5a,
	Nhbufa, End, Lbolt, U, Maxupa, Nclista, Clist, Nflocka, Tty, Numta;
long	Buf, Hbuf, Callout, File, Inode, Locklist, Proc;
int	Nmount, Nproc, Maxuprc, Nclist, Ntext, Numterms;
int	Nbuf, Nhbuf, Nfile, Ninode, Nflock;
struct	state	state;

main(argc, argv)
	int	argc;
	char	**argv;
{
	char	*token();
	int	sigint();
	struct  tsw	*tp;
	char	*cp;
	char  *c, *arg;
	int	cnt, units, r, prdef = HEX;
	long	addr;
	struct	s_nlist	*sp;
	struct	prmode	*prptr;

	switch(argc) {
	default:
		fatal("usage: crash  [dumpfile]  [ namelist ] ");
	case 3:
		if(*argv[2] != '-')
			namelist = argv[2];
	case 2:
		dumpfile = argv[1];
		virt++;
	case 1:
		;
	}

	init();
	setret(jmp);

	for(;;) {
		c = token();
		for(tp = t; tp->t_sw != 0L; tp++)
			if(strcmp(tp->t_nm, c) == 0)
				break;
		switch(tp->t_sw) {

		default:
		case NULL:
			printf("eh?\n");
			while(token() != NULL);
			continue;

		case UAREA:
			cnt = (arg = token()) ? atoi(arg) : -1;
			pruarea(cnt);
			while(arg)
				arg = token();
			continue;

		case STACK:
			cnt = (arg = token()) ? atoi(arg) : -1;
			prstack(cnt);
			while(arg)
				arg = token();
			continue;

		case FILES:
			printf("SLOT  REF  INODE  FLAGS\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nfile; cnt++)
					prfile(cnt, 0);
			else do {
				prfile(atoi(arg), 1);
			} while((arg = token()) != NULL);
			continue;

		case LOCKS:
			printf("SLOT    START      END PROC LINK FLG\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nflock; cnt++)
					prlock(cnt, 0);
			else do {
				prlock(atoi(arg), 1);
			} while((arg = token()) != NULL);
			continue;

		case HBUF:
			printf("SLOT FLAG FORW BACK BUFS\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nhbuf; cnt++)
					prhbuf(cnt, 0);
			else do {
				prhbuf(atoi(arg), 1);
			} while((arg = token()) != NULL);
			continue;

		case INODE:
			printf("SLOT MAJ  MIN INUMB REF LINK HASH LOCK UID  ");
			printf("GID   SIZE   MODE  SMAJ SMIN FLAGS\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Ninode; cnt++)
					prinode(cnt, 0, 0);
			else if(*arg == '-')
				if((arg = token()) == NULL)
					for(cnt = 0; cnt < Ninode; cnt++)
						prinode(cnt, 1, 0);
				else
					do prinode(atoi(arg), 1, 1);
					while((arg = token()) != NULL);
			else
				do prinode(atoi(arg), 0, 1);
				while((arg = token()) != NULL);
			continue;

		case PROC:
			printf("SLT ST PID   PPID  PGRP   UID PRI CPU");
			printf("   EVENT  NAME     FLAGS\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nproc; cnt++)
					prproc(cnt, 0, 0, 0);
			else if(*arg == '-') {
				r = arg[1] == 'r' ? 0 : 1;
				if((arg = token()) == NULL)
					for(cnt = 0; cnt < Nproc; cnt++)
					prproc(cnt, r, !r, 0);
				else
					do prproc(atoi(arg), r, !r, 1);
					while((arg = token()) != NULL);
			} else
				do prproc(atoi(arg), 0, 0, 1);
				while((arg = token()) != NULL);
			continue;

		case TTY:
			printf("SLOT  RAW DEL CAN OUT  PGRP COL STATE\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Numterms; cnt++)
					prtty(cnt, 0, 0);
			else if(*arg == '-')
				if((arg = token()) == NULL)
					for(cnt = 0; cnt < Numterms; cnt++)
						prtty(cnt, 1, 0);
				else do prtty(atoi(arg), 1, 1);
					while((arg = token()) != NULL);
			else if(*arg >= '0' && *arg <= '9')
				do prtty(atoi(arg), 0, 1);
				while((arg = token()) != NULL);
			continue;

		case TEXT:
			printf("SLOT  INODE  REF CREF CORE ");
			printf("DISK  SIZE  FLAGS\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Ntext; cnt++)
					prtext(cnt, 0);
			else do {
				prtext(atoi(arg), 1);
			} while((arg = token()) != NULL);
			continue;

		case MOUNT:
			printf("SLOT  MAJ MIN  INODE  ");
			printf("BUF  VOLUME  PACK   BLOCKS INODES");
			printf("  BFREE  IFREE\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nmount; cnt++)
					prmount(cnt, 0);
			else do {
				prmount(atoi(arg), 1);
			} while((arg = token()) != NULL);
			continue;

		case TNS:
			while((arg = token()) != NULL) {
				sscanf(arg, "%lx", &addr);
				sp = search(addr, 042, 042);
				if(sp == 0)
					printf("\tno match\n");
				else {
#ifdef SHIPPED
					cp = symname(sp);
#else	/* a name of 8 letters has no end, the byte behind it is printed (issue #673) */
					cp = sp->sn_name;
					if(*cp & ~0177)
						cp++;
					if(*cp == '_')
						cp++;
#endif
					printf("\t%.8s\n", cp);
				}
			}
			continue;

		case DS:
			while((arg = token()) != NULL) {
				sscanf(arg, "%lx", &addr);
				sp = search(addr, 043, 044);
				if(sp == 0)
					printf("\tno match\n");
				else {
#ifdef SHIPPED
					cp = symname(sp);
#else	/* a name of 8 letters has no end, the byte behind it is printed (issue #673) */
					cp = sp->sn_name;
					if(*cp & ~0177)
						cp++;
					if(*cp == '_')
						cp++;
#endif
					printf("\t%.8s", cp);
					if(sp)
						printf(" + %lu.\n", addr - sp->sn_value);
				}
			}
			continue;

		case Q:
			printf("Zeus Dump Analyzer\n");
			printf("usage: crash [dump] [namelist]\n");
			printf("available commands:\n\n");
			for(tp = t; tp->t_sw != 0; tp++)
				if(tp->t_dsc != 0)
					printf("%s\t%s\n",tp->t_nm,tp->t_dsc);
			while(token() != NULL);
			continue;

		case ECHOA:
			while((arg = token()) != NULL)
				printf(" %s", arg);
			printf("\n");
			continue;

		case STAT:
			prstat();
			while(token() != NULL);
			continue;

		case BUFHDR:
			printf("BUF MAJ MIN   BLOCK FLAGS\n");
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nbuf; cnt++)
					prbufhdr(cnt);
			else do prbufhdr(atoi(arg));
				while((arg = token()) != NULL);
			continue;

		case BUFFER:
			if((arg = token()) == NULL)
				for(cnt = 0; cnt < Nbuf; cnt++)
					prbuffer(cnt, prdef);
			else if(*arg >= '0' && *arg <= '9')
				do prbuffer(atoi(arg), prdef);
				while((arg = token()) != NULL);
			else {
				for(prptr = prm; prptr->pr_sw != 0; prptr++)
					if(!strcmp(arg, prptr->pr_name))
						break;
				if(prptr->pr_sw == 0) {
					error("invalid mode");
					while(token() != NULL);
					continue;
				}
				prdef = prptr->pr_sw;
				if((arg = token()) == NULL)
					for(cnt = 0; cnt < Nbuf; cnt++)
						prbuffer(cnt, prptr->pr_sw);
				else do prbuffer(atoi(arg), prptr->pr_sw);
					while((arg = token()) != NULL);
			}
			continue;

		case TOUT:
			printf("FUNCTION ARGUMENT TIME\n");
			prcallout();
			while(token() != NULL);
			continue;

		case NM:
			while((arg = token()) != NULL)
				prnm(arg);
			continue;

		case OD:
			if((arg = token()) == NULL) {
				error("symbol expected");
				continue;
			}
			if(*arg >= '0' && *arg <= '9')
				sscanf(arg, "%lx", &addr);
			else if((sp = nmsrch(arg)) == NULL) {
				printf("symbol not found\n");
				while(token() != NULL);
				continue;
			} else
				addr = sp->sn_value;
			if((arg = token()) == NULL) {
				units = 1;
				arg = "hex";
			} else {
				units = atoi(arg);
				if(units == -1) {
					while(token() != NULL);
					continue;
				}
				if((arg = token()) == NULL)
					arg = "hex";
				else
					while(token() != NULL);
			}
			prod(addr, units, arg, 1);
			continue;

		case PHYS:
			if((arg = token()) == NULL) {
				error("physical address expected");
				continue;
			}
			sscanf(arg, "%lx", &addr);
			if((arg = token()) == NULL) {
				units = 1;
				arg = "hex";
			} else {
				units = atoi(arg);
				if(units == -1) {
					while(token() != NULL);
					continue;
				}
				if((arg = token()) == NULL)
					arg = "hex";
				else
					while(token() != NULL);
			}
			prod(addr, units, arg, 2);
			continue;

		case MAP:
			while((arg = token()) != NULL) {
				prmap(arg);
				putc('\n', stdout);
			}
			continue;

		case VAR:
			prvar();
			while(token() != NULL);
			continue;

		case QUIT:
			exit(0);
		}
	}
}

sigint()
{
	char  *token();

	signal(SIGINT, sigint);
	p = line;
	tok = 1;
	printf("\neh?\n");
	line[0] = '\0';
	while(token() != NULL);
	longret(jmp, 0);
}

char	*
token()
{
	register  char  *cp;

	for(;;)
		switch(*p) {
		case '\0':
		case '\n':
			if(tok != 0) {
				tok = 0;
				return(NULL);
			}
			printf("> ");
			p = line;
			if(fgets(line, 256, stdin) == NULL)
				fatal("end of file on input");
			if(line[0] == '!') {
				csystem(&line[1]);
				line[0] = '\0';
			}
			continue;

		case ' ':
		case '\t':
			p++;
			continue;

		default:
			tok++;
			cp = p;
			while(*p!=' ' && *p!='\t' && *p!='\n')
#ifdef SHIPPED	/* the last line without a newline (issue #675) */
				if(*p == '\0')
					return(cp);
				else
#endif
				p++;
			*p++ = '\0';
			return(cp);
	}
}
