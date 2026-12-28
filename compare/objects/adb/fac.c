int tab[3] = { 1, 2, 3 };
fac(n) { if (n < 2) return 1; return n * fac(n - 1); }
main(argc, argv) char **argv; { int i; for (i = 0; i < 3; i++) printf("%d %s\n", fac(tab[i]), argc > 1 ? argv[1] : "-"); exit(5); }
