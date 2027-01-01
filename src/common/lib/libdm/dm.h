/*
 * dm.h: the files of the download monitor library
 */
struct file {
	int	in;		/* the port to read from */
	int	out;		/* the port to write to */
	int	flag;		/* 1 read, 2 write */
};
extern struct file	_openfile[];

/* chario.s, segio.s: as cuts the names of its objects to 8 characters */
#define _outchar	_outcha

#define NFILE	11

/* the ports are routines of the monitor in the PROM (chario.s) */
#ifndef SEG
#define TTYIN	0xFDC
#define TTYOUT	0xFC8
#define PDPIN	0xD9C
#define PDPOUT	0x78E
#else
#define TTYIN	0xAD8
#define TTYOUT	0xB76
#define PDPIN	0x169E
#define PDPOUT	0xF3C
#endif

