/* @[$]file.h	4.2  06/11/84 12:30:55 - Zilog Inc */

/*
 * One file structure is allocated for each open/creat/pipe call. Main use is to
 * hold the read/write pointer associated with each open file.
 */

struct	file
{
	char		f_flag;
	cnt_t		f_count;	/* reference count 		*/
	struct inode 	*f_inode;	/* pointer to inode structure 	*/
	union 
	{
		off_t	f_off;		/* read/write character pointer */
#ifdef INET
		struct socket *f_so;	/* the socket, f_inode is 0	*/
		char	*f_dat;
#endif
	} f_un;
	unsigned 	f_smcnt;	/* semaphore count used by 	*/
					/* sequenced reads & writes	*/
#ifdef INET
	char		f_type;		/* 0: a file with an inode	*/
#endif
};

# define f_offset	f_un.f_off
#ifdef INET
# define f_socket	f_un.f_so
# define f_data		f_un.f_dat
# define DTYPE_SOCKET	2		/* f_type: a socket		*/
#endif

extern struct file 	file[];		/* The file table itself 	*/

/* 
 * flags
 */
# define FOPEN		(-1)
# define FREAD		00001
# define FWRITE		00002
# define FNDELAY	00004
# define FAPPEND	00010
#ifdef INET
# define FNBIO		00020		/* FIONBIO: EWOULDBLOCK		*/
#endif
# define FMASK		00377

/* 
 * open only modes
 */
# define FCREAT		00400
# define FTRUNC		01000
# define FEXCL		02000
/************************** temporary *************************/
# define FPIPE		00004
