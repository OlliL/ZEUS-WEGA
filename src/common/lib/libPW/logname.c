char *
logname()
{
	char *getenv();

	return(getenv("LOGNAME"));
}
