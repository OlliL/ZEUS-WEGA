/* issue #184: fortran is a name as any other */
int fortran, *pf;
f(fort) { fortran = fort; pf = &fortran; return fortran + 1; }
