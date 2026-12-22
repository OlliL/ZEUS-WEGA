/*
 * bss3.c - the common data, in the order of ZEUS 3.21: linked first, it gives their order (no code, no data).
 */
#include "mfile3"

/* the common data, in the order of ZEUS 3.21 */
NODE node[TREESZ];
int lineno;
int retlab;
int nlabsave;
int regtop;
int regmask;
int maxreg;
int minreg;
int unused1;
FILE *stfile;	/* the symbol table file */
FILE *dfile;	/* the data file */
char ibuf[BUFSIZ];	/* the buffers of stdin, the symbol table file and the data file (ZEUS 3.21; the names are guesses) */
char sbuf[BUFSIZ];
char dbuf[BUFSIZ];
int nftab;	/* ZEUS 3.21, -F (Fortran ENTRY): the entries of the function so far (the names are guesses) */
int nrecur;	/* cleared by p2compile() itself */
int lflag;
int regD;	/* (7), 0x8f1e (0x10), 0x8e18 (0x13), 0x8f8c (1) */
long paroff;	/* next free place for the parameters of a call (bits) */
long tmpoff;	/* the next free temporary (bits) */
long frame0;
long maxoff;	/* the largest frame offset so far */
long parmax;
int regE;
int regF;
NODE *stotree;	/* the subtree that has to be stored first */
int stocook;
long stg;	/* the offset of the global section in the symbol table file */
int regG;
int regA;
int regB;
int regC;
int nparmtab;
struct parment parmtab[121];
struct fent ftab[20];
int nparm;
struct sym *symtab;
NODE *deltrees[DELAYS];
int deli;
int callflag;
int fregs;	/* set to 8 by the start of the program */
int ffregs;	/* set to 4 */
NODE resc[3];	/* the work registers RESC1 .. RESC3 (0x8f24); the contents stay from call to call; a 4th entry because allo reads one past the last */
struct tagent tagtab[550];
int numtab[1001];	/* the number table */
int nmembytes;
int nnumbytes;
long nsymbytes;
long nasciibytes;
int nsyms;	/* the symbols read so far */
int nmems;
int nnums;
int unused2;
int gnumbytes;
long gsymbytes;
long gasciibytes;	/* the global section */
long symbase;	/* the start of the symbols of the global section */
int gnumcount;	/* only written */
int nglob;	/* the entries of tagtab */
#ifdef SEG
struct rv regvar[17];	/* host: 11 in WEGA; a floating register (16 to 23) indexes up to 16, over gnumcount and numtab of WEGA (issue #583) */
#else
struct rv regvar[17];	/* host: 12 in WEGA, see above; symbol, tag of the symbol or of the temporary, register, type, saved class */
#endif
struct sym *symtab0;
struct sym *fpsym1;
struct sym *fpsym2;
int fi;	/* the entry prolog writes the code of */
char fname[100];
int structret;	/* the function returns a structure */
int entlab;
int jlab;
int cbflag;
int upperlval;	/* print the high word of a long constant */
int nsave;	/* registers saved by the cases 33 and 34 */
int saveorig[2];	/* the register that was saved */
int savereg[2];	/* where it went */
int savecls[2];	/* its class */
int fldsz;
int fldshf;	/* the field that tshape found (size, offset, shift) */
int fldoff;
struct rs *rsuse;
struct rs *rsfree;
int argstop;	/* the rest of the arguments go to the stack */
int argreg;	/* the next word register for an argument, counts down from 7 */
int argfreg;	/* the next float register, counts down from 0x13 */
#ifndef SEG
int ordflag;	/* set to 0x14 while offstar orders a register that is not preferred */
int unused3[23];
#endif
struct arg argl[11];
int nargs;
struct optab *rwdefault;	/* the entry with needs == REWRITE (the default rewrite entry) */
struct optab *opptr[129];	/* the first table entry that can serve an operator */
#ifdef SEG
int unused3[24];
#endif
struct rs *rspool;
struct rs pool[NPOOL];
int rsdepth;	/* saved lists */
int rsflag2;	/* number of entries of rstab2 */
int rsflag1;	/* only cleared (rsdepth, rsflag2 too): their functions are gone in ZEUS 3.21 */
int mcountlab;
int structlab;
long structsz;
struct tmpent tmptab[80];
