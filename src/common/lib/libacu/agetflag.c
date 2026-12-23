agetflag(bp, id)
char	*bp, *id;
{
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
			return(1);
		}
	}
	return(0);
}
