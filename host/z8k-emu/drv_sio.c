/* drv_sio.c - sio, the terminals (src/wega/uts/dev/siok.c, tty.c), and sy, /dev/tty (sys.c): the lines with a peer (line.c) and the console (minor 1):
 * with "console" and "console keep" the minimal terminal (its tty ioctls keep the settings, it does not act on them), with "console tty"
 * the one of tty.c. */
#include "wega.h"

static const char *con_statefile(void);
static void con_load(void);
static void con_save(void);

/* the tty ioctls of the console: the settings are kept (the minimal terminal does not act on them yet) */
static uint8_t con_sgtty[6] = { 13, 13, '#', '@', 0, 010 | 020 };	/* B9600, erase #, kill @, ECHO|CRMOD */
static uint8_t con_tchars[6] = { 0177, 034, 021, 023, 004, 0377 };
static uint8_t con_termio[18] = { 0x05, 0x26, 0x00, 0x05, 0x00, 0xbd, 0x00, 0x3b, 0, 0177, 034, '#', '@', 004, 0, 0, 0, 0 };

/* "console keep" of the machine: the settings of the console live in its file console (sgtty, tchars, termio: 30 bytes), read before every
   get and written after every set, so that every process of the run (a fork is a host fork) and every later run with the
   same FILE sees what one of them set; without FILE (or before the first set) the settings are the model's above */
static const char *con_statefile(void)
{
	static int done;
	static char f[1100];
	static int on;
	if (!done) { done = 1; on = run_console_keep() && run_file("console", f, sizeof f); }	/* "console keep" */
	return on ? f : NULL;
}

static void con_load(void)
{
	const char *f = con_statefile();
	uint8_t b[30];
	FILE *fp;
	if (!f || !(fp = fopen(f, "rb"))) return;
	if (fread(b, 1, 30, fp) == 30) {
		memcpy(con_sgtty, b, 6);
		memcpy(con_tchars, b + 6, 6);
		memcpy(con_termio, b + 12, 18);
	}
	fclose(fp);
}

static void con_save(void)
{
	const char *f = con_statefile();
	char tmp[1100];
	FILE *fp;
	if (!f) return;
	snprintf(tmp, sizeof tmp, "%s.%d", f, (int)getpid());	/* written whole and renamed: a reader never sees half of it */
	if (!(fp = fopen(tmp, "wb"))) return;
	fwrite(con_sgtty, 1, 6, fp);
	fwrite(con_tchars, 1, 6, fp);
	fwrite(con_termio, 1, 18, fp);
	fclose(fp);
	rename(tmp, f);
}

static int sio_ioctl(Z8K *c, int e, int fd, unsigned cmd, Ad p)
{
	if (line_of(fd) >= 0) return tty_ioctl(c, line_of(fd), cmd, p);
	if (strcmp(devent[e].model, "console"))	/* the console, and /dev/tty as it */
		return -ENOTTY;
	if (run_tty())
		return tty_ioctl(c, -1, cmd, p);
	con_load();
	switch (cmd) {
	case ('t' << 8) | 8: gwrite(c, p, con_sgtty, 6); return 0;			/* TIOCGETP */
	case ('t' << 8) | 9: case ('t' << 8) | 10: gread(c, p, con_sgtty, 6); con_save(); return 0;	/* TIOCSETP, TIOCSETN */
	case ('t' << 8) | 18: gwrite(c, p, con_tchars, 6); return 0;			/* TIOCGETC */
	case ('t' << 8) | 17: gread(c, p, con_tchars, 6); con_save(); return 0;	/* TIOCSETC */
	case ('t' << 8) | 16: case ('t' << 8) | 2: return 0;				/* TIOCFLUSH, TIOCHPCL */
	case ('T' << 8) | 1: gwrite(c, p, con_termio, 18); return 0;			/* TCGETA */
	case ('T' << 8) | 2: case ('T' << 8) | 3: case ('T' << 8) | 4: gread(c, p, con_termio, 18); con_save(); return 0;	/* TCSETA, TCSETAW, TCSETAF */
	case ('T' << 8) | 5: case ('T' << 8) | 6: case ('T' << 8) | 7: return 0;	/* TCSBRK, TCXONC, TCFLSH */
	}
	return -EINVAL;
}

static int sio_open(int e, int mode)	/* a line with a peer (line.c), or the backend */
{
	if (strncmp(devent[e].model, "line:", 5)) return backend_open(e, mode);
	return line_open(devent[e].minor, devent[e].model + 5, mode);
}

static int sy_open(int e, int mode)	/* the controlling terminal: a line, or the console */
{
	int l = line_ctty();
	if (l < 0) return backend_open(e, mode);
	return line_open(l, "none", mode);	/* it is open, or its last close was a hang up */
}

static void sio_close(int e, int fd)
{
	if (line_of(fd) >= 0) line_close(fd);
	else backend_close(e, fd);
}

static int sio_rw(int e, int fd, int wr, uint8_t *buf, int n)
{
	int l = line_of(fd), fl;
	(void)e;
	if (l < 0) return -2;	/* the console: sys.c */
	fl = fcntl(fd, F_GETFL);
	if ((fl & O_ACCMODE) == (wr ? O_RDONLY : O_WRONLY)) return -EBADF;
	return wr ? tty_write(l, buf, n) : tty_read(l, buf, n, fl & O_NONBLOCK);
}

const Driver drv_sio = { "sio", sio_open, sio_close, sio_ioctl, sio_rw };
const Driver drv_sy = { "sy", sy_open, sio_close, sio_ioctl, sio_rw };
