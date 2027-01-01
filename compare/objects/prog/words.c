/* words.c: texts of every length and kind, for strings */
char *w[] = { "a", "ab", "abc", "abcd", "abcde", "a longer text with blanks", "tab\there", "two\nlines", "end\0hidden behind", "%d: percent", "back\\slash \"quotes\"", "\1\2control\3characters\4", "high\200bit\377set", 0 };
char pad[] = "initialised array"; static char *own = "used by a static pointer"; int num = 0x4142; long many[4] = { 0x61626364, 0x65666768, 0, 0x7a7a7a7a };
main() { register char **p; for (p = w; *p; p++) puts(*p); puts(own); return 0; }
