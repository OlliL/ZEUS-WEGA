#include <stdio.h>

extern char	acutype[], do_num[], md_addr[];
char	*strtok();

getconfig(phone, modem)
char	*phone, *modem;
{
	char	buf[80];
	char	*p;
	int	found;
	int	mfound;
	FILE	*fp;

	if ((fp = fopen("/usr/acu/acutype", "r")) == NULL)
		return(-1);
	mfound = 0;
	found = 0;
	while (fgets(buf, 80, fp) != NULL) {
		if (strcmp(p = strtok(buf, "=:"), "PN") == 0) {
			if (found)
				break;
			if (strncmp(phone, strtok(NULL, "=:"), strlen(phone)) == 0)
				found++;
		}
		else if (strcmp(p, "TY") == 0) {
			if (found)
				strcpy(acutype, strtok(NULL, "=:"));
		}
		else if (strcmp(p, "DO") == 0) {
			if (found)
				strcpy(do_num, strtok(NULL, "=:"));
		}
		else if (strcmp(p, "MD") == 0) {
			if (found && strncmp(modem, p = strtok(NULL, "=:"), strlen(modem)) == 0) {
				mfound++;
				for (;;) {
					if (*p == '.') {
						p++;
						strcpy(md_addr, p);
						break;
					}
					if (*p == '\n') {
						*md_addr = '\0';
						break;
					}
					p++;
				}
				break;
			}
		}
	}
	fclose(fp);
	if (found && mfound)
		return(1);
	return(0);
}
