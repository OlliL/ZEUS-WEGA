#include <stdio.h>

agetent(bp, name)
char	*bp, *name;
{
	int	found, more;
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
			if (!isname(p, name))
				continue;
			found++;
		}
		while (*p != '\n' && *p != '\0')
			p++;
		*p = '\0';
		more = p > buf && *--p == '\\';
		if (more)
			*p = '\0';
		p = buf;
		if (*p == '\t')
			p++;
		strcat(bp, p);
		if (!more)
			break;
	}
	fclose(fp);
	if (found)
		return(strlen(bp));
	return(0);
}

/* name is one of the names of the entry p: "r8|rm8|UDS RM-8:IF=..." */
static
isname(p, name)
char	*p, *name;
{
	int	n;

	n = strlen(name);
	for (;;) {
		if (strncmp(p, name, n) == 0 && (p[n] == '|' || p[n] == ':'))
			return(1);
		while (*p != '|') {
			if (*p == ':' || *p == '\0')
				return(0);
			p++;
		}
		p++;
	}
}
