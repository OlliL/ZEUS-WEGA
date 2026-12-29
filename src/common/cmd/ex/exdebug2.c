/*
 * Not compiled: texts of debugging code that is no longer in the program (vclreol of ex_vput.c, a trace file). xstr adds the texts of a module to the
 * end of the file strings and never takes one out; ZEUS 3.21 built ex with a strings file that still held these. The rule texts of the
 * Makefile reads them last.
 */
vclreol()
{
	printf("Internal error: vclreol");
	printf("1:destline %d destcol %d WCOLS %d\n");
	printf("2:destline %d destcol %d WCOLS %d\n");
	printf("3:destline %d destcol %d WCOLS %d WECHO %d\n\n");
	printf("1:destline %d destcol %d WCOLS %d  ");
	printf("2:destline %d destcol %d WCOLS %d  ");
	fopen("trace");
}
