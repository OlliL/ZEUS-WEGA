/*
 * The tables of icpcntrl and icpload: what a port can be configured to, and the protocols (ZEUS 3.21, increment 250).
 * No source is known: written from the binaries; the names are ours.
 */
#include "icptab.h"

struct config config[] = {
	"",	"unassigned",				0,
	"A",	"Asynchronous (all ports, execpt 8).",	1,
	"S",	"Synchronous  (ports 6 and 7 only).",	2,
	"O",	"Olympic      (ports 4 and 5 only).",	3,
	"Z",	"Znet         (ports 6 and 7 only).",	4,
	"P",	"Parallel     (port 8 only).",		5,
};

struct proto proto[] = {
	"unassigned",	0,
	"itty",		1,
	"ilp",		2,
	"3270",		3,
	"2780",		4,
	"x25",		5,
	"olympic",	6,
	"znet",		7,
	"acu",		8,
	"uprot1",	9,
	"uprot2",	10,
	"uprot3",	11,
	"uprot4",	12,
	"protoM",	13,
	"protoN",	14,
	"protoO",	15,
};

int	nconfig = sizeof config / sizeof config[0];
int	nproto = sizeof proto / sizeof proto[0];
