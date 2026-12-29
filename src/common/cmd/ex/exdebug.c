/*
 * Not compiled: texts of debugging code that is no longer in the program (dosub of ex_re.c). xstr adds the texts of a module to the
 * end of the file strings and never takes one out; ZEUS 3.21 built ex with a strings file that still held these. The rule texts of the
 * Makefile reads them between its two runs over the sources.
 */
dosub()
{
	printf("\n\nIN dosub\n");
	printf("linebuf == %s\n");
	printf("genbuf == %s\n");
	printf("rhsbuf == %s\n");
	printf("after copy genbuf == %s\n");
	printf("later genbuf == %s\n");
	printf("at end linebuf == %s\n");
	printf("one linebuf == %s\n");
	printf("two linebuf == %s\n");
	printf("three linebuf == %s\n");
	printf("four linebuf == %s\n");
	printf("loc1 %ld, loc2 %ld, linbuf %ld\n");
	printf("three loc2 == %s\n");
	printf("\n\nlinebuf == %ld, loc2\n");
	printf(" loc2 == %ld\n");
	printf("\n\nlinebuf == %ld, loc2 == %ld\n");
}
