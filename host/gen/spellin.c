/* spellin (host only): the spellin of spell (../../src/common/cmd/spell/spellin.c) built for the host; port rules:
   ../HANDOFF_wega_disasm.md. spell.h: the long of WEGA as int32_t, the table big-endian */
static char sccsid[] __attribute__((unused)) = "@[$]spellin.c\t1.1  07/23/82 22:12:58 - 87wega3.2";
#include "spell.h"
/* add entries to hash table for use by spell
   preexisting hash table is first argument
   words to be added are standard input
   if no hash table is given, create one from scratch
*/

int main(int argc, char **argv)
{
	register int i, j;
	int32_t h;	/* host: a long of WEGA */
	register int32_t *lp;
	char word[NW];
	register char *wp;

	if(!prime(argc,argv)) {
		fprintf(stderr, "spellin: cannot initialize hash table\n");
		exit(1);
	}
	while (fgets(word, sizeof(word), stdin)) {
		for (i=0; i<NP; i++) {
			for (wp = word, h = 0, lp = pow2[i];
				 (j = *wp) != '\0'; ++wp, ++lp)
				h += j * *lp;
			h %= p[i];
			set(h);
		}
	}
#ifdef gcos
	freopen((char *)NULL, "wi", stdout);
#endif
	if (wrtab(stdout) != TABSIZE) {	/* host: big-endian */
		fprintf(stderr, "spellin: trouble writing hash table\n");
		exit(1);
	}
	return(0);
}
