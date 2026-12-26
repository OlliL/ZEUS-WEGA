/*
 * crash of ZEUS 3.21: System III with the tables of the segmented kernel (base: crash of the Plexus). The names of the
 * globals and of the functions of seek.c are not known from the binary.
 */
#include	<stdio.h>
#include	<s.out.h>
#include	<sys/param.h>
#include	<sys/dir.h>
#include	<signal.h>
#include	<sys/mmu.h>
#include	<sys/proc.h>
#include	<sys/user.h>
#include	<sys/state.h>

struct	uarea	{
	struct	user	u;
	char	sysstk[USIZE * 256 - sizeof (struct user)];
} x;

struct	tsw	{
	char	*t_nm;
	int	t_sw;
	char	*t_dsc;
} ;

struct	prmode	{
	char	*pr_name;
	int	pr_sw;
} ;

extern	int	kmem;
extern	int	mem;
extern	int	virt;

/* the entries of the tables of the kernel; with the network they are longer (Xnet: there is a _netoff) */
#ifdef NETKERN
extern	int	Xnet;
#define	PROCSZ	(sizeof (struct proc) + (Xnet ? 4 : 0))
#define	FILESZ	(sizeof (struct file) + (Xnet ? 2 : 0))
#define	TTYSZ	(sizeof (struct tty) + (Xnet ? 20 : 0))
#else
#define	PROCSZ	sizeof (struct proc)
#define	FILESZ	sizeof (struct file)
#define	TTYSZ	sizeof (struct tty)
#endif

extern	long	Buf, Hbuf, Callout, File, Inode, Locklist, Proc,
		Mount, Swap, Core, Sys, Time, Panic, Etext, Text,
		End, Lbolt, U, Ustk, Clist, Tty;
extern	int	Nbuf, Nhbuf, Nfile, Ninode, Nflock, Nmount, Nproc,
		Maxuprc, Nclist, Ntext, Numterms;
extern	struct	state	state;

/* a table of the kernel is read at a virtual address, translated by the image of the MMU when a dump is read (seek.c) */
#define	KSEEK(fd, a)	(virt ? kseek(fd, (long)(a)) : lseek(fd, (long)(a), 0))
#define	PSEEK(fd, a)	(virt ? pseek(fd, (long)(a)) : lseek(fd, (long)(a), 0))

/*
 * The next symbol: a long name goes on in the entries behind its own. The division rounds down, one entry too few:
 * the tail of the name is taken for a symbol (issue #669).
 */
#define	NEXTSYM(sp)	((sp->sn_name[0] & ~0177) ? \
	(sp += ((sp->sn_name[0] & 0177) + 6) / sizeof (struct s_nlist)) : sp++)

/* a slot behind the end of a table; the table has n slots, slot n is let through (issue #670) */
#define	BEHIND(c, n)	((c) > (n))

long	lseek(), kseek();
char	*ctime(), *strcpy(), *strcat();
struct	s_nlist	*search(), *symsrch(), *nmsrch();
#define	STACK	1
#define	UAREA	2
#define	FILES	3
#define	TRACE	4
#define	QUIT	5
#define	INODE	7
#undef	MOUNT
#define	MOUNT	8
#define	TTY	9
#define	Q	10
#undef	TEXT
#define	TEXT	11
#define	TNS	13
#define	DS	14
#define	PROC	15
#define	STAT	16
#define	BUFHDR	20
#define	BUFFER	21
#define	TOUT	22
#define	NM	23
#define	OD	24
#define	MAP	25
#define	VAR	28
#define	ECHOA	29
#define	PHYS	30
#define	LOCKS	31
#define	HBUF	32

#define	DIRECT	2
#define	OCTAL	3
#define	DECIMAL	4
#define	CHAR	5
#define	WRITE	6
#define	BYTE	8
#define	LONGDEC	9
#define	LONGOCT	10
#define	HEX	11
#define	LONGHEX	12
#define	HEXBYTE	13
