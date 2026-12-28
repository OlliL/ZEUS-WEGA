#include <stdio.h>

extern char	acutype[], do_num[], md_addr[];
char	*strtok();

getconfig(phone, modem)
char	*phone, *modem;
{
	char	buf[80];
	char	*p, *v;
	int	found;
	int	mfound;
	FILE	*fp;

	if ((fp = fopen("/usr/acu/acutype", "r")) == NULL)
		return(-1);
	mfound = 0;
	found = 0;
	while (fgets(buf, 80, fp) != NULL) {
		if ((p = strtok(buf, "=:\n")) == NULL || (v = strtok(NULL, "=:\n")) == NULL)
			continue;
		if (strcmp(p, "PN") == 0) {
			if (found)
				break;
			if (strcmp(phone, v) == 0)
				found++;
		}
		else if (!found)
			continue;
		else if (strcmp(p, "TY") == 0)
			strncpy(acutype, v, 4);
		else if (strcmp(p, "DO") == 0)
			strncpy(do_num, v, 4);
		else if (strcmp(p, "MD") == 0) {	/* line or line.address */
			for (p = v; *p != '.' && *p != '\0'; p++)
				;
			if (*p == '.')
				*p++ = '\0';
			if (strcmp(modem, v) == 0) {
				mfound++;
				strncpy(md_addr, p, 14);
				break;
			}
		}
	}
	fclose(fp);
	if (found && mfound)
		return(1);
	return(0);
}
