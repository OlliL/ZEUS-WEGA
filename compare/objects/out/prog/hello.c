/* hello.c: every part of the library once */
int nums[] = { 5, 3, -7, 12, 0 };
cmp(a, b) int *a, *b; { return *a - *b; }
main(argc, argv) int argc; char **argv; {
	register int i; char b[20]; char *getenv();
	qsort((char *)nums, 5, sizeof(int), cmp);
	for (i = 0; i < 5; i++) printf("%d%c", nums[i], i < 4 ? ' ' : '\n');
	strcpy(b, "ab"); strcat(b, "cd"); puts(b); puts(getenv("HOME")); printf("%d %x %o %u %d %d %d\n", argc, 255, 8, 30000, 6, 7, 8);
	printf("%s=%d %ld\n", "str", 7, -123456L); printf("%d %s %d\n", 1, "two", 3); printf("%ld %lx\n", 100000L, 0x12345678L);
	for (i = 1; i < argc; i++) puts(argv[i]);
	return strlen(b);
}
