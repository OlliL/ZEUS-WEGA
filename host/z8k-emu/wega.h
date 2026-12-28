/*
 * wega.h - what the files of the WEGA side of z8k-emu share (increment 162 step 0a: wega.c split by subject).
 *
 * wega.c - s.out loader and WEGA system call emulation on top of z8k.c.
 *
 * Usage: z8k-emu [-r ROOT] [-t|-T] [-v] [-e NAME=VALUE] PROGRAM [ARG...]
 *
 * PROGRAM is a WEGA s.out executable (E707/E711 non-segmented, E607/E611
 * segmented).  Absolute path names used by the guest are looked up below
 * ROOT (the directory holding the original WEGA tree: bin, lib, usr, ...).
 * Everything else (processes, pipes, descriptors) maps 1:1 onto Linux.
 *
 * System call ABI (see KNOWLEDGE.md): `sc #n`, arguments in r0, r1, ...
 * (a 32-bit value takes two registers, a segmented pointer is a register pair),
 * result in r4/r5, carry set on error with the error number in r4.
 */
#ifndef WEGA_H
#define WEGA_H

#define _GNU_SOURCE
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <fcntl.h>
#include <signal.h>
#include <poll.h>
#include <sys/resource.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/times.h>
#include <sys/wait.h>
#include <sys/file.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <utime.h>
#include <sys/time.h>
#include "z8k.h"
#include "host.h"

typedef struct { uint8_t seg; uint16_t off; } Ad;

typedef struct { Z8K *c; int i; } Args;
typedef struct {
	int magic, segmented, sep, flags, nseg, overlay;
	uint32_t entry, bss;
	struct { int no, coff, doff, boff, code, data, bssz, atr; } sg[128];
	uint8_t *file; long size;
	long textoff;
} Exec;
typedef struct Dir {
	int fd;
	struct timespec mt[2], at;	/* the directory and the one of the tree below it when they were read, and when */
	char path[1200];
	uint8_t *buf;
	long len, pos;
	struct Dir *next;
} Dir;
typedef struct { int ent; char g[1024]; char h[1200]; } Mnt;
typedef struct { char name[64]; int ent; } DevName;
typedef struct { char type; unsigned mode, uid, gid, major, minor, ino, nlink; char model[1200]; int excl, needcon, opens, modem; } DevEnt;

#define SG_CODE 1
#define SG_DATA 2
#define SG_BSS 4
#define SG_STACK 8
/*
 * The guest sees a process id as a 16-bit int: the host pid itself would be cut to 16 bits, so a host pid that is a multiple
 * of 65536 became 0 (the parent of a fork took itself for the child: cc ran popt in place of the rest of the chain) and one
 * above 32767 negative (fork() < 0). gpid maps a host pid to 1..GPIDMAX, the same in every emulator process (getpid, the
 * result of fork and wait); pids up to GPIDMAX stay as they are. kill maps back through the processes this one knows.
 * GPIDMAX is the last number the WEGA kernel gives (newproc, src/common/uts/sys/slp.c: mpid goes back to 0 at 30000); /bin/kill
 * takes no number above 32000 ("usage"), so a guest number of 32001..32767 made `kill -16 $$` of the signal test fail.
 */
#define GPIDMAX	29999
#define NKIDS 64
#define NDEV 160
#define UM_RETRY(on, bits, expr) ({ long _r = (expr); \
	if (_r < 0 && errno == EACCES) { struct stat _s; \
		if (stat(on, &_s) == 0 && chmod(on, (_s.st_mode | (bits)) & 07777) == 0) { \
			_r = (expr); int _e = errno; chmod(on, _s.st_mode & 07777); errno = _e; } } _r; })

extern char **envv;
extern int nenv;
extern uint8_t  segused[128];
extern uint32_t segsz[128];
extern uint32_t segcode[128];
extern int mainseg;
extern unsigned brkend;
extern const char *root;
extern char rootlogf[1100];
extern char writelogf[1100];
extern Dir *dirs;
extern char gcwd[1100];
extern Mnt mnts[16];
extern int nmnt;
extern char mntf[1100];
extern uint32_t sig_kernel[32];
#define NSIGW 27	/* the signals of the kernel with the network; 1 to 19 those of ZEUS and WEGA */
extern volatile sig_atomic_t sig_pend[NSIGW], sig_any;
/* net.c */
extern int net_on;
int net_call(Z8K *c, unsigned n);
int net_errno(int fd, int e);
void net_dup(int from, int to);
void net_close(int fd);
int net_open(const char *g);
int net_stat(const char *g, int fd, struct stat *st);
int net_ttyioctl(Z8K *c, int fd, unsigned cmd, Ad p);
int sig_action(int w, int set, uint32_t h, uint32_t mask, uint32_t *oh, uint32_t *om);
uint32_t sig_procmask(int how, uint32_t m);
void sig_suspend(uint32_t m);
extern int my_g, fork_k;
extern pid_t kids[NKIDS];
extern DevEnt devent[NDEV];
extern DevName devname[NDEV];
extern int ndevent, ndevname, devtab_on;
extern int devof[256];
extern int stdcon[3];
extern int um_on, um_ruid, um_euid, um_rgid, um_egid, um_fuid, um_fgid;

void gread(Z8K *c, Ad a, void *dst, size_t n);
void gwrite(Z8K *c, Ad a, const void *src, size_t n);
uint16_t gw(Z8K *c, Ad a);
void gputw(Z8K *c, Ad a, uint16_t v);
void gputl(Z8K *c, Ad a, uint32_t v);
int gstr(Z8K *c, Ad a, char *buf, size_t max);
uint16_t a_int(Args *a);
Ad a_ptr(Args *a);
int sc_ok(Z8K *c, uint32_t v);
int sc_ok2(Z8K *c, uint16_t a, uint16_t b);
int sc_err(Z8K *c, int e);
void tmplog(const char *fmt, ...);
int sys_call(Z8K *c, unsigned n);
uint32_t be32(const uint8_t *p);
int exec_open(const char *host, Exec *x);
void exec_map(Z8K *c, Exec *x, char **argv, char **envp);
/* limit.c */
extern char limit_prog[64];
void limit_open(Z8K *c);
void limit_set(Z8K *c, unsigned seg, uint32_t size);
void limit_exec(Z8K *c, const Exec *x, int stkseg, unsigned nargc);
int limit_brk(Z8K *c, unsigned end);
int limit_grow(Z8K *c, unsigned sp);
void limit_trap(Z8K *c);
void limit_note(Z8K *c, unsigned n);
int do_exec(Z8K *c, Ad path, Ad argvp, int haveenv, Ad envp);
void txt_exec(const char *hp, const Exec *x);	/* txtbsy.c: only with -DTXTBSY */
const char *txt_name(const char *g, char *buf, size_t n);
int txt_busy(const char *hp);
const char *guesttmp(void);
const char *realroot(void);
const char *realtmp(void);
void layer_whiteout(const char *hp);
#define LAYER_NEW 0	/* layer_cow: a new name (mkdir, mknod, the new name of link) */
#define LAYER_MOD 1	/* layer_cow: a name that is changed (open for writing, creat, chmod, utime): the tree's file is copied first */
const char *layer_cow(const char *hp, char *buf, size_t n, int kind);
int layer_remove(const char *hp);
int layer_isroot(const char *hp);
void gcwd_normalize(char *out, size_t n, const char *abs);
const char *hostpath(const char *g, char *buf, size_t n);
int istmp(const char *gp);
Dir *dirof(int fd);
long dirlen(const char *path);
void dirload(int fd, const char *path);
void rootfix(const char *hp, struct stat *st);
void put_stat(Z8K *c, Ad a, const struct stat *st, const char *hp);
void mnt_load(void);
void mnt_save(void);
const char *mnt_path(const char *g, char *buf, size_t n);
int sig_host(int w);
void sig_disp(int w, uint32_t h);
void sig_start(void);
void sig_exec(void);
int wstat(int st);
void sig_deliver(Z8K *c);
int sig_trap(Z8K *c, int w);
const char *piddir(void);
int pid_child(int parent, int k);
void pid_set(pid_t host, int g);
void pidlog(const char *fmt, ...);
int gpid(pid_t pid);
void kidadd(pid_t pid);
void kiddel(pid_t pid);
pid_t hostpid(int g);
void pid_setgroup(int old, int g);
int pid_group(int g, int sig);
int devtab_active(void);
int console_on(void);
int console_ent(void);
int devfd(int fd);
int dev_fstat(int fd, struct stat *st);
int conhost(int fd, int wr);
int con_fd(int wr);
void con_start(void);
int con_is(int fd);
void dev_dup(int from, int to);
void dev_setcon(int fd);
int dev_of_path(const char *gp);
void devclose(int fd);
int open_acc(int i);
int devioctl(Z8K *c, int fd, unsigned cmd, Ad p);
void backend_dup(int from, int to);
const char *fdpath(int fd, char *buf, size_t n);
ssize_t host_exe(pid_t pid, char *buf, size_t n);
int host_mknod(const char *path, mode_t mode, dev_t dev);
void host_stream_end(int fd);
void host_check_case(const char *dir, const char *what);
int owners_find(const struct stat *st, int *uid, int *gid);
void um_start(void);
void um_setown(const struct stat *st, int u, int g);
void um_exec(const char *hp);
int um_call(Z8K *c, unsigned n);

/* run.c: the machine of the run (Z8K_MACHINE) */
const char *run_file(const char *name, char *buf, size_t n);
int run_user(int *uid, int *gid);
int run_time(long *secs);
int run_console(void);
int run_console_keep(void);
int run_tty(void);
int run_segment0(void);

/* reclock.c: lkdata, unlk */
int lk_call(Z8K *c, unsigned n, uint32_t *at);
int lk_wait(int fd, int wr, int n);
int lk_wait_path(const char *hp);
void lk_fork(void);
void lk_close(void);
int um_writable(const char *hp);
int um_execok(const char *hp);

/* fault.c: space, bad */
int run_space(int i, const char **dir, long *blocks, long *inodes);
int run_bad(int i, const char **file, long *block, int *wr);
int run_board(int i);
int run_fail(int i, const char **prog, int *call, int *nth, int *err);
void fault_start(void);
void fault_exec(const char *prog);
int fault_call(unsigned n);
int fault_rw(int fd, int wr, int n, int *err);
int fault_new(const char *hp);
int fault_space(void);

/* tty.c: the console with its line discipline ("console tty") */
int tty_read(int l, uint8_t *buf, int n, int ndelay);	/* l: a line, -1 the console */
int tty_write(int l, const uint8_t *buf, int n);
int tty_ioctl(Z8K *c, int l, unsigned cmd, Ad p);
void tty_lock(int l);
void tty_unlock(void);
void tty_first(void);
void tty_printer(void);
void tty_carrier(int there);
int tty_opened(int pgrp);
void tty_release(void);
int tty_gone(int l);
int tty_dropped(int l);
void tty_watch(int ms);
unsigned pace_alarm(unsigned n);
void pace_pause(void);
void dirclose(int fd);

int kernel_zeus(void);			/* tty.c: the root is that of ZEUS 3.21 */
int kernel_321(void);			/* tty.c: the kernel of 3.21, of ZEUS or of WEGA (one source of sys, increment 262) */
/* trace.c: ptrace */
extern int tr_on;
void tr_fork(Z8K *c, int when, pid_t pid, int *sv);
int tr_signal(Z8K *c);
void tr_exec(void);
pid_t tr_wait(int *st);
int tr_call(Z8K *c, unsigned n);

/* dirlink.c: the names of a directory */
int dir_link(const char *h1, const char *h2);
int dir_unlink(const char *hp);
int dir_names(const char *hp);

/* drv_lp.c */
void lp_fork(int when, int *sync);

/* line.c: the serial lines with a peer */
void line_start(const char *argv0);
int line_open(int l, const char *cmd, int mode);
int line_of(int fd);
int line_fd(int l, int wr);
int line_ctty(void);
void line_newpgrp(void);
void line_dup(int from, int to);
void line_close(int fd);
void line_exit(void);
void line_drop(int l);
int line_key(int l, int ms, uint8_t *ch);
void line_send(int l, const uint8_t *b, int n);
uint32_t line_modem(void);
void run_alive_peer(void);

int run_pids(void);
int run_pace(int alarms);
void run_alive(void);
int run_mount(int i, const char **dev, const char **dir);
const char *run_memory(void);
unsigned mnt_dev(const char *hp);
int mnt_isdev(unsigned dev);
int mnt_root(const char *hp);
int dev_named(const char *name);
void run_alive_pid(void);
int run_active(void);
extern Z8K *ktab_cpu;
void ktab_start(const char *path, char *const *argv);
void ktab_fork(void);
void ktab_exec(const char *path, char *const *argv);
void ktab_wait(int waiting);
void ktab_sync(void);
/* the counters of the kernel (sysinfo.h), in the order of the structure as longs */
enum { KI_USER = 1, KI_LREAD = 8, KI_LWRITE = 9, KI_SYSCALL = 16, KI_IGET = 17, KI_NAMEI = 18, KI_DIRBLK = 19, KI_READCH = 20, KI_WRITECH = 21, KI_N = 28 };
void ktab_count(int what, long n);
void ktab_exit(void);
void ktab_pgrp(int g);
int ktab_getpgrp(void);

/* kcall.c: stime, setpgrp, profil, sprofil, acct, chroot, mdmctl */
int kcall(Z8K *c, unsigned n);
long guest_time(void);
void kc_exec(const char *path);
void kc_fork(void);
int kc_pgrp(void);
void kc_count(int n);
void kc_exit(int st);
void kc_prof_reset(Z8K *c);
int kc_chrooted(void);
const char *kc_path(const char *g, char *out, size_t n, int *host);
int ktab_view(off_t *p0, int *size, int *count, uint8_t *hide, int max);
int run_device(int i, const char **name, const char **back);
extern const char devtab_wega[], devtab_zeus[];
const char *run_tape(const char *drive, long *size);	/* the image in the drive ct0, mt0 (the line tape), NULL */
extern int u_deverr;			/* drv_tape.c: u.u_deverr, r5 of a failed call */

#include "dev.h"

#endif
