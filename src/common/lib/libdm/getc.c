char getc(fd)
int	fd;
{
	char	c;

	if (read(fd, &c, 1) == 0)
		return(0);
	return(c);
}
