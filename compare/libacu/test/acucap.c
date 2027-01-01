/* aculib(3): the entries of /usr/acu/acucap and /usr/acu/acutype. The man page has 1 for agetent and -1 for a string that is missing: the source gives the length and 0
   case: host: mkdir -p $Z8K_OVERLAY/usr/acu; printf 'qq|first:XX=1:\nr8|rm8|UDS RM-8:IF=S:SC=\\002:EC=\\003:AB=\\002\\004:\\\n\tTA=\\072:PA=;:LD=?:RD=ab\\003c:RC=C:\\\n\tRW=5:RA=7:SP=1200:FL:ST=long\nurp|other:SC=x:\nur|US Robotics:SC=ATDT:LD=\\015:TA=,:\n' > $Z8K_OVERLAY/usr/acu/acucap
   case: host: printf 'PN=acu00\nTY=ur: another\nMD=tty40.9F: tty40\n\nPN=acu0\nTY=r8: the first\nMD=tty77.6C: tty77\nMD=tty7.4A: tty7\nMD=tty40.5B: tty40\n\nPN=acu1\nTY=ur: the second\nDO=9: an exchange\nMD=tty2: no address\n' > $Z8K_OVERLAY/usr/acu/acutype */
#include <stdio.h>
char acutype[5], do_num[5], md_addr[15];
char IF, SC[20], EC[20], TA, PA, LD, EN, RD[20], AB[20], RC, RB, RN, RO, RE;
extern int RW, RA, SP;
int bad;

num(s, x, v) char *s; {
	printf("%s %d", s, x);
	if (x != v) { printf(" WRONG, not %d", v); bad++; }
	printf("\n");
}

str(s, x, v) char *s, *x, *v; {
	char *p;

	printf("%s <", s);
	for (p = x; *p; p++) printf(*p < ' ' ? "\\%03o" : "%c", *p);
	printf(">");
	if (strcmp(x, v)) { printf(" WRONG"); bad++; }
	printf("\n");
}

main() {
	char b[1024], s[80];

	num("agetent r8", agetent(b, "r8") > 0, 1); str("entry", b, "r8|rm8|UDS RM-8:IF=S:SC=\\002:EC=\\003:AB=\\002\\004:TA=\\072:PA=;:LD=?:RD=ab\\003c:RC=C:RW=5:RA=7:SP=1200:FL:ST=long");
	num("agetnum RW", agetnum(b, "RW"), 5); num("agetnum SP", agetnum(b, "SP"), 1200); num("agetnum none", agetnum(b, "ZZ"), -1);
	num("agetflag FL", agetflag(b, "FL"), 1); num("agetflag none", agetflag(b, "NO"), 0);
	num("agetchar IF", agetchar(b, "IF"), 'S'); num("agetchar octal", agetchar(b, "TA"), 072); num("agetchar string", agetchar(b, "ST"), 0); num("agetchar none", agetchar(b, "ZZ"), -1);
	num("agetstr", agetstr(b, "RD", s), 4); str("agetstr", s, "ab\003c"); num("agetstr last", agetstr(b, "ST", s), 4); str("agetstr last", s, "long"); num("agetstr none", agetstr(b, "ZZ", s), 0);
	num("agetent none", agetent(b, "zz"), 0);
	num("getconfig", getconfig("acu0", "tty40"), 1); str("acutype", acutype, "r8"); str("md_addr", md_addr, "5B"); str("do_num", do_num, "");
	num("get_acap", get_acap() > 0, 1); str("SC", SC, "\002"); str("EC", EC, "\003"); str("AB", AB, "\002\004"); num("RW", RW, 5); num("RA", RA, 7); num("SP", SP, 1200); num("PA", PA, ';'); num("RC", RC, 'C');
	bld_telno("555-12P3T4", s); str("bld_telno", s, "\0025B55512;3:4?\003");
	num("getconfig", getconfig("acu1", "tty2"), 1); str("acutype", acutype, "ur"); str("md_addr", md_addr, ""); str("do_num", do_num, "9");
	SC[0] = EC[0] = 0; num("get_acap", get_acap() > 0, 1); str("SC", SC, "ATDT"); str("EC", EC, ""); num("RA default", RA, 1); num("RW default", RW, 0); num("SP default", SP, 0);
	bld_telno("955-1234", s); str("bld_telno", s, "ATDT9551234\015"); bld_telno("95551234", s); str("bld_telno outside", s, "ATDT9,5551234\015");
	num("getconfig tty7", getconfig("acu0", "tty7"), 1); str("md_addr", md_addr, "4A"); num("getconfig the start of a name", getconfig("acu", "tty7"), 0); num("agetent the second name", agetent(b, "rm8") > 0, 1); num("agetent the start of a name", agetent(b, "r"), 0);
	num("getconfig no line", getconfig("acu0", "tty3"), 0); num("getconfig no unit", getconfig("acu7", "tty7"), 0);
	printf("result: %d wrong\n", bad);
	return 0;
}
