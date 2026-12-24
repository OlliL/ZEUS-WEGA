/* rand and srand of V7; the rand of usr/games/fortune (08/82), quiz has the same code of its time */
static	long	randx = 1;

srand(x)
unsigned x;
{
	randx = x;
}

rand()
{
	return(((randx = randx*1103515245 + 12345)>>16) & 077777);
}
