#include <stdio.h>

agetent(bp, name)
char	*bp, *name;
{
	int	found, i;
	char	buf[80];
	char	*p;
	FILE	*fp;

	if ((fp = fopen("/usr/acu/acucap", "r")) == NULL)
		return(-1);
	found = 0;
	*bp = '\0';
	while (fgets(buf, 80, fp) != NULL) {
		p = buf;
		if (!found) {
			if (strncmp(p, name, 2) != 0)
				continue;
			found++;
		}
		while (*p != '\n')
			p++;
		p--;
		if (*p == '\\') {
			*p = '\0';
			p = buf;
			if (*p == '\t')
				p++;
			strcat(bp, p);
		}
		else {
			p++;
			*p = '\0';
			p = buf;
			if (*p == '\t')
				p++;
			strcat(bp, p);
			break;
		}
	}
	fclose(fp);
	if (found)
		return(strlen(bp));
	return(0);
}
