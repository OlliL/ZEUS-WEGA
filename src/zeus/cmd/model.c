char sccsid[] = "@[$]model.c	1.3  08/21/84 16:33:07 - Zilog Inc";

/*
 * model - which model of the System 8000 this is, by the switches of the CPU
 * board and the drive it is booted from
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */

char dev[10] = "/dev/";

struct {			/* syscon (sys4.c getsw) */
	unsigned c_switch;
	long	c_kernel;
	long	c_memory;
	int	c_flags;	/* the low byte: 0200 hpcpu */
	long	c_spare;
} con;

main()
{
	int sw, fd, type;

	syscon(&con);
	sw = (con.c_switch & 0300) >> 6;
	switch (sw) {
	case 2:
		strcat(dev, "rmd0");
		fd = open(dev, 0);
		type = ioctl(fd, 'd' << 8);
		if (type == 14 || type == 15) {
			printf("11\n");
			break;
		}
		if (type == 26) {
			printf("11P\n");
			break;
		}
		if (type == 41) {
			switch (con.c_flags >> 7 & 1) {
			case 0:
				printf("21P\n");
				break;
			case 1:
				printf("22\n");
				break;
			}
			break;
		}
		printf("cannot determine this type of 'md' drive\n");
		exit(1);
	case 3:
		strcat(dev, "zd0");
		printf("21\n");
		break;
	case 1:
		strcat(dev, "rsmd0");
		fd = open(dev, 0);
		type = ioctl(fd, 'd' << 8);
		if (type == 64) {
			printf("31\n");
			break;
		}
		if (type == 128) {
			switch (con.c_flags >> 7 & 1) {
			case 0:
				printf("31P\n");
				break;
			case 1:
				printf("32\n");
				break;
			}
			break;
		}
		printf("cannot determine this type of 'smd' drive\n");
		exit(1);
	default:
		printf("cannot determine boot device from cpu switch\n");
		exit(1);
	}
}
