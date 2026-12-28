int tab[4] = { 1, 2, 3, 258 }; long lo = 100000L; double dd = 1.5; float ff = -2.25; char str[] = "text\001\177 @\n"; char *ptr = str; int zero[10];
long sum(a, l, p) int a; long l; char *p; { register r; int x[20]; r = a; x[3] = r + (int)l; zero[1] = x[3]; return l + x[3] + *p; }
leaf() { zero[2]++; }
mid(n) { int i; if (n > 0) mid(n - 1); else { leaf(); i = sum(n, 5L, ptr); } return i; }
main(argc, argv) char **argv; { int i; mid(3); for (i = 0; i < 4; i++) leaf(); write(1, "done\n", 5); exit(argc); }
