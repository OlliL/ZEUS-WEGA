agetstr(bp, id, buf)
char	*bp, *id, *buf;
{
	char	*p;
	int	c, i;

	while (*bp != ':')
		bp++;
	bp++;
	while (*bp) {
		if (strncmp(bp, id, strlen(id)) != 0) {
			while (*bp != ':') {
				if (*bp == '\0')
					break;
				bp++;
			}
			if (*bp)
				bp++;
		}
		else {
			while (*bp != '=')
				bp++;
			bp++;
			p = buf;
			while (*bp != ':' && *bp) {
				if (*bp != '\\')
					*buf++ = *bp++;
				else {
					bp++;
					if (sscanf(bp, "%3o", &c) != 1) {
						buf = p;
						goto bad;
					}
					*buf++ = c & 0177;
					bp += 3;
				}
			}
			*buf = '\0';
			return(strlen(p));
		}
	}
bad:
	*buf = '\0';
	return(0);
}
