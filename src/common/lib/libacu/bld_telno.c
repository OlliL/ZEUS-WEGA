#include <ctype.h>

extern char	SC[], EC[], md_addr[], do_num[];
extern char	TA, PA, LD;

static int	lens[] = { 8, 11, 12 };

bld_telno(telno, out)
char	*telno, *out;
{
	int	n;

	if ((n = strlen(SC)) > 0) {
		strcpy(out, SC);
		out += n;
	}
	if ((n = strlen(md_addr)) > 0) {
		strcpy(out, md_addr);
		out += n;
	}
	if (len_check(telno) && *telno == *do_num) {
		*out++ = *telno++;
		*out++ = TA;
	}
	while (*telno) {
		switch (*telno) {
		case '-':
			break;
		case 'P':
			*out++ = PA;
			break;
		case 'T':
			*out++ = TA;
			break;
		default:
			*out++ = *telno;
			break;
		}
		telno++;
	}
	*out++ = LD;
	if ((n = strlen(EC)) > 0)
		strcpy(out, EC);
	else
		*out = '\0';
}

len_check(s)
char	*s;
{
	int	n;
	int	i;

	n = 0;
	while (*s) {
		if (isdigit(*s))
			n++;
		s++;
	}
	for (i = 0; i < 3; i++)
		if (n == lens[i])
			return(1);
	return(0);
}
