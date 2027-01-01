/* qsort.c: an insertion sort of n elements of size w */
qsort(a, n, w, cmp) char *a; int n, w; int (*cmp)(); {
	register char *p, *q; register int k; int i, c;
	for (i = 1; i < n; i++)
		for (p = a + i * w; p > a && (*cmp)(p - w, p) > 0; p -= w)
			for (k = 0, q = p - w; k < w; k++) { c = p[k]; p[k] = q[k]; q[k] = c; }
}
