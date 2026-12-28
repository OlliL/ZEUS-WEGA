/* issue #156: the constants of a switch */
long l;
f(i) { switch (i) { case 0100000: return 1; case 0177777: return 2; case -1 + 3: return 3; } return 0; }
g(i) { switch (i) { case 70000L: return 1; case 5: return 2; } return 0; }
