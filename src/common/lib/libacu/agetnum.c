agetnum(bp, id)
char	*bp, *id;
{
	int	n;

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
			if (*bp == '\\')
				return(0);
			n = atoi(bp);
			if (n == -1)
				return(0);
			return(n);
		}
	}
	return(-1);
}
