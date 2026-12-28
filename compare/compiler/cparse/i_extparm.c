/* issue #584: a parameter declared extern */
f(a) extern a; { return a; }
int after1, after2;
g(b, c) extern c; char b; { return b + c + after1 + after2; }
