extern char	acutype[];
extern char	SC[], EC[], AB[], RD[];
extern char	IF, TA, PA, LD, EN, RC, RB, RN, RO, RE;
int	RW, RA, SP;

get_acap()
{
	char	buf[1024];
	int	n;

	if ((n = agetent(buf, acutype)) > 0) {
		agetstr(buf, "SC", SC);
		agetstr(buf, "EC", EC);
		IF = agetchar(buf, "IF");
		TA = agetchar(buf, "TA");
		PA = agetchar(buf, "PA");
		LD = agetchar(buf, "LD");
		EN = agetchar(buf, "EN");
		agetstr(buf, "AB", AB);
		RC = agetchar(buf, "RC");
		RB = agetchar(buf, "RB");
		RN = agetchar(buf, "RN");
		RO = agetchar(buf, "RO");
		RE = agetchar(buf, "RE");
		agetstr(buf, "RD", RD);
		if ((RW = agetnum(buf, "RW")) < 0)
			RW = 0;
		if ((RA = agetnum(buf, "RA")) < 0)
			RA = 1;
		if (agetflag(buf, "SP"))
			SP = agetnum(buf, "SP");
		else
			SP = 0;
	}
	return(n);
}
