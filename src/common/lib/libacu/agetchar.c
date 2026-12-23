agetchar(bp, id)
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
			if (*bp != '\\') {
				bp++;
				if (*bp != ':')
					return(0);
				bp--;
				return(*bp);
			}
			bp += 2;
			n = (*bp - '0') << 3;
			bp++;
			n = (*bp - '0') + n;
			return((char)n);
		}
	}
	return(-1);
}
