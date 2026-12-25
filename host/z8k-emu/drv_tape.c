/* drv_tape.c - the tapes of ZEUS 3.21 (increment 255, A1): ct, the cartridge (src/zeus/uts/dev/ct.c), and mt, the streaming tape (mt.c), block and
 * raw. Test: tests/tape.c.
 *
 * The line "tape ctN|mtN FILE [size=BYTES]" of the machine puts the image FILE into drive N. The image is a SIMH .tap, as our installation tape
 * (host/tapes): per record its length (32 bits, little endian), the bytes, a padding byte when odd, the length again; length 0: a file mark; bit 31
 * of the length: a bad record; 0x70000000 + N: the records of track N follow; 0xffffffff: the end. A file without write permission is a write protected tape;
 * no file: no tape. Another file under the name (operator insert): another tape has been put in.
 *
 * Two layers, as in the machine:
 *   the drive    (ct_hw, mt_hw) one command of the controller on the image; its result is the status the kernel reads. ct: by the firmware of the
 *                controller (ROMs 34-0607, 34-0608; the addresses below are in it). mt: there is no document of the controller, only what
 *                the driver expects; a guess is marked.
 *   the kernel   (ct_run, mt_run: start and interrupt of a request in one loop; open, close, ioctl) as the sources have them, with their oddities.
 * The state of a drive is a file of the run directory (tape.ct0): the processes of a run share it. The last close is found with a lock (tape.ct0.open)
 * that every process holds which has the device open; a process ended by a signal closes at the next open of the drive.
 * Not modelled: the times, the gaps (ERASE does nothing: a write cuts off what follows it), the buffer cache. */
#include "wega.h"
#include <stdint.h>
#include <sys/file.h>

int u_deverr;				/* u.u_deverr: r5 of a failed call (sc_err) */

#define CT_SIZE 4320000L		/* bytes per track: 450 feet, 6400 bits per inch, without the gaps (an upper bound) */
#define MT_SIZE 40000000L		/* 2400 feet, 1600 bytes per inch */

typedef struct {
	int32_t open, minor;
	int32_t flag, err;		/* the kernel's: ct_flag, ct_err; m_flag, m_err */
	uint32_t blk, last, file, trk, size;
	int32_t loaded, mode, track, pos[4];	/* the drive's: the number of the next record of each track */
	uint64_t dev, ino;		/* the tape in it */
	uint32_t gen;			/* counts the writes: the table of another process is old */
} Unit;

typedef struct { off_t at; uint32_t len; int track, bad; } Rec;	/* at: the first length word; len 0: a file mark */

typedef struct {
	int mt, no, sfd, fd, ro;	/* sfd the state file (locked), fd the image or -1 */
	long cap;
	Unit u;
} Drive;

static Rec *rec;			/* the records of the image last used */
static int nrec, mrec, hasmark;
static struct { uint64_t dev, ino; off_t size; uint32_t gen; } known;

/* ------------------------------------------------------------ the image */

static uint32_t le32(int fd, off_t at, int *ok)
{
	uint8_t b[4];
	*ok = pread(fd, b, 4, at) == 4;
	return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24;
}

static int put32(int fd, off_t at, uint32_t v)
{
	uint8_t b[4] = { v, v >> 8, v >> 16, v >> 24 };
	return pwrite(fd, b, 4, at) == 4;
}

static void scan(Drive *d)
{
	struct stat st;
	off_t at = 0;
	int ok, track = 0;
	if (fstat(d->fd, &st) < 0) return;
	if (known.ino == st.st_ino && known.dev == st.st_dev && known.size == st.st_size && known.gen == d->u.gen) return;
	nrec = hasmark = 0;
	for (;;) {
		uint32_t v = le32(d->fd, at, &ok), len = v & 0xffffff;
		if (!ok || v == 0xffffffff) break;
		if ((v & 0xfffffffc) == 0x70000000) { track = v & 3; hasmark = 1; at += 4; continue; }
		if (nrec == mrec) {
			rec = realloc(rec, (mrec = mrec ? 2 * mrec : 256) * sizeof *rec);
			if (!rec) { fputs("z8k-emu: no memory for a tape\n", stderr); exit(1); }
		}
		if (v && (le32(d->fd, at + 4 + len + (len & 1), &ok) != v || !ok)) {
			fprintf(stderr, "z8k-emu: the tape image is damaged at byte %ld\n", (long)at);
			break;
		}
		rec[nrec++] = (Rec){ at, len, track, v >> 31 };
		at += v ? 8 + len + (len & 1) : 4;
	}
	known.dev = st.st_dev; known.ino = st.st_ino; known.size = st.st_size; known.gen = d->u.gen;
}

static int find(Drive *d, int track, int pos)	/* record pos of the track, -1: none */
{
	int i;
	scan(d);
	for (i = 0; i < nrec; i++)
		if (rec[i].track == track && pos-- == 0) return i;
	return -1;
}

static long used(Drive *d, int track, int pos)	/* the bytes in front of record pos (a file mark counts as one) */
{
	long n = 0;
	int i;
	scan(d);
	for (i = 0; i < nrec && pos > 0; i++)
		if (rec[i].track == track) { n += rec[i].len ? rec[i].len : 1; pos--; }
	return n;
}

/* a record (n 0: a file mark) at the place of the head; what stood behind it on this track is gone */
static int put_rec(Drive *d, const uint8_t *buf, int n)
{
	int t = d->u.track, i = find(d, t, d->u.pos[t]), j, k;
	off_t at, tail, end;
	uint8_t *rest = NULL;
	struct stat st;
	if (fstat(d->fd, &st) < 0) return 0;
	for (end = 0, k = 0; k < nrec; k++) end = rec[k].at + (rec[k].len ? 8 + rec[k].len + (rec[k].len & 1) : 4);
	if (i >= 0) at = rec[i].at;
	else {		/* behind the last record of the track */
		for (j = nrec - 1; j >= 0 && rec[j].track != t; j--) ;
		if (j >= 0) at = rec[j].at + (rec[j].len ? 8 + rec[j].len + (rec[j].len & 1) : 4);
		else if (t == 0 && !hasmark) at = 0;
		else {		/* the first record of a track: its marker at the end */
			at = end;
			if (!put32(d->fd, at, 0x70000000u | t)) return 0;
			at += 4;
			end = at;
		}
	}
	for (j = 0; j < nrec && (rec[j].at < at || rec[j].track == t); j++) ;
	tail = j < nrec ? rec[j].at - 4 : end;		/* the marker of the next track */
	if (tail < at) tail = at;
	if (end > tail) {
		rest = malloc(end - tail);
		if (!rest || pread(d->fd, rest, end - tail, tail) != end - tail) { free(rest); return 0; }
	}
	k = put32(d->fd, at, n);
	at += 4;
	if (n) {
		k = k && pwrite(d->fd, buf, n, at) == n;
		at += n;
		if (n & 1) { k = k && pwrite(d->fd, "", 1, at) == 1; at++; }
		k = k && put32(d->fd, at, n);
		at += 4;
	}
	if (rest) { k = k && pwrite(d->fd, rest, end - tail, at) == end - tail; at += end - tail; free(rest); }
	k = k && ftruncate(d->fd, at) == 0;
	d->u.gen++;
	d->u.pos[t]++;
	return k;
}

/* ------------------------------------------------------------ the state */

static int is_mt(int e) { return devent[e].major == (devent[e].type == 'b' ? 9 : 3); }

static Drive *drive_get(int e)		/* the drive of the device, locked; NULL: no run directory, no such drive in the machine */
{
	static Drive d;
	char f[1200], n[32];
	const char *img;
	struct stat st;
	int m = devent[e].minor;
	memset(&d, 0, sizeof d);
	d.mt = is_mt(e);
	d.no = d.mt ? m >> 2 & 7 : m >> 3 & 3;
	snprintf(n, sizeof n, "tape.%s%d", d.mt ? "mt" : "ct", d.no);
	if (!run_file(n, f, sizeof f)) return NULL;
	img = run_tape(n + 5, &d.cap);
	if (!d.cap) d.cap = d.mt ? MT_SIZE : CT_SIZE;
	if ((d.sfd = open(f, O_RDWR | O_CREAT | O_CLOEXEC, 0644)) < 0) return NULL;
	while (flock(d.sfd, LOCK_EX) < 0 && errno == EINTR) ;
	if (pread(d.sfd, &d.u, sizeof d.u, 0) != sizeof d.u) memset(&d.u, 0, sizeof d.u);
	d.fd = -1;
	if (img) {
		d.fd = open(img, O_RDWR | O_CLOEXEC);
		if (d.fd < 0 && (d.fd = open(img, O_RDONLY | O_CLOEXEC)) >= 0) d.ro = 1;
	}
	if (d.fd < 0 || fstat(d.fd, &st) < 0) d.u.loaded = d.u.dev = d.u.ino = 0;
	else if (d.u.ino != st.st_ino || d.u.dev != st.st_dev) {	/* a tape put in: its start is not found yet */
		d.u.ino = st.st_ino;
		d.u.dev = st.st_dev;
		d.u.loaded = 0;
		memset(d.u.pos, 0, sizeof d.u.pos);
		d.u.track = 0;
	}
	return &d;
}

static void drive_put(Drive *d)
{
	if (pwrite(d->sfd, &d->u, sizeof d->u, 0) != sizeof d->u) perror("z8k-emu: the state of a tape");
	if (d->fd >= 0) close(d->fd);
	close(d->sfd);
}

/* ------------------------------------------------------------ ct: the controller */

enum { C_READ = 1, C_WRITE, C_REWIND, C_FBLK, C_BBLK, C_FFILE, C_BFILE, C_WFILE, C_LOAD, C_UNLOAD, C_SELECT, C_SETUP, C_ERASE, C_TRACK, C_THREADS };

/* the bits of the status of the drive (0xa) and of the operation (0) */
#define NOTAP 1
#define FMDET 2
#define INVAL 8
#define INAP 0x10
#define BPARM 0x40
#define BLKTAP 0x80
#define PROT 0x100
#define LBOT 0x200
#define LEOT 0x400

typedef struct { unsigned st, err; int done, cnt; } Hw;

static int ct_next(Drive *d)	/* the record under the head, over the tracks in mode 0; -1: blank tape */
{
	int i, t;
	for (;;) {
		if ((i = find(d, d->u.track, d->u.pos[d->u.track])) >= 0) return i;
		if (d->u.mode) return -1;
		for (t = d->u.track + 1; t < 4 && find(d, t, 0) < 0; t++) ;
		if (t == 4) return -1;
		d->u.track = t;
		d->u.pos[t] = 0;
	}
}

static int ct_prev(Drive *d)	/* one record back: its number, -1 at the start */
{
	while (d->u.pos[d->u.track] == 0) {
		int n = 0;
		if (d->u.mode || d->u.track == 0) return -1;
		d->u.track--;
		while (find(d, d->u.track, n) >= 0) n++;
		d->u.pos[d->u.track] = n;
	}
	return find(d, d->u.track, --d->u.pos[d->u.track]);
}

static int ct_room(Drive *d, int n)	/* there is room for n bytes, in mode 0 on the next track */
{
	Unit *u = &d->u;
	if (used(d, u->track, u->pos[u->track]) + n <= d->cap) return 1;
	if (u->mode || u->track == 3) return 0;
	u->pos[++u->track] = 0;
	return 1;
}

static Hw ct_hw(Drive *d, int cmd, int arg, uint8_t *buf, int n)
{
	Unit *u = &d->u;
	Hw h = { 0, 0, 0, 0 };
	int i, end = 0;
	if (cmd == C_SELECT || cmd == C_SETUP) ;
	else if (cmd == C_THREADS) u->mode = arg & 1;
	else if (d->fd < 0) h.err = NOTAP | INAP;
	else if (cmd == C_LOAD) {	/* 093a: a loaded tape does not move, INAP (0944): so nrct0 keeps its place */
		if (u->loaded) h.err = INAP;
		else { u->loaded = 1; u->track = 0; memset(u->pos, 0, sizeof u->pos); }
	} else if (!u->loaded) h.err = INAP;	/* 00d8 */
	else switch (cmd) {
	case C_UNLOAD:
		u->loaded = u->track = 0;
		memset(u->pos, 0, sizeof u->pos);
		break;
	case C_TRACK:
		u->track = arg & 3;
		u->pos[u->track] = 0;
		break;
	case C_REWIND:		/* 0755: at the start already: INAP */
		if (u->pos[u->track] == 0 && (u->mode || u->track == 0)) { h.err = INAP; break; }
		if (!u->mode) u->track = 0;
		u->pos[u->track] = 0;
		break;
	case C_FBLK: case C_FFILE:
		while (h.done < arg) {
			if ((i = ct_next(d)) < 0) { h.err = BLKTAP; h.st = 0x1000; break; }	/* 072c */
			u->pos[u->track]++;
			if (rec[i].len == 0) {
				if (cmd == C_FBLK) { h.err = FMDET; h.st = 0x1000; break; }	/* 0534: behind the mark */
				h.done++;
			} else if (cmd == C_FBLK) h.done++;
		}
		break;
	case C_BBLK: case C_BFILE:
		if (u->pos[u->track] == 0 && (u->mode || u->track == 0)) { h.err = INAP; break; }	/* 054e, 065e */
		if (arg && cmd == C_BFILE) ct_prev(d);	/* 068c: the first block it passes is not looked at (the mark in front of this file) */
		while (h.done < arg) {
			if ((i = ct_prev(d)) < 0) {
				if (cmd == C_BFILE) h.done++;	/* 06e5: the start of the tape counts as a file mark (restor lives by it) */
				if (h.done < arg) h.st = 0x1000;
				break;
			}
			if (rec[i].len == 0) {
				if (cmd == C_BBLK) { h.err = FMDET; h.st = 0x1000; end = 1; }	/* 05cf */
				else if (++h.done == arg) end = 1;
				if (end) { u->pos[u->track]++; break; }		/* 06ee: over it again */
			} else if (cmd == C_BBLK) h.done++;
		}
		break;
	case C_ERASE:
		if (d->ro) h.err = INAP;
		break;
	case C_WFILE:
		if (d->ro) h.err = INAP;
		else if (!ct_room(d, 1)) h.err = INAP | LEOT;
		else if (!put_rec(d, NULL, 0)) h.err = 4 | INAP;
		break;
	case C_WRITE:
		if (n <= 0 || n > 0x8000 || (n & 1)) h.err = BPARM;	/* 0c50 */
		else if (d->ro) h.err = INAP;
		else if (!ct_room(d, n)) h.err = INAP | LEOT;		/* 017f */
		else if (!put_rec(d, buf, n)) h.err = 4 | INAP;
		else h.cnt = n;
		break;
	case C_READ:
		if (n <= 0 || n > 0x8000 || (n & 1)) h.err = BPARM;
		else if ((i = ct_next(d)) < 0) { h.err = BLKTAP; h.st = 0x800; }	/* 031a */
		else {
			u->pos[u->track]++;
			if (rec[i].len == 0) h.err = FMDET | INAP;	/* 0179 */
			else if (rec[i].bad) h.st = 0x800;
			else {
				h.cnt = (int)rec[i].len < n ? (int)rec[i].len : n;
				if (pread(d->fd, buf, h.cnt, rec[i].at + 4) != h.cnt) { h.cnt = 0; h.st = 0x800; }
			}
		}
	}
	if (h.err & (NOTAP | 4 | INVAL | INAP | BPARM)) h.st |= 0x400;
	if (h.err & NOTAP) h.st |= 0x100;
	else if (d->fd >= 0) {
		if (d->ro) h.err |= PROT;
		if (!u->loaded || (u->pos[u->track] == 0 && (u->mode || u->track == 0))) h.err |= LBOT;
		h.err |= u->track << 14;
	}
	return h;
}

/* ------------------------------------------------------------ ct: the kernel (ct.c) */

#define OPEN 1
#define WOPEN 2
#define TRKSEL 4
#define WPROT 8
#define ATEND 0x10
#define ROPEN 0x20
#define WRITTEN 0x40

typedef struct {		/* struct buf */
	int error, resid, flags;	/* error: the command, then the error */
	int count, read, phys, special;
	uint32_t blkno;
	uint8_t *addr;
} Buf;
#define B_ERROR 1
#define B_DONE 2

static void ct_run(Drive *d, Buf *b)	/* ctstrategy, ctstart, ctint until iodone */
{
	Unit *u = &d->u;
	int cmd, arg;
	Hw h;
	if (u->err == 5) { b->flags |= B_ERROR; b->error = 5; return; }
	if (!b->special) {
		b->resid = 0;
		b->error = !b->phys ? 0 : b->read ? C_READ : C_WRITE;
	}
	for (;;) {
		/* ctstart */
		if (!!(u->flag & TRKSEL) != u->mode) ct_hw(d, C_THREADS, !!(u->flag & TRKSEL), NULL, 0);
		if (b->error == 0) {
			if (b->read && u->last && b->blkno >= u->last) {
				memset(b->addr, 0, b->count);
				b->resid = b->count;
				return;
			}
			if (b->blkno > u->blk) { b->error = C_FBLK; b->resid = b->blkno - u->blk; }
			else if (b->blkno < u->blk) { b->error = C_BBLK; b->resid = u->blk - b->blkno; }
			else { b->error = b->read ? C_READ : C_WRITE; b->resid = 0; }
		}
		cmd = b->error;
		arg = cmd >= C_FBLK && cmd <= C_BFILE ? ((unsigned)b->resid < 0xff ? b->resid : 0xff) : b->resid;
		h = ct_hw(d, cmd, arg, b->addr, b->count);
		/* ctint */
		if (cmd == C_READ || cmd == C_WRITE) b->resid = b->count;
		else if (cmd == C_SETUP || cmd == C_TRACK) b->resid = 0;
		b->error = 0;
		u->trk = h.err >> 14 & 3;
		if (h.st & 0x400) {
			if (h.err & NOTAP) u->err = 5;
			else if (h.err & FMDET) goto ok;
			else if (cmd == C_LOAD) goto fin;
			else if (h.err & LEOT) u->err = 6;
			else if (h.err & PROT) u->err = 4;
			else if (h.err & LBOT) {
				if (cmd == C_BFILE) goto ok;
				u->err = 6;
			} else u->err = 0;
			b->flags |= B_ERROR;
			goto fin;
		}
ok:
		if (h.err & PROT) u->flag |= WPROT;
		switch (cmd) {
		case C_READ:
			if ((h.st & 0x800) && !(h.err & BLKTAP)) {
				++u->blk;
				b->flags |= B_ERROR;
				u->err = 2;
				goto fin;
			}
			if (h.st & 0x800) { b->flags |= B_ERROR; u->err = 7; b->error = C_BBLK; b->resid = 1; continue; }
			b->resid -= h.cnt;
			++u->blk;
			goto fin;
		case C_WRITE:
			b->resid -= h.cnt;
			u->last = ++u->blk;
			u->flag |= WRITTEN;
			goto fin;
		case C_WFILE:
			u->flag |= WRITTEN;
			goto fin;
		case C_FFILE:
			u->file += h.done;
			u->blk = u->last = 0;
			if (h.err & BLKTAP) { b->flags |= B_ERROR; u->err = 7; b->error = C_BBLK; b->resid = 1; continue; }
			if (h.done && (b->resid -= h.done)) { b->error = C_FFILE; continue; }
			goto fin;
		case C_BFILE:
			u->file -= h.done;
			u->blk = u->last = 0;
			if (u->err == 6) goto fin;
			if (h.done && (b->resid -= h.done)) { b->error = C_BFILE; continue; }
			goto fin;
		case C_FBLK:
			u->blk += h.done;
			if (h.err & BLKTAP) { b->flags |= B_ERROR; u->err = 7; b->error = C_BBLK; b->resid = 1; continue; }
			if (h.err & FMDET) { u->flag |= ATEND; goto fin; }
			if (h.done && (b->resid -= h.done)) { b->error = C_FBLK; continue; }
			if (!b->special && !(b->flags & B_ERROR)) { b->error = b->read ? C_READ : C_WRITE; continue; }
			goto fin;
		case C_BBLK:
			u->blk -= h.done;
			if (h.done && (b->resid -= h.done)) { b->error = C_BBLK; continue; }
			if (u->err == 7 && h.done == 1) { b->error = C_FBLK; b->resid = 1; continue; }
			if (!b->special && !(b->flags & B_ERROR)) { b->error = b->read ? C_READ : C_WRITE; continue; }
			goto fin;
		case C_ERASE:
			if (--b->resid > 0) { b->error = C_ERASE; continue; }
			goto fin;
		case C_REWIND:
			u->blk = 0;
		}
fin:
		if (b->flags & B_ERROR) {
			b->error = u->err;
			if (u->err != 5) u->err = 0;
		}
		return;
	}
}

static void ct_command(Drive *d, int cmd, int count)
{
	Buf b = { cmd, count, 0, 0, 0, 0, 1, 0, NULL };
	if (d->u.err != 5) ct_run(d, &b);
}

static int ct_open(Drive *d, int m, int rd, int wr, int app)
{
	Unit *u = &d->u;
	if ((m & 7) > 4) { u_deverr = 1; return -ENXIO; }
	if (u->flag & OPEN) { u_deverr = 3; return -ENXIO; }
	u->flag |= OPEN | (wr ? WOPEN : 0) | (rd ? ROPEN : 0);
	ct_command(d, C_LOAD, 1);
	if (u->err == 5) { u_deverr = 5; goto bad; }
	if ((m & 7) != 4) {
		u->flag |= TRKSEL;
		if ((m & 7) != (int)u->trk) ct_command(d, C_TRACK, m & 7);
	}
	if ((wr || app) && (u->flag & WPROT)) {
		ct_command(d, C_UNLOAD, 1);
		u_deverr = 4;
		goto bad;
	}
	ct_command(d, C_SETUP, 15);
	if (app)
		while (!(u->flag & ATEND)) {
			uint32_t at = u->blk;
			ct_command(d, C_FBLK, 255);
			if (!(u->flag & ATEND) && u->blk == at) {	/* no file mark: the kernel tries for ever */
				fputs("z8k-emu: a tape without a file mark opened for appending: ZEUS hangs here\n", stderr);
				for (;;) pause();
			}
		}
	u->last = u->blk = 0;
	return 0;
bad:
	u->flag = u->err = 0;
	return -ENXIO;
}

static void ct_close(Drive *d, int m)
{
	Unit *u = &d->u;
	if ((u->flag & WOPEN) && (!(u->flag & ROPEN) || (u->flag & WRITTEN))) {
		ct_command(d, C_WFILE, 1);
		ct_command(d, C_ERASE, 20);
		ct_command(d, m & 0x80 ? C_BBLK : C_UNLOAD, 1);
	} else
		ct_command(d, m & 0x80 ? C_FFILE : C_UNLOAD, 1);
	if (!(m & 0x80)) u->file = 0;
	u->flag = u->err = 0;
}

static int ct_ioctl(Drive *d, unsigned cmd, unsigned arg)
{
	Unit *u = &d->u;
	unsigned save, r;
	switch (cmd - ('c' << 8)) {
	case 0: save = u->file; ct_command(d, C_FFILE, arg); r = u->file - save; break;
	case 1: save = u->file; ct_command(d, C_BFILE, arg); r = save - u->file; break;
	case 2: save = u->blk; ct_command(d, C_FBLK, arg); r = u->blk - save; break;
	case 3: save = u->blk; ct_command(d, C_BBLK, arg); r = save - u->blk; break;
	case 6: ct_command(d, C_REWIND, arg); r = u->blk; break;
	case 9:
		if (arg > u->blk) ct_command(d, C_FBLK, arg - u->blk);
		else if (arg < u->blk) ct_command(d, C_BBLK, u->blk - arg);
		r = u->blk;
		break;
	case 10: ct_command(d, C_WFILE, arg); r = u->blk; break;
	case 11: ct_command(d, C_ERASE, arg); r = u->blk; break;
	default: return -EINVAL;
	}
	if (u->err) { u_deverr = u->err; return -ENXIO; }
	return r & 0xffff;
}

/* ------------------------------------------------------------ mt: the controller, as the driver expects it */

enum { M_READ = 0, M_SFB = 1, M_SFF = 3, M_WRITE = 4, M_WEOF = 6, M_ERASE = 7, M_SBB = 9, M_SBF = 0xb, M_REWIND = 0x100, M_RESET = 0x200, M_BLOCK = 0xe000 };
#define MODES 0x60			/* SWAP, HIDENS: the speed and the density */

#define S_READY 0x400
#define S_WPROT 0x800
#define S_BOT 0x1000
#define S_EOT 0x2000
#define S_EOF 0x4000

/* m_flag (OPEN 1) */
#define MWRITTEN 2
#define BLKDEV 4
#define MWPROT 8
#define ATEOT 0x10
#define ATEOF 0x20
#define ATBOT 0x200
/* m_err */
#define E_FATAL 1
#define E_EOT 2
#define E_FMARK 4
#define E_RETRY 0x10
#define E_BACK 0x8000

static Hw mt_hw(Drive *d, int cmd, uint8_t *buf, int n)	/* st: the status, err: the id of the interrupt, cnt: the bytes moved */
{
	Unit *u = &d->u;
	Hw h = { S_READY, 0, 0, 0 };
	int i;
	if (d->fd < 0) { h.st = 0; return h; }
	u->track = 0;
	switch (cmd & ~MODES) {
	case M_READ:
		if ((i = find(d, 0, u->pos[0])) < 0 || rec[i].bad) { h.err = 0x4000; break; }	/* blank tape: a guess (E_FATAL) */
		u->pos[0]++;
		if (rec[i].len == 0) { h.st |= S_EOF; break; }
		h.cnt = (int)rec[i].len < n ? (int)rec[i].len : n;
		if (pread(d->fd, buf, h.cnt, rec[i].at + 4) != h.cnt) h.err = 0x4000;
		break;
	case M_WRITE:
		if (d->ro || !put_rec(d, buf, n)) h.err = 0x4000;
		else h.cnt = n;
		break;
	case M_WEOF:
		if (d->ro || !put_rec(d, NULL, 0)) h.err = 0x4000;
		else h.st |= S_EOF;
		break;
	case M_SFB: case M_SFF:
		do {
			if ((i = find(d, 0, u->pos[0])) < 0) {	/* blank tape: a guess, as for a read; SFF without S_EOF is an error of the driver itself */
				if ((cmd & ~MODES) == M_SFB) h.err = 0x4000;
				break;
			}
			u->pos[0]++;
			if (rec[i].len == 0) { h.st |= S_EOF; break; }
		} while ((cmd & ~MODES) == M_SFF);
		break;
	case M_SBB: case M_SBF:
		while (u->pos[0] > 0) {
			i = find(d, 0, --u->pos[0]);
			if (i >= 0 && rec[i].len == 0) { h.st |= S_EOF; break; }
			if ((cmd & ~MODES) == M_SBB) break;
		}
		break;
	case M_REWIND: case 0x80:
		u->pos[0] = 0;
	}
	if (u->pos[0] == 0) h.st |= S_BOT;
	if (used(d, 0, u->pos[0]) >= d->cap) h.st |= S_EOT;
	if (d->ro) h.st |= S_WPROT;
	return h;
}

/* ------------------------------------------------------------ mt: the kernel (mt.c) */

static void mt_run(Drive *d, Buf *b, int m)	/* mtstrategy, mtstart, mtint until iodone; b->blkno is B_REP of a special command */
{
	Unit *u = &d->u;
	int rep = b->special ? b->resid : 0, size = 0, dens = m & 0x80 ? 0x40 : 0, cmd, n, err;
	uint8_t *addr = b->addr;
	Hw h;
	if (!b->special) {
		b->resid = b->count;
		if (b->phys) {
			size = u->size;
			b->error = b->read ? M_READ : M_WRITE | dens;
		} else {
			b->error = M_BLOCK;
			u->flag |= BLKDEV;
		}
	}
	for (;;) {
		/* mtstart */
		err = (u->err & E_FATAL) || (b->flags & B_DONE);
		cmd = b->error & ~(b->error & M_BLOCK ? 0 : 0x20);
		if (!err && ((u->flag & ATEOT) || (u->err & E_EOT)))
			switch (cmd) {
			case M_READ: case M_SFB: case M_SFF: case M_WRITE: case 5: case M_ERASE: case 0x14: case M_WRITE | 0x40: case 0x54: err = 1; break;
			case M_SBF: case M_REWIND: u->err &= ~E_EOT;
			}
		else if (!err && (u->flag & ATEOF)) err = cmd == M_READ || cmd == M_SFB;
		else if (!err && (u->flag & ATBOT)) err = cmd == M_SBB || cmd == M_SBF;
		if (err) {
			if ((u->flag & ATEOT) || (u->err & E_EOT)) { b->error = 6; b->flags |= B_ERROR; }	/* ENXIO */
			else if (!(u->flag & ATEOF) && (u->err & E_FATAL) && !(b->flags & B_ERROR)) { b->error = 0; b->flags |= B_ERROR; }
			return;
		}
		if (b->error == M_BLOCK) {
			if ((b->read && u->last && b->blkno >= u->last) || (u->flag & ATEOF)) {
				memset(b->addr, 0, b->count);
				b->resid = b->count;
				b->error = 0;
				return;
			}
			if (b->blkno < u->blk) { rep = u->blk - b->blkno; b->error = M_SBB; }
			else if (u->blk < b->blkno) { rep = b->blkno - u->blk; b->error = M_SFB; }
			else { b->error = b->read ? M_READ : M_WRITE | dens; b->resid = b->count; }
		}
		cmd = b->error;
		n = size ? (b->resid < size ? b->resid : size) : b->count;
		h = mt_hw(d, cmd, addr, n);
		/* mtint */
		if (!(h.st & S_READY) || (h.err & 0x4100)) { u->err = E_FATAL; goto done; }
		if (h.st & S_WPROT) u->flag |= MWPROT;
		if (!(h.st & S_EOT)) u->flag &= ~ATEOT;
		if (h.st & S_BOT) { u->flag |= ATBOT; u->file = 0; } else u->flag &= ~ATBOT;
		if (!(h.st & S_EOF)) u->flag &= ~ATEOF;
		switch (cmd & ~0x20) {
		case M_READ:
			++u->blk;
			if (h.st & S_EOF) {
				u->blk--;
				u->flag |= ATEOF;
				u->err |= E_RETRY;
				rep = 1;
				b->error = M_SBF;
				continue;
			}
			if (h.st & S_EOT) { u->flag |= ATEOT; goto done; }
			if (size) {
				b->resid -= h.cnt;	/* (the kernel counts wrong when the request is no multiple of the size: not modelled) */
				if (b->resid < size) goto done;
				addr += size;
				continue;
			}
			b->resid = n - h.cnt;
			goto done;
		case M_WRITE: case M_WRITE | 0x40:
			++u->blk;
			u->flag |= MWRITTEN;
			if (h.st & S_EOT) {
				u->flag |= ATEOT;
				rep = size ? (b->count - b->resid) / size + 1 : 1;
				u->err |= E_EOT;
				b->error = M_SBB;
				continue;
			}
			if (size) {
				b->resid -= h.cnt;
				if (b->resid >= size) { addr += size; continue; }
			} else
				b->resid = n - h.cnt;
			u->last = u->blk;
			goto done;
		case M_SFB:
			++u->blk;
			--rep;
			if (h.st & S_EOT) { u->flag |= ATEOT; b->error = M_SBB; rep = 1; continue; }
			if (h.st & S_EOF) { u->blk--; u->flag |= ATEOF; u->err |= E_FMARK; rep = 1; b->error = M_SBF; continue; }
			if (rep) continue;
			if (b->special) goto done;
			b->error = b->read ? M_READ : M_WRITE | dens;
			continue;
		case M_SFF:
			u->last = u->blk = 0;
			if (h.st & S_EOT) u->flag |= ATEOT;
			if (!(h.st & S_EOF)) { u->err |= E_FATAL; goto done; }
			--rep;
			if (u->err & E_BACK) { b->error = M_SBB; u->err &= ~E_BACK; goto done; }
			++u->file;
			if (rep == 0) goto done;
			continue;
		case M_SBF:
			--rep;
			if (h.st & S_BOT) { u->flag |= ATBOT; u->file = 0; rep = 0; }
			if (u->err & E_RETRY) { b->error = 0; u->err &= ~E_RETRY; goto done; }
			if (u->err & E_FMARK) { b->error = M_SFB; u->err &= ~E_FMARK; goto done; }
			--u->file;
			if (rep) continue;
			u->last = u->blk = 0;
			goto done;
		case M_SBB:
			--u->blk;
			--rep;
			if (h.st & S_BOT) { rep = 0; u->flag |= ATBOT; u->blk = u->file = 0; goto done; }
			if (h.st & S_EOF) { u->flag |= ATEOF; u->blk = 0; u->err |= E_BACK; rep = 1; b->error = M_SFF; continue; }
			if (rep) continue;
			if (b->special) goto done;
			if (u->flag & BLKDEV) { b->error = b->read ? M_READ : M_WRITE; continue; }
			if (u->err & E_EOT) { b->flags |= B_ERROR; b->error = M_WEOF | dens; }
			continue;
		default:	/* WEOF, REWIND, RESET, ERASE, 0x17, 0x80 */
			goto done;
		}
done:
		u->err &= 8 | E_EOT | E_FATAL;
		b->flags |= B_DONE;
	}
}

static int mt_command(Drive *d, int m, int cmd, int count)
{
	Buf b = { cmd, count, 0, 0, 0, 0, 1, 0, NULL };
	mt_run(d, &b, m);
	if (cmd == M_REWIND) {
		if (d->fd < 0) { u_deverr = 3; return -EIO; }	/* the kernel looks six minutes for the start of the tape */
		d->u.flag |= ATBOT;
		d->u.file = 0;
	}
	return 0;
}

static int mt_close(Drive *d, int m)
{
	Unit *u = &d->u;
	int r = 0;
	if (u->flag & MWRITTEN) {
		mt_command(d, m, M_WEOF | (m & 0x80 ? 0x40 : 0), 0);
		mt_command(d, m, M_WEOF | (m & 0x80 ? 0x40 : 0), 0);
	}
	if (m & 0x40) r = mt_command(d, m, M_REWIND, 0);
	else if (u->flag & MWRITTEN) mt_command(d, m, M_SBF, 1);
	else mt_command(d, m, M_SFF, 1);
	u->blk = u->last = 0;
	u->flag = 0;
	return r;
}

static int mt_open(Drive *d, int m, int rd, int wr, int app)
{
	Unit *u = &d->u;
	int r;
	if (u->flag & OPEN) { u_deverr = 3; return -EBUSY; }
	u->flag |= OPEN;
	u->err = u->last = u->blk = u->size = 0;
	mt_command(d, m, M_RESET, 0);
	if (u->err & E_FATAL) goto eio;
	if (wr || app) {
		if (wr && !rd) u->flag |= MWRITTEN;
		if (u->flag & MWPROT) {
			u->flag &= ~MWRITTEN;	/* mtclose writes its marks; the drive refuses them */
			mt_close(d, m);
			u_deverr = 4;
			return -EACCES;
		}
		if (app) {
			mt_command(d, m, M_SFF, 1);
			if (u->err & E_FATAL) goto eio;
		}
	}
	return 0;
eio:
	u_deverr = 0;
	r = mt_close(d, m);
	return r ? r : -EIO;
}

static int mt_ioctl(Drive *d, int m, unsigned cmd, unsigned arg)
{
	Unit *u = &d->u;
	unsigned save, r = 0;
	switch (cmd - ('c' << 8)) {
	case 0: save = u->file; mt_command(d, m, M_SFF, arg); r = u->file - save; break;
	case 1: save = u->file; mt_command(d, m, M_SBF, arg); r = save - u->file; break;
	case 2: mt_command(d, m, M_SFB, arg); r = u->blk; break;
	case 3: save = u->blk; mt_command(d, m, M_SBB, arg); r = save - u->blk; break;
	case 4: mt_command(d, m, 0x17, 0); break;
	case 5: mt_command(d, m, M_WEOF | (m & 0x80 ? 0x40 : 0), 0); break;
	case 6: mt_command(d, m, M_REWIND, 0); break;
	case 7: mt_command(d, m, 0x80, arg); break;
	case 8: mt_command(d, m, M_RESET, 0); break;
	case 9:
		if (arg > u->blk) mt_command(d, m, M_SFB, arg - u->blk);
		else if (arg < u->blk) mt_command(d, m, M_SBB, u->blk - arg);
		r = u->blk;
		break;
	case 10: u->size = arg; return 0;
	case 11: u->err = 0; return 0;
	default: return -EINVAL;
	}
	if (u->err & E_FATAL) { u_deverr = 0; return -ENXIO; }
	return r & 0xffff;
}

/* ------------------------------------------------------------ the driver */

static struct { int used, mt, no, minor, lock; } mine[16];	/* the drives this process has open */

static int lock_file(int mt, int no)	/* tape.ct0.open */
{
	char n[32], f[1200];
	int fd, hi;
	snprintf(n, sizeof n, "tape.%s%d.open", mt ? "mt" : "ct", no);
	if (!run_file(n, f, sizeof f) || (fd = open(f, O_RDWR | O_CREAT, 0644)) < 0) return -1;
	hi = fcntl(fd, F_DUPFD_CLOEXEC, 500);
	close(fd);
	return hi;
}

/* nobody has the drive open (any more), but its state says so: the kernel's close */
static void last_close(Drive *d)
{
	int l;
	if (!d->u.open || (l = lock_file(d->mt, d->no)) < 0) return;
	if (flock(l, LOCK_EX | LOCK_NB) == 0) {
		int de = u_deverr;
		if (d->mt) mt_close(d, d->u.minor); else ct_close(d, d->u.minor);
		u_deverr = de;
		d->u.open = 0;
	}
	close(l);
}

static int minor_dev(int mt, int minor)	/* a device of these numbers */
{
	int e = dev_find('c', mt ? 3 : 1, minor);
	if (e < 0) e = dev_find('b', mt ? 9 : 1, minor);
	return e;
}

static void leave(int k)
{
	Drive *d;
	int e = minor_dev(mine[k].mt, mine[k].minor);
	mine[k].used = 0;
	close(mine[k].lock);
	if (e < 0 || !(d = drive_get(e))) return;
	last_close(d);
	drive_put(d);
}

static void tape_exit(void)
{
	int k;
	for (k = 0; k < 16; k++) if (mine[k].used) leave(k);
}

static int tape_open(int e, int mode)
{
	static int at;
	Drive *d = drive_get(e);
	int m = devent[e].minor, rd = (mode & 3) != 1, wr = (mode & 3) != 0, app = (mode & 010) != 0, r, fd, k;
	const char *img;
	char n[8];
	long cap;
	if (!d) return -ENXIO;
	last_close(d);
	for (k = 0; k < 16 && mine[k].used; k++) ;
	r = k == 16 ? -EMFILE : d->mt ? mt_open(d, m, rd, wr, app) : ct_open(d, m, rd, wr, app);
	if (r == 0) {
		snprintf(n, sizeof n, "%s%d", d->mt ? "mt" : "ct", d->no);
		img = run_tape(n, &cap);
		fd = open(img ? img : "/dev/null", O_RDONLY);	/* its offset is that of the open file */
		if (fd < 0) r = -errno;
		else {
			mine[k].used = 1;
			mine[k].mt = d->mt;
			mine[k].no = d->no;
			mine[k].minor = m;
			mine[k].lock = lock_file(d->mt, d->no);
			if (mine[k].lock >= 0) flock(mine[k].lock, LOCK_SH);
			d->u.open = 1;
			d->u.minor = m;
			if (!at) { atexit(tape_exit); at = 1; }
			r = fd;
		}
	}
	drive_put(d);
	return r;
}

static void tape_close(int e, int fd)
{
	int i, k, mt = is_mt(e), no = mt ? devent[e].minor >> 2 & 7 : devent[e].minor >> 3 & 3;
	for (i = 0; i < 256; i++)
		if (i != fd && devof[i] == e + 1) return;	/* a copy in this process */
	for (k = 0; k < 16; k++)
		if (mine[k].used && mine[k].mt == mt && mine[k].no == no) { leave(k); return; }
}

static int tape_ioctl(Z8K *c, int e, int fd, unsigned cmd, Ad p)
{
	Drive *d = drive_get(e);
	int r;
	(void)c; (void)fd;
	if (!d) return -ENXIO;
	r = d->mt ? mt_ioctl(d, devent[e].minor, cmd, p.off) : ct_ioctl(d, cmd, p.off);
	drive_put(d);
	return r;
}

static int one(Drive *d, int m, Buf *b)	/* a request: 0 or -errno */
{
	if (d->mt) mt_run(d, b, m); else ct_run(d, b);
	if (!(b->flags & B_ERROR)) return 0;
	u_deverr = b->error & 0xff;
	return -EIO;
}

static int tape_rw(int e, int fd, int wr, uint8_t *buf, int n)
{
	Drive *d;
	off_t off = lseek(fd, 0, SEEK_CUR);
	int r = 0, k, o, m = devent[e].minor, done = 0;
	uint8_t blk[512];
	if (n <= 0) return 0;
	if (!(d = drive_get(e))) return -ENXIO;
	if (devent[e].type == 'c') {	/* physio */
		Buf b = { 0, 0, 0, n, !wr, 1, 0, off >> 9, buf };
		if (!d->mt && !wr && (n & 1)) r = -EFAULT;	/* ctstrategy */
		else if ((r = one(d, m, &b)) == 0) done = n - b.resid;
	} else
		while (done < n && r == 0) {	/* readi, writei: block by block */
			o = off & 511;
			k = 512 - o < n - done ? 512 - o : n - done;
			if (!wr || k < 512) {
				Buf b = { 0, 0, 0, 512, 1, 0, 0, off >> 9, blk };
				if ((r = one(d, m, &b)) < 0) break;
				if (!wr && b.resid) break;
				if (!wr) memcpy(buf + done, blk + o, k);
			}
			if (wr) {
				Buf b = { 0, 0, 0, 512, 0, 0, 0, off >> 9, blk };
				memcpy(blk + o, buf + done, k);
				if ((r = one(d, m, &b)) < 0) break;
			}
			done += k;
			off += k;
		}
	drive_put(d);
	if (r < 0) return r;
	if (devent[e].type == 'c') off += done;
	if (lseek(fd, off, SEEK_SET) < 0) return -errno;
	return done;
}

const Driver drv_tape = { "tape", tape_open, tape_close, tape_ioctl, tape_rw };
