/*
 * sysgen: make a kernel of the modules of /usr/sys (ZEUS 3.21, increment 250). WEGA has a script of its own under the name.
 * No source is known: written from the binary; the names are ours.
 */
#include <stdio.h>

char	wstr[] = "@[$]sysgen.c		Rev : 4.16	08/20/84 11:34:56";

char	verbose = 1;		/* not used */
char	dflag = 0;		/* -d: the type of the system is given, no questions */
char	smd = 0;		/* the disk drives of the system */
char	zd = 0;
char	md = 0;
char	vermade = 0;		/* ver.o was not there: made and removed */
char	zmade = 0;		/* the same for z.o */
char	net = 0;		/* the network is wanted (ZEUS 4.0): the modules of /z/net */
char	machine[] = "ZEUS8000";	/* not used */
char	name[80] = "zeus";

/* the protocols: title, module, dummy */
char	*icpt = "ICP 8/01";
char	*icpo = "../icp/zpd/icp.o";
char	*icpd = "../icp/zpd/icp.d.o ";
char	*ittyt = "Intelligent TTY";
char	*ittyo = "../icp/zpd/itty/itty.o";
char	*ittyd = "../icp/zpd/itty/itty.d.o ";
char	*ilpt = "Intelligent Line Printer";
char	*ilpo = "../icp/zpd/ilp/ilp.o";
char	*ilpd = "../icp/zpd/ilp/ilp.d.o ";
char	*x25t = "X25 communications";
char	*x25o = "../icp/zpd/x25/x25.o";
char	*x25d = "../icp/zpd/x25/x25.d.o ";
char	*bsct = "BiSynchronous Communications";
char	*bsco = "../icp/zpd/bsc/bsc.o";
char	*bscd = "../icp/zpd/bsc/bsc.d.o ";
char	*snat = "3270 SNA Communications";
char	*snao = "../icp/zpd/sna/sna.o";
char	*snad = "../icp/zpd/sna/sna.d.o ";
char	*olyt = "OLYMPIC Communications";
char	*olyo = "../icp/zpd/oly/oly.o";
char	*olyd = "../icp/zpd/oly/oly.d.o ";
char	*acut = "Auto-Call Unit";
char	*acuo = "../icp/zpd/acu/acu.o";
char	*acud = "../icp/zpd/acu/acu.d.o ";
char	*aptt = "Asynchronous Polled Terminal";
char	*apto = "../icp/zpd/apt/apt.o";
char	*aptd = "../icp/zpd/apt/apt.d.o ";
char	*bs3t = "Bisynchronous 3270";
char	*bs3o = "../icp/zpd/bs3/bs3.o";
char	*bs3d = "../icp/zpd/bs3/bs3.d.o ";

char	command[1600];		/* the call of sld */
char	objs[1200];		/* its modules */
char	type[4];

/* the segments of the network: code 16 and 17, data 18, mbufs 19 */
char	*netseg = "-Mt16 + /z/net/netinet.o + -Mt17 + /z/net/netmbuf.o /z/net/netsock.o + -Md18 + /z/net/netinet.o /z/net/netmbuf.o /z/net/netsock.o + -Mb19 + /z/net/netmbuf.o + ";
char	*netlib = " /z/net/LIB1 /z/net/LIB2 /z/net/netinet.o /z/net/netmbuf.o /z/net/netsock.o ";

int	clean();

main(argc, argv)
int argc;
char **argv;
{
	argc--;
	argv++;
	if (argc > 5) {
usage:
		printf("Usage: sysgen [-n] [-f filename] [-d {11,11P,21,21P,22,31,31P,32}]\n");
		exit(-1);
	}
	while (argc > 0) {
		if (strcmp(*argv, "-n") == 0) {
			net = 1;
		} else if (argc < 2) {
			goto usage;
		} else if (strcmp(*argv, "-f") == 0) {
			argv++;
			argc--;
			strcpy(name, *argv);
		} else if (strcmp(*argv, "-d") == 0) {
			argv++;
			argc--;
			strcpy(type, *argv);
			if (strcmp(type, "11") == 0 || strcmp(type, "11P") == 0 || strcmp(type, "21") == 0 || strcmp(type, "21P") == 0 || strcmp(type, "22") == 0 || strcmp(type, "31") == 0 || strcmp(type, "31P") == 0 || strcmp(type, "32") == 0)
				dflag = 1;
			else
				goto usage;
		} else
			goto usage;
		argv++;
		argc--;
	}
	if (dflag == 1) {
		if (strcmp(type, "11") == 0 || strcmp(type, "11P") == 0 || strcmp(type, "21P") == 0 || strcmp(type, "22") == 0)
			md = 1;
		else if (strcmp(type, "21") == 0)
			zd = 1;
		else if (strcmp(type, "31") == 0 || strcmp(type, "31P") == 0 || strcmp(type, "32") == 0)
			smd = 1;
	} else {
		printf("Do you wish to change any system constants? (y or n): ");
		if (getchar() == 'y') {
			while (getchar() != '\n')
				;
			system("vi ../h/sysparm.h");
			zmade = 1;
		} else
			while (getchar() != '\n')
				;
		disks();
		if (net == 0 && access("/z/net/LIB1", 4) == 0)	/* the package net is installed */
			network();
	}
	if (net && strcmp(name, "zeus") == 0)
		strcpy(name, "/z/net/zeus");	/* /usr has no room for it */
	if (net && access("/z/net/LIB1", 4) == -1) {
		printf("sysgen: the modules of the network are not in /z/net (package net)\n");
		exit(1);
	}
	configure();
}

disks()
{
	for (;;) {
		printf("\nDo you want to support MD type drives on your system? (y or n): ");
		if (getchar() == 'y') {
			while (getchar() != '\n')
				;
			md = 1;
		} else
			while (getchar() != '\n')
				;
		printf("\nDo you want to support ZD type drives on your system? (y or n): ");
		if (getchar() == 'y') {
			while (getchar() != '\n')
				;
			zd = 1;
		} else
			while (getchar() != '\n')
				;
		printf("\nDo you want to support SMD type drives on your system? (y or n): ");
		if (getchar() == 'y') {
			while (getchar() != '\n')
				;
			smd = 1;
		} else
			while (getchar() != '\n')
				;
		if (!smd && !zd && !md)
			printf("sorry, you must configure at least one disk drive into your system...\n");
		else
			break;
	}
}

network()
{
	char c;

	for (;;) {
		printf("\nDo you want to support the network (TCP/IP) ? (y or n): ");
		c = getchar();
		while (getchar() != '\n')
			;
		if (c == 'y') {
			net = 1;
			break;
		} else if (c == 'n')
			break;
		else
			printf("please answer: (y or n)\n");
	}
}

/* the modules by the answers */
configure()
{
	int i, j;
	char c;
	char driver[6][10];
	int icp, done;

	strcpy(command, "sld -Ns -o ");
	strcat(command, name);
	strcat(command, " -e start -X -i -Ms62 ");
	if (net)
		strcat(command, netseg);
	strcat(objs, net ? "z.o /z/net/mch.o ver.o ../fpe/fpe.o " : "z.o mch.o ver.o ../fpe/fpe.o ");
	if (dflag == 0) {
		for (;;) {
			printf("\nDo you have a nine track ");
			printf("mag tape drive ? (y or n): ");
			c = getchar();
			while (getchar() != '\n')
				;
			if (c == 'y') {
				strcat(objs, "../dev/mt.o ");
				break;
			} else if (c == 'n') {
				strcat(objs, "../dev/mt.d.o ");
				break;
			} else
				printf("please answer: (y or n)\n");
		}
		for (;;) {
			printf("\nDo you have any line printers ? (y or n): ");
			c = getchar();
			while (getchar() != '\n')
				;
			if (c == 'y') {
				strcat(objs, "../dev/lpr.o ");
				break;
			} else if (c == 'n') {
				strcat(objs, "../dev/lpr.d.o ");
				break;
			} else
				printf("please answer: (y or n)\n");
		}
		for (;;) {
			printf("\nDo you have any cartridge ");
			printf("tape drives ? (y or n): ");
			c = getchar();
			while (getchar() != '\n')
				;
			if (c == 'y') {
				strcat(objs, "../dev/ct.o ");
				break;
			} else if (c == 'n') {
				strcat(objs, "../dev/ct.d.o ");
				break;
			} else
				printf("please answer: (y or n)\n");
		}
		icp = 0;
		done = 0;
		while (done == 0) {
			printf("\nDo you have any ICP 8/02 Intelligent ");
			printf("Serial Processors? (y or n): ");
			c = getchar();
			while (getchar() != '\n')
				;
			switch (c) {
			case 'y':
				icp = 1;
				done = 1;
			case 'n':
				done = 1;
				break;
			default:
				printf("please answer: (y or n)\n");
			}
		}
		if (icp) {
			strcat(command, net ? "event.icp.o /z/net/conf1.o conf2.icp.o " : "event.icp.o conf1.o conf2.icp.o ");
			strcat(objs, "../icp/zpd/icp.o ");
			if (net) {
				/* itty.o is compiled for the terminals of a kernel without the network */
				printf("\n%s: not together with the network\n", ittyt);
				strcat(objs, ittyd);
			} else
				protocol(ittyt, ittyo, ittyd);
			protocol(ilpt, ilpo, ilpd);
			protocol(x25t, x25o, x25d);
			protocol(bsct, bsco, bscd);
			protocol(snat, snao, snad);
			protocol(olyt, olyo, olyd);
			protocol(acut, acuo, acud);
			protocol(aptt, apto, aptd);
			protocol(bs3t, bs3o, bs3d);
		} else {
			strcat(command, net ? "/z/net/event.o /z/net/conf1.o conf2.nicp.o " : "event.nicp.o conf1.o conf2.nicp.o ");
			noicp();
		}
		printf("\nDo you wish to add any ");
		printf("of your own device drivers? (y or n): ");
		if (getchar() == 'y') {
			while (getchar() != '\n')
				;
			for (i = 0; i < 6; i++) {
				printf("%s%d%s", "Enter driver name ", i, ": ");
				if ((c = getchar()) == '\n') {
					strcat(objs, "");
					break;
				}
				driver[i][0] = c;
				j = 1;
				while ((c = getchar()) != '\n') {
					driver[i][j] = c;
					j++;
				}
				driver[i][j] = '\0';
				strcat(objs, driver[i]);
				strcat(objs, " ");
			}
		} else
			while (getchar() != '\n')
				;
	} else {
		strcat(command, net ? "/z/net/event.o " : "event.nicp.o ");
		strcat(objs, "../dev/mt.d.o ../dev/lpr.o ../dev/ct.o ");
		strcat(objs, net ? "/z/net/conf1.o conf2.nicp.o " : "conf1.o conf2.nicp.o ");
		noicp();
	}
	if (md)
		strcat(objs, "../dev/md.o ");
	else
		strcat(objs, "../dev/md.d.o ");
	if (zd)
		strcat(objs, "../dev/zd.o ");
	else
		strcat(objs, "../dev/zd.d.o ");
	if (smd)
		strcat(objs, "../dev/smd.o ");
	else
		strcat(objs, "../dev/smd.d.o ");
	strcat(objs, net ? netlib : " ../sys/LIB1 ../dev/LIB2 ");
	build();
}

/* compile what is missing, link the kernel */
build()
{
	char cmd[38];

	printf("making %s\n", name);
	if (access("ver.o", 4) == -1)
		vermade = 1;
	if (net || access("z.o", 4) == -1)
		zmade = 1;
	signal(2, clean);
	signal(3, clean);
	signal(1, clean);
	if (vermade) {
		unlink("ver.c");
		printf("%s\n", "make CC=scc ver.o");
		if (system("make CC=scc ver.o ")) {
			printf("sysgen: make ver.o failed\n");
			clean();
			return;
		}
		unlink("ver.c");
	}
	if (zmade) {
		printf("%s\n", net ? "scc -c -DINET z.c" : "scc -c z.c");
		if (system(net ? "scc -c -DINET z.c " : "scc -c z.c ")) {
			printf("sysgen: compile failed\n");
			clean();
			return;
		}
	}
	strcat(command, objs);
	printf("%s\n", command);
	if (system(command)) {
		printf("sysgen: loader failed\n");
		clean();
		return;
	}
	clean();
	printf("%s%s\n", "\nnew kernel: ", name);
	strcpy(cmd, "chmod 755 ");
	strcat(cmd, name);
	system(cmd);
	printf("size of %s: ", name);
	strcpy(cmd, "size ");
	strcat(cmd, name);
	system(cmd);
}

/* the module of a protocol when it is there and wanted, else its dummy */
protocol(title, obj, dummy)
char *title, *obj, *dummy;
{
	int done;
	char c;

	done = 0;
	if (access(obj, 0) == 0) {
		while (done == 0) {
			printf("\nDo you wish to have the %s protocol included? (y or n): ", title);
			c = getchar();
			while (getchar() != '\n')
				;
			switch (c) {
			case 'y':
				strcat(objs, obj);
				strcat(objs, " ");
				done = 1;
				break;
			case 'n':
				strcat(objs, dummy);
				done = 1;
				break;
			default:
				printf("please answer: (y or n)\n");
			}
		}
	} else
		strcat(objs, dummy);
}

noicp()
{
	strcat(objs, " ");
	strcat(objs, icpd);
	strcat(objs, ittyd);
	strcat(objs, ilpd);
	strcat(objs, x25d);
	strcat(objs, bscd);
	strcat(objs, snad);
	strcat(objs, olyd);
	strcat(objs, acud);
	strcat(objs, aptd);
	strcat(objs, bs3d);
}

clean()
{
	if (vermade) {
		unlink("ver.o");
		unlink("ver.c");
	}
	if (zmade)
		unlink("z.o");
}
