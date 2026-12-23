/* ustat (utssys, sc 57): the device of a file is mounted; another one is not (EINVAL) */
#include <sys/types.h>
#include <sys/stat.h>
#include <ustat.h>
struct ustat u;
struct stat st;
extern int errno;

main()
{
	stat("/", &st);
	printf("%d\n", ustat(st.st_dev, &u));
	printf("%ld %u [%.6s] [%.6s]\n", u.f_tfree, u.f_tinode, u.f_fname, u.f_fpack);
	printf("%d", ustat(0x7f7f, &u));
	printf(" %d\n", errno);
	exit(0);
}
