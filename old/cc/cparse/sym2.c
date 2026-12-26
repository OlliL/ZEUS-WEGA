# include "mfile1"

sputc( c, f ) FILE *f; {
	return( putc( c, f ) );
	}

#ifndef OLD_VX
aobeg(){
	}
#endif
