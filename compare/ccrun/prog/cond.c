/* ?: into elements of arrays that global pointers point to (issue #557) */
int *a, *b, *c, n; int ab[9], bb[9], cb[9];
f() { int i; for (i = 0; i < n; i++) { a[i] = a[i+1] == -1 ? -1 : a[i+1] - 1; b[i] = b[i+1] == -1 ? -1 : b[i+1] - 1; c[i] = c[i+1] == -1 ? -1 : c[i+1] - 1; } }
g() { register i; for (i = 0; i < n; i++) { a[i] = a[i+1] == -1 ? -1 : a[i+1] - 1; b[i] = b[i+1] == -1 ? -1 : b[i+1] - 1; } }
main() { int i; a = ab; b = bb; c = cb; n = 8; for (i = 0; i < 9; i++) { ab[i] = i % 3 - 1; bb[i] = i % 4 - 1; cb[i] = (i + 1) % 3 - 1; } f(); for (i = 0; i < 9; i++) printf("%d%d%d ", ab[i], bb[i], cb[i]); g(); for (i = 0; i < 9; i++) printf("%d%d ", ab[i], bb[i]); printf("\n"); return 0; }
