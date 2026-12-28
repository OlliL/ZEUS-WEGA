/*
 * ld.h - declarations shared by the C files of sld (structs, functions, variables).
 * The uninitialized variables are defined in copyname.c (in the order of their allocation, see there), the initialized ones in the
 * file that owns them.
 */

/* pass two segment table entry (dump strings: segno, s_coff, s_doff, s_boff, s_code, s_data, s_bss, atr, torig, dorig, borig) */
struct p2seg {
	char segno;
	char s_coff;
	char s_doff;
	char s_boff;
	int s_code;
	int s_data;
	int s_bss;
	int atr;
	char pad[4];
	int segidx;
	struct p2seg *nxt;	/* in the order of the numbers */
	int torig;
	int dorig;
	int borig;
	int home;		/* the segment its sections are meant for, -1: a segment of -R or of the stack */
	int had;		/* the kinds of its sections before an overlay was made */
	int moved;		/* the addresses of the options do not count */
	int tfirst;		/* the blocks of its text (xtnext) and of its data (datnext) */
	int tlast;
	int dfirst;
	int dlast;
};
/* bits of atr */
#define ATEXT	1
#define ADATA	2
#define ABSS	4
#define ASTACK	8
#define AORG	0x10	/* the text has an address; << 1: the data, << 2: the bss */

#define SEGMAX	0xfffeL		/* the most bytes of a segment */
#define NP2SEG	256		/* entries of p2tab */
#define NMLIST	50		/* files of -M */
#define NLIB	1024		/* entries of the library list */
#define NSYMB	0x0ffa		/* symbols */
#define NHASH	4092		/* slots of the hash table */
#define NLOCAL	4081		/* undefined symbols of an object */
#define NCMDARG	2000		/* words of a command file */
#define NCMDBUF	10000		/* their characters */
#define NAMEMAX	126		/* characters of a symbol */
#define LIBNAME	64		/* the longest NAME of -lNAME */

/* stksegn: the segment of the stack; -1: one of its own behind the last one */
#define NOSTACK	-2		/* _stkseg is not used */
#define LASTSEG	-3		/* the last segment of the program */

/* a segmented address: the number of the segment and an offset */
#define SEGADDR(p, off)	(((long)(p)->segidx << 24) + (unsigned)(off))
/* segment table entry of an object file: the first 16 bytes of a p1seg */
struct fseg {
	char segno;
	char s_coff;
	char s_doff;
	char s_boff;
	int s_code;
	int s_data;
	int s_bss;
	int atr;
	char pad1[4];
};
struct bytes2 {
	char c0;
	char c1;
};
/* input buffering (Plexus ld: page, stream) */
struct page {
	int nuser;
	int bno;
	int nibuf;
	int buff[256];
};
/* archive member header (Plexus ld: archdr; the times and the size are longs here) */
struct archdr {
	char aname[14];
	long atime;
	char auid;
	char agid;
	int amode;
	long asize;
};
/* symbol table entry and the current symbol (Plexus ld: symbol, cursym; the layout is WEGA's: 16 bytes) */
struct symbol {
	long svalue;
	char stype;
	char sxtra;
	int sseg;
	char sname[8];
};
/* symbol of a segmented object file (14 bytes) */
struct ssym {
	long ssval;
	char sstyp;
	char ssseg;
	char ssnam[8];
};
/* entry of the ranlib table of contents of an archive (12 bytes) */
struct rlent {
	long roff;
	char rname[8];
};
/* local symbol table of a file: index in the file -> symbol (Plexus ld: local; 6 bytes) */
struct local {
	int locindex;
	struct symbol *locsymbol;
};
/* header of an object file as it is read (hx: not used here) and the header of the output (Plexus ld: filhdr; 24 bytes) */
struct objhdr {
	int hmagic;
	long hx;
	long hbss;
	int hsegsz;
	int hsymsz;
	long hentry;
	int hrelflg;
	int hy;
	int hz;
};
struct filhdr {
	unsigned fmagic;
	long tsize;
	long dsize;
	long bsize;
	unsigned ssize;
	long entry;
	char fstamp[2];
	int relflg;
};
/* output buffer (Plexus ld: buf) */
struct buf {
	int fildes;
	int nleft;
	int *xnext;
	int iobuf[256];
};
struct pghdr {
	int nuser;
	int bno;
};
struct stream {
	int sres;
	int bno;
	int nibuf;
	int *ptr;
	int size;
	struct page *pno;
};
/* entry of the list of files of -M (mlist_add): the segments for t, d, b of a file name */
struct mlist { int mtext; int mdata; int mbss; char *mname; };
/* pass one segment table entry (one per segment of an input file; dump strings: s_code, ctrel, ncoff, ncode, xtnext ...) */
struct p1seg {
	char segno;
	char s_coff;
	char s_doff;
	char s_boff;
	int s_code;
	int s_data;
	int s_bss;
	int atr;
	char pad1[4];
	int ctrel;
	int cdrel;
	int cbrel;
	struct p2seg *ncode;
	struct p2seg *ndata;
	struct p2seg *nbss;
	int ncoff;
	int ndoff;
	int nboff;
	long tbase;
	long dbase;
	int xtnext;
	int datnext;
};

/* functions */
long calloc();
long signal();
int flush();
int swap_bytes();
int unpack_run();
int map_sym();
put_sym();
int cp8c();
struct symbol **lookup_name();
struct symbol *table16_entry();
struct symbol *next_entry();
char *realloc();
int put_int_buf();
int lseek();
int read();
int close();
int put_name();
int write();
struct p1seg *get_block();
struct p1seg *obj_block();
unsigned copy_blocks();
struct p2seg *new_seg();
struct p2seg *find_seg();
struct p2seg *split_seg();
struct p2seg *seg_of();
struct mlist *find_file();
long origin();
long fill_page();
int number();
int copy_segs();
int copy();
int put_all();
int unlink();
int link();
int delexit();
int open();
int error();
int get();
int dseek();
int mget();
int swap();
int load1();
int creat();
int mput();
int swap_pair();
int getfile();
int load2();
int warn_sym_redef();
int half();
int resv_seg();
struct symbol **pslookup();
int load_header();
int ranlib_scan();
int chk_ranlib();
long ensure_buf();
int sscanf();
int middle();
int setupout();
int load2arg();
int finishout();
char *strchr();
int endload();
int ldrsym();
int readhdr();
int mkfsym();
int read_entry_hdr();
int load2seg();
int swap_quad();
int load2td();
struct symbol *lookloc();
int index16();
int swab();
int make_blk();
int enter();
int symreloc();
int add();
char *rindex();
int strcpy();
int strcat();
int strncmp();
int fstat();
int mktemp();
int tcreat();
int init_entry();
int init_signals();
int exit();
int symtab_alloc();
int scan_options();
int segtab_alloc();
int load1arg();
int reg_sect_addr();
int scan_m_opt();
int read_words();
struct symbol **slookup();
int resize_symtab();
int access();
int lay_out();
int atoi();
char *strrchr();
int mlist_add();
int high_byte();
int place_sec();
int put_pad();
int main();

/* variables */
extern struct p1seg **blktab;
extern int delarg;
extern int nundef;
extern int arflag;
extern int rflag;
extern char tfname[];
extern char *ofilename;
extern struct local local[];
extern int sflag;
extern int xflag;
extern struct buf soutb;
extern int symindex;
extern struct buf toutb;
extern unsigned nsym;
extern struct symbol *symtab;
extern struct p2seg p2tab[];
extern struct buf tmpoutb;
extern struct buf doutb;
extern struct buf troutb;
extern struct buf droutb;
extern struct symbol *lastsym;
extern struct symbol **symhash[];
extern int ctrel;
extern int cdrel;
extern int cbrel;
extern struct p2seg *p2head;
extern int wflag;
extern int ofilfnd;
extern int errlev;
extern struct buf routb;
extern char *aoutnam;
extern int nwsym;
extern long tsize;
extern long dsize;
extern long bsize;
extern int tbflag;
extern int zflag;
extern long *libp;
extern int swapflg;
extern struct page page[2];
extern struct pghdr fpage;
extern struct stream text;
extern struct stream reloc;
extern struct archdr archdr;
extern struct symbol curbuf[];	/* the current symbol and the rest of its name */
#define cursym	curbuf[0]
#define lnbuf	((char *)&curbuf[1])
extern struct filhdr filhdr;
extern int maxblk;
extern int nblks;
extern int nrflag;
extern int nlflag;
extern int pnflag;
extern unsigned rlsize;
extern long rlbuf;
extern struct symbol *p_edata;
extern int infil;
extern int np2seg;
extern int segobj;
extern char cmdbuf[];
extern char libname[];
extern char *cmdargv[];
extern char **cmdav;
extern int cmdac;
extern char *pname;
extern char *filname;
extern int stksegn;
extern int fblk;
extern int nblk;
extern struct rlent *rltab;
extern int rlcnt;
extern int secspec;
extern int iflag;
extern unsigned secorg[][5];
extern long liblist[];
extern struct p2seg *lastt;
extern struct p2seg *lastd;
extern struct p2seg *lastb;
extern int segtsz;
extern int hdrsz;
extern int Sflag;
extern int Xflag;
extern int nsymf;
extern int segmode;
extern struct mlist mlist[];
extern struct symbol *hshtab[];
extern int symbytes;
extern char libpath[];
extern long tcum;
extern long dcum;
extern int dseg;
extern int tseg;
extern int bseg;
extern int Oflag;
extern struct symbol *entrypt;
extern char **curarg;
extern int incmd;
extern int mcnt;
extern int dflag;
extern char *cmdfile;
extern struct symbol *p_etext;
extern struct symbol *p_end;
extern struct symbol *p_stkseg;
extern char secflg[][5];
extern char *secnam[];
extern int mlcnt;
extern char symdef[];
extern char premeof[];
