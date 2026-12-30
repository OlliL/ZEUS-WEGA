/*
 * mfile2.h - the header of the global optimizer /lib/gopt (the second part of the C compiler beside codgen:
 * it reads the intermediate language of cparse, reader2.c ... reg2.c). Reconstructed from the binary; the name is that of the
 * original (its SCCS line: mfile2.h 1.7 03/04/83). Layout of NODE (22 bytes, pointers 32 bits) and the tables are measured.
 */
#include "../z8000/macdefs"
#include "../mip/manifest"
#define PASS2		/* what mip/common and mip/rdr have for gopt only */
#define RDFILE	infile	/* mip/rdr */
#define RDSYMS	1
#define RDNAMES	"GLOBAL"
#define RDNLEN	7
#define SYMMEM(n)	taballoc((n) * SYMSZ, 0)
#include "../mip/rdr.h"

/* TREESZ (manifest): 350 nodes in the pool, node[0] .. node[TREESZ - 1] */

union ndu {
	struct {
		int	op;
		int	rall;
		unsigned type;
		char	su;
		char	fsu;
		struct sym *sname;	/* 8 */
		int	pad;		/* 0xC */
		NODE	*left;		/* 0xE */
		NODE	*right;		/* 0x12 */
	}in;
	struct {
		int	op;
		int	rall;
		unsigned type;
		int	w6;		/* 6: for a TEMP */
		int	pad1;		/* 8 */
		int	pad2;		/* 0xA */
		int	temp;		/* 0xC: the number of a TEMP */
		long	lval;		/* 0xE */
		int	rval;		/* 0x12 */
		int	pad4;		/* 0x14 */
	}tn;
	struct {
		int	op;
		int	rall;
		unsigned type;
		char	su;
		char	fsu;
		int	stsize;		/* 8 */
		int	stalign;	/* 0xA */
	}stn;
};

struct qa { unsigned w0; char b2; unsigned fl:1; int w4; };	/* an operand of a quad: 6 bytes (names guessed) */
#define MAXTEMP	3000	/* the temporaries of a function: ctpos, ctneg (quads2), place (wrtil2) */
#define MAXAL	225	/* the aliased variables of a function (alias2) */
/* the kind of an operand (b2; the names are guessed, the meaning from propnd, which prints "badatt" for another) */
#define OANONE	0	/* no operand */
#define OAICON	1	/* an int constant, w4 */
#define OAFCON	2	/* a float constant, fconsttbl[w4] */
#define OATEMP	3	/* a temporary T, w4 */
#define OANAME	4	/* a symbol, symtab[w4] */
#define OALABEL	5	/* a label L, w4 */
#define OASTEMP	6	/* a temporary S of the loop induction (lpind2) */
#define OALCON	7	/* a long constant, constbl[w4] */
#define OABTEMP	8	/* a temporary B (beta2) */

struct pos { char *name; int line; };

/* the quad operators: the names of qtab (debug2.c) with Q, as the strings of the original say QSTORE and QIDR */
#define QADD	1
#define QADDFLD	2
#define QADDR	3
#define QAND	4
#define QANDL	5
#define QBLOCK	6
#define QCALL	7
#define QCASE	8
#define QCTABLE	9
#define QCASEL	10
#define QCEND	11
#define QCOMPL	12
#define QCONV	13
#define QDIV	14
#define QEBLOCK	15
#define QELOOP	16
#define QEND	17
#define QENTRY	18
#define QEQ	19
#define QFIELD	20
#define QFREE	21
#define QGE	22
#define QGT	23
#define QIDR	24
#define QINDEX	25
#define QJP	26
#define QJPC	27
#define QLABEL	28
#define QLE	29
#define QLOAD	30
#define QLOOP	31
#define QLT	32
#define QMOVE	33
#define QMULT	34
#define QNE	35
#define QNOT	36
#define QOR	37
#define QORL	38
#define QREM	39
#define QREGISTER	40
#define QRESTORE	41
#define QRET	42
#define QSAVE	43
#define QSHIFTL	44
#define QSHIFTR	45
#define QSTART	46
#define QSTORE	47
#define QSUB	48
#define QXOR	49
#define QSPR	50
#define QPARR	51
#define QPARV	52
#define QEPR	53
#define QNOCALLS	54
#define QNOOPT	55
#define QOPT	56
#define QSEARCH	57
#define QDESC	58
#define QBBLOCK	59
#define QCOPY	60

/* operators of the trees that manifest does not have */
#define LDPLACE	126	/* the load of a place (QLOAD) */
#define STLOAD	128	/* LDPLACE of the place of a store (fold2) */

struct quad {
	struct quad *next;	/* 0 */
	unsigned op:8;		/* 4 */
	unsigned f7:1, f6:1, f5:1, f4:1, f3:1, f2:1, f1:1, f0:1;
	struct qa c;		/* 6 */
	struct qa a;		/* 0xC */
	struct qa b;		/* 0x12 */
	struct pos pos;		/* 0x18: the file name and the line of the source */
};

static char mfile2sccs[] = "@[$]mfile2.h\t1.7  03/04/83 16:06:50 Copr. 1981 Zilog Inc.";

/* what more than one module uses, in the same form (a module declares what only it uses, or what it sees in a
   form of its own) */
extern int nbeta;
extern struct quad *phquad;
extern int ivagain;
extern struct dl *lpdefs;
extern int nqmoved;
extern int nstemps;
extern int nltemps;
extern int copyins;
extern struct dl *flpdefs;
extern int nivelim;
extern int nbeta0;
extern int aflag;
extern struct dl *alloclpdef();
extern int *altab;
extern char *arhigh[];
extern char ascii[];
extern int blkno;
extern void clearflags();
extern void clrvec();
extern long constbl[];
extern int ctmpoff;
extern int ctneg[];
extern int ctpos[];
extern struct pos curpos;
extern NODE *curproc;
extern struct quad **defs;
extern void deledge();
extern struct quad *delquad();
extern void denorm();
extern FILE *dfile;
extern int dflag;
extern int dfwords;
extern struct dnode *domroot;
extern void ebbopt();
extern int eflag;
extern NODE *eread();
extern void freelist();
extern long ftell();
extern char ftitle[];
extern void genquads();
extern int hdrblk;
extern int *idfn;
extern long ifpos;
extern FILE *infile;
extern struct quad *insertquad();
extern struct quad *lastq;
extern int lineno;
extern void livevars();
extern struct loop *loops;
extern int lvwords;
extern struct sym *mapn();
extern int maxblk;
extern int nadr;
extern int nal;
extern int nconst;
extern int nctmp;
extern int nctmpuses;
extern int ndefs;
extern int nfconst;
extern NODE node[];
extern void normop();
extern int nptr;
extern int ntl;
extern void orvec();
extern void pr();
extern void prgraph();
extern void propnd();
extern void prqall();
extern void prquad();
extern void prquads();
extern void prtags();
extern void prvec();
extern int qflag;
extern struct quad *qmove();
extern long rdin();
extern int olevel;
extern int zflag;
extern int nlabrm;
extern int njmprm;
extern int ndeadrm;
extern int hascall;
extern int bdebug;
extern int ddebug;
extern int ldebug;
extern int pdebug;
extern int fdebug;
extern int rdebug;
extern int sdebug;
extern int maxtmp;
extern int startblk;
extern void setbit();
extern struct quad *skiphdrs();
extern int *srchdef();
extern FILE *stfile;
extern long stg;
extern struct sym *symtab;
extern char *taballoc();
extern void tabfree();
extern NODE *talloc();
extern NODE *tcopy();
extern int tflag;
extern int tl[];
extern int nlabsave;
extern int nparm;
extern int nexttmp;
extern int vafc;
extern long frame0;
extern int *vertex;

struct edge { int next; int blk; };	/* an entry of the edge lists of flow2.c: 4 bytes (guessed) */
/* a quad QBBLOCK has the record of its block in the bytes of c */
struct brec {	/* 28 bytes */
	unsigned *liveout, *livein, *reachout;	/* the bit vectors of live2.c */
	int	loopno;		/* the number of the loop the block is in, 0: none */
	int	callfnd;	/* 1: a call in that loop */
	unsigned *kill, *gen, *reachin;	/* kill and gen: of the analysis made last */
};
union crec { struct qa c; struct brec *rec; };
#define BREC(q)	(((union crec *)&(q)->c)->rec)
struct bt {	/* an entry of betatbl: 10 bytes (guessed names) */
	int	alias;		/* the position of the alias class; struct aln begins with it */
	int	sym;		/* the symbol, symtab[sym] */
	int	tempno;		/* the temporary */
	int	offset;		/* the place of an OASTEMP in the frame, < 0: none yet */
	unsigned bopt:1,	/* in the table of the live variables */
		lpopt:1,	/* set in the loop */
		isaddr:1,	/* the address of a known place */
		ptrcopy:1,	/* the copy of a pointer variable */
		fld:1,		/* a bit field, or the place one is stored in */
		rest:11;
};
struct bl { struct bl *next; int blk; };	/* a list of blocks: 6 bytes */
struct loop { struct bl *bls; int hdr; struct loop *link; struct bl *exits; int tail; int cnt;
	unsigned b15:1, b14:1, b13:1, b12:1, b11:1, b10:1; };	/* a loop: the blocks, the header block, the next loop: 20 */
struct dnode { struct dnode *next; struct dnode *down; int dblkno; };	/* the dominator tree: 10 */
struct aln { int x0; struct aln *next; struct aln *link; };	/* a node of the alias lists (link: the list of the lists): 10 */
struct rn { struct rn *next; int idx; };	/* a node of the reach map: 6 */
struct lv { unsigned kind:1, alias:1, var:14; };	/* an entry of the table of the live variables: 2 */
struct nd { struct qa c0; unsigned f15:1, f14:15; long v; struct qa c12; struct nd *link; };	/* a node of the induction variable lists: 22 */
struct dl { int x0; struct quad *q; struct nd *l6; struct dl *l10; struct qa e14; int x20;
	unsigned f15:1, f14:1, f13:1, f12:1, f11:1, f10:1, rest:10; struct dl *next; };	/* a definition in a loop: 28 */
struct hent { struct hent *next; int op; int v1; int v2; int val; unsigned cst:1, num:15; struct quad *q; };	/* an entry of htab: 18 */
struct vn { struct vn *next; struct qa a; int val; int al; unsigned cst:1, dead:1, rest:14; };	/* a value number: 16 */
struct gedge { int k; struct gedge *next; };	/* an edge of the interference graph (reg2.c): 6 */
struct gn { int row; struct gn *link; struct gedge *edges; int degree; int color; int size; int cost; unsigned f15:1; };	/* a node of it: 20 */
struct gnn { int row; struct quad *q; int blk; int size; };	/* an entry of gnodes, a quad that wants a register (row: its node, size: in registers): 10 */
struct fct { int rv; double d; };	/* an entry of fconsttbl: the label (or the register value) and the value (guessed) */
struct ctent { int a, b; };	/* an entry of ctmp (guessed) */
extern int numtab[];	/* the members of the structures: the numbers of their symbols, 0 behind the last one */
struct tagent { int tag; struct sym *sym; };	/* an entry of tagtab (guessed) */
struct stent { struct quad *q; struct sym *s; };	/* an entry of stores (guessed) */
/* the tables of more than one module (their definitions: gdata.h) */
extern struct quad **blks;
extern struct edge *edges;
extern struct bt *betatbl;
extern struct fct fconsttbl[];
extern struct nd *freend;
extern int qop[], qdop[];
