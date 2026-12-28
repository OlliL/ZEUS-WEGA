p(s) char *s; { write(1, s, strlen(s)); }
catch(s) { p("caught\n"); }
main() { signal(16, catch); kill(getpid(), 16); p("one\n"); kill(getpid(), 17); p("two\n"); kill(getpid(), 15); p("not reached\n"); }
