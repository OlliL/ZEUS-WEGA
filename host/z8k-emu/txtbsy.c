/* txtbsy.c: a program whose text is shared cannot be written or removed while it runs (ETXTBSY of the kernel: fio.c access, sys4.c unlink).
   Only in z8k-emu-native (-DTXTBSY, make z8k-emu-native), the emulator of host/tools/nativebuild.sh: z8k-emu itself stays byte for byte what
   it was, the store of the corpora has its checksum in every key.
   A process holds a shared lock (flock) on the file it runs; a forked child has it too, until its own exec or its end. Shared text: 0xE611 and
   0xE711 (separate I and D) and 0xE607; for 0xE707 the kernel takes the text for data (sys1.c). Not modelled: an exec of a file that
   another process has open (ETXTBSY too). */
#include <sys/file.h>
#include "wega.h"

static int textfd = -1;

void txt_exec(const char *hp, const Exec *x)
{
	int fd, i, code = 0;
	if (textfd >= 0) close(textfd);
	textfd = -1;
	if (x->magic == 0xE707) return;
	for (i = 0; i < x->nseg; i++) code |= x->sg[i].code;
	if (!code || (fd = open(hp, O_RDONLY | O_CLOEXEC)) < 0) return;
	textfd = fcntl(fd, F_DUPFD_CLOEXEC, 600);	/* out of the way of the guest's numbers */
	close(fd);
	if (textfd >= 0) while (flock(textfd, LOCK_SH) < 0 && errno == EINTR) ;
}

int txt_busy(const char *hp)
{
	struct stat st;
	int fd, r;
	if (stat(hp, &st) < 0 || !S_ISREG(st.st_mode) || (fd = open(hp, O_RDONLY | O_CLOEXEC)) < 0) return 0;
	r = flock(fd, LOCK_EX | LOCK_NB) < 0 && errno == EWOULDBLOCK;
	close(fd);
	return r;
}
