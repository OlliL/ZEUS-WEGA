/*
 * The addresses of a dump (sys/kcore.h): the state of the CPU and the registers of the three MMUs, then the memory. This
 * module has no version string; its names are not known from the binary.
 */
#include	<sys/param.h>
#include	<sys/state.h>
#include	<sys/mmu.h>
#include	<sys/kcore.h>

static	struct	crd_hdr	hdr;
static	int	inited;

long	lseek();

static
rdhdr(fd)
	int	fd;
{
	register  long	n;

	n = lseek(fd, 0L, 0);
	if(n == -1)
		return(0);
	n = read(fd, &hdr, sizeof hdr);
	if(n != sizeof hdr)
		return(0);
	inited++;
	return(1);
}

/* the place in the dump of a virtual address of the kernel, -1: not mapped */
long
xlate(addr)
	long	addr;
{
	register  int	seg;
	register  long	off;
	register  int	attr;
	register  long	base;
	long	limit;

	if(!inited)
		return(-1);
	seg = (addr >> 24) & 0377;
	off = addr & 0xffffL;
	attr = hdr.kmmu[seg].sg_attr & 0377;
	if(seg > 0x3e || attr & CPUI_AT)
		return(-1);
	base = ctob((long)hdr.kmmu[seg].sg_base);
	if(attr & DIRW_AT) {
		limit = ctob(256L - (hdr.kmmu[seg].sg_limit & 0377));
		if(off < limit)
			return(-1);
	} else {
		limit = ctob((hdr.kmmu[seg].sg_limit & 0377) + 1L);
#ifdef SHIPPED
		if(off >= limit)
#else	/* one byte too many (issue #674) */
		if(off > limit)
#endif
			return(-1);
	}
	return(base + sizeof hdr + off);
}

long
kseek(fd, addr)
	int	fd;
	long	addr;
{
	register  long	pa;

#ifdef SHIPPED
	if(!inited && rdhdr(fd) == 0)
#else	/* never -1, but xlate() looks at inited again */
	if(!inited && rdhdr(fd) == -1)
#endif
		return(-1);
	if((pa = xlate(addr)) == -1)
		return(pa);
	return(lseek(fd, pa, 0));
}

/* the place in the dump of a physical address */
long
pxlate(addr)
	long	addr;
{
	return(addr + sizeof hdr);
}

long
pseek(fd, addr)
	int	fd;
	long	addr;
{
	return(lseek(fd, pxlate(addr), 0));
}
