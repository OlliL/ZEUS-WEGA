/* cover.c - Z8K_COVER=FILE: which instructions each program image executed (the corpus of a program measures with it
   how much of the original its cases reach). A record per image a process ran (at its exec of the next one and at its
   end), appended to FILE as one line: the guest path, then the addresses (hex, segment << 16 | offset) of the first
   word of every instruction executed. A forked child writes its own record. host/tools/corpuscov.py merges them.
   Until its record is written the map of a process stands in a file of its own, FILE.live.PID.N (the path in the first 1024 bytes, then
   the bits), mapped into it: that of a process ended by SIGKILL stays there, corpuscov.py reads it too. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <unistd.h>
#include "z8k.h"

#define COVER_BITS (1u << 23)	/* 128 segments of 64K */

static const char *cfile;
static Z8K *ccpu;
static char cpath[1024];
static char live[1100];			/* the name of the file of the map */
static int nlive;

static uint8_t *map_new(void)		/* the map in a file; without one (no place) in the memory */
{
	uint8_t *p = MAP_FAILED;
	int fd;
	do {			/* a name may be there: of an ended process with the same number */
		snprintf(live, sizeof live, "%s.live.%d.%d", cfile, (int)getpid(), nlive++);
		fd = open(live, O_RDWR | O_CREAT | O_EXCL, 0644);
	} while (fd < 0 && errno == EEXIST);
	if (fd >= 0) {
		if (ftruncate(fd, sizeof cpath + COVER_BITS / 8) == 0)
			p = mmap(NULL, sizeof cpath + COVER_BITS / 8, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
		close(fd);
		if (p == MAP_FAILED) unlink(live);
	}
	if (p == MAP_FAILED) {
		*live = 0;
		p = calloc(sizeof cpath + COVER_BITS / 8, 1);
		if (!p) { fputs("z8k-emu: no memory for Z8K_COVER\n", stderr); exit(1); }
	}
	memcpy(p, cpath, sizeof cpath);
	return p + sizeof cpath;
}

static void cover_atexit(void)
{
	if (ccpu) cover_flush(ccpu, 1);
}

void cover_start(Z8K *c, const char *path)
{
	if (!cfile) {
		cfile = getenv("Z8K_COVER");
		if (!cfile) cfile = "";
		if (*cfile) atexit(cover_atexit);
	}
	if (!*cfile) return;
	memset(cpath, 0, sizeof cpath);
	snprintf(cpath, sizeof cpath, "%s", path);
	if (!c->cover) c->cover = map_new();
	else {
		memset(c->cover, 0, COVER_BITS / 8);
		memcpy(c->cover - sizeof cpath, cpath, sizeof cpath);
	}
	ccpu = c;
}

void cover_fork(Z8K *c)		/* the child: a map of its own, with what its parent has executed */
{
	uint8_t *old = c->cover;
	int shared = *live != 0;
	if (!old || !shared) return;
	c->cover = map_new();
	memcpy(c->cover, old, COVER_BITS / 8);
	munmap(old - sizeof cpath, sizeof cpath + COVER_BITS / 8);
}

void cover_flush(Z8K *c, int ending)	/* ending: the process ends, its map is not needed any more */
{
	size_t n = 0, cap = 4096;
	char *b;
	int fd;
	unsigned i;

	if (!c->cover || !*cpath) return;
	b = malloc(cap);
	n = snprintf(b, cap, "%s", cpath);
	for (i = 0; i < COVER_BITS / 8; i++) {
		unsigned bit;
		if (!c->cover[i]) continue;
		for (bit = 0; bit < 8; bit++) {
			if (!(c->cover[i] & (1u << bit))) continue;
			if (n + 16 > cap) b = realloc(b, cap *= 2);
			n += snprintf(b + n, cap - n, " %x", i * 8 + bit);
		}
	}
	b[n++] = '\n';
	fd = open(cfile, O_WRONLY | O_APPEND | O_CREAT, 0644);
	if (fd >= 0) {
		flock(fd, LOCK_EX);
		if (write(fd, b, n) != (ssize_t)n) { /* nothing to do */ }
		flock(fd, LOCK_UN);
		close(fd);
	}
	free(b);
	memset(c->cover, 0, COVER_BITS / 8);
	if (ending && *live) unlink(live);
}
