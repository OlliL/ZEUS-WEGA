putc(c, fd)
char	c;
int	fd;
{
	write(fd, &c, 1);
}
