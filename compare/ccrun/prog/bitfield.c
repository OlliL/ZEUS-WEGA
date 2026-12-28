/* ccrun: bit fields: assignment operators, ++ and --, through an index, in loops. Every test is a program of its own (its names begin with tN), called by main() */

struct t1s { int t1g; int t1f : 5; unsigned t1h : 7; } t1b[2], t1c, *t1q;
t1f(t1i) { t1b[1].t1f *= t1i; }
t1main() { t1q = t1b; t1b[1].t1f = t1c.t1f = 3; t1b[1].t1h = t1c.t1h = 9;
t1f(3); printf("%d %d %d %d\n", t1b[1].t1f, t1b[1].t1h, t1c.t1f, t1c.t1h); return 0; }
struct t2s { int t2g; int t2f : 5; unsigned t2h : 7; } t2b[2], t2c, *t2q;
t2f(t2i) { t2c.t2f *= t2i; }
t2main() { t2q = t2b; t2b[1].t2f = t2c.t2f = 3; t2b[1].t2h = t2c.t2h = 9;
t2f(3); printf("%d %d %d %d\n", t2b[1].t2f, t2b[1].t2h, t2c.t2f, t2c.t2h); return 0; }
struct t3s { int t3g; int t3f : 5; unsigned t3h : 7; } t3b[2], t3c, *t3q;
t3f(t3i) { t3c.t3h *= t3i; }
t3main() { t3q = t3b; t3b[1].t3f = t3c.t3f = 3; t3b[1].t3h = t3c.t3h = 9;
t3f(3); printf("%d %d %d %d\n", t3b[1].t3f, t3b[1].t3h, t3c.t3f, t3c.t3h); return 0; }
struct t4s { int t4g; int t4f : 5; unsigned t4h : 7; } t4b[2], t4c, *t4q;
t4f(t4i) { t4q[1].t4h *= t4i; }
t4main() { t4q = t4b; t4b[1].t4f = t4c.t4f = 3; t4b[1].t4h = t4c.t4h = 9;
t4f(3); printf("%d %d %d %d\n", t4b[1].t4f, t4b[1].t4h, t4c.t4f, t4c.t4h); return 0; }
struct t5s { int t5g; int t5f : 5; unsigned t5h : 7; } t5b[2], t5c, *t5q;
t5f(t5i) { t5b[1].t5f += t5i; }
t5main() { t5q = t5b; t5b[1].t5f = t5c.t5f = 3; t5b[1].t5h = t5c.t5h = 9;
t5f(3); printf("%d %d %d %d\n", t5b[1].t5f, t5b[1].t5h, t5c.t5f, t5c.t5h); return 0; }
struct t6s { int t6g; int t6f : 5; unsigned t6h : 7; } t6b[2], t6c, *t6q;
t6f(t6i) { t6c.t6h += t6i; }
t6main() { t6q = t6b; t6b[1].t6f = t6c.t6f = 3; t6b[1].t6h = t6c.t6h = 9;
t6f(3); printf("%d %d %d %d\n", t6b[1].t6f, t6b[1].t6h, t6c.t6f, t6c.t6h); return 0; }
struct t7s { int t7g; int t7f : 5; unsigned t7h : 7; } t7b[2], t7c, *t7q;
t7f(t7i) { t7b[1].t7f = t7b[1].t7f * t7i; }
t7main() { t7q = t7b; t7b[1].t7f = t7c.t7f = 3; t7b[1].t7h = t7c.t7h = 9;
t7f(3); printf("%d %d %d %d\n", t7b[1].t7f, t7b[1].t7h, t7c.t7f, t7c.t7h); return 0; }
struct t8s { int t8g; int t8f : 5; unsigned t8h : 7; } t8b[2], t8c, *t8q;
t8f(t8i) { t8c.t8f = t8c.t8f * t8i; }
t8main() { t8q = t8b; t8b[1].t8f = t8c.t8f = 3; t8b[1].t8h = t8c.t8h = 9;
t8f(3); printf("%d %d %d %d\n", t8b[1].t8f, t8b[1].t8h, t8c.t8f, t8c.t8h); return 0; }
struct t9s { int t9g; int t9f : 5; unsigned t9h : 7; } t9b[2], t9c, *t9q;
t9f(t9i) { t9c.t9h /= t9i; }
t9main() { t9q = t9b; t9b[1].t9f = t9c.t9f = 3; t9b[1].t9h = t9c.t9h = 9;
t9f(3); printf("%d %d %d %d\n", t9b[1].t9f, t9b[1].t9h, t9c.t9f, t9c.t9h); return 0; }
struct t10s { int t10g; int t10f : 5; unsigned t10h : 7; } t10b[2], t10c, *t10q;
t10f(t10i) { t10c.t10h %= 5; }
t10main() { t10q = t10b; t10b[1].t10f = t10c.t10f = 3; t10b[1].t10h = t10c.t10h = 9;
t10f(3); printf("%d %d %d %d\n", t10b[1].t10f, t10b[1].t10h, t10c.t10f, t10c.t10h); return 0; }
struct t11s { int t11g; int t11f : 5; unsigned t11h : 7; } t11b[2], t11c, *t11q;
t11f(t11i) { t11c.t11h <<= 1; }
t11main() { t11q = t11b; t11b[1].t11f = t11c.t11f = 3; t11b[1].t11h = t11c.t11h = 9;
t11f(3); printf("%d %d %d %d\n", t11b[1].t11f, t11b[1].t11h, t11c.t11f, t11c.t11h); return 0; }
struct t12s { int t12g; int t12f : 5; unsigned t12h : 7; } t12b[2], t12c, *t12q;
t12f(t12i) { t12c.t12h -= t12i; }
t12main() { t12q = t12b; t12b[1].t12f = t12c.t12f = 3; t12b[1].t12h = t12c.t12h = 9;
t12f(3); printf("%d %d %d %d\n", t12b[1].t12f, t12b[1].t12h, t12c.t12f, t12c.t12h); return 0; }
struct t13s { int t13g; int t13f : 5; unsigned t13h : 7; } t13b[2], t13c, *t13q;
t13f(t13i) { t13b[t13i - 2].t13h *= t13i; }
t13main() { t13q = t13b; t13b[1].t13f = t13c.t13f = 3; t13b[1].t13h = t13c.t13h = 9;
t13f(3); printf("%d %d %d %d\n", t13b[1].t13f, t13b[1].t13h, t13c.t13f, t13c.t13h); return 0; }
struct t14s { int t14g; int t14f : 5; unsigned t14h : 7; } t14b[4]; int t14a[4]; char t14c[4]; long t14l[4]; unsigned t14u;
t14f(t14i) { t14a[t14i - 2] *= t14i; }
t14main() { int t14k; for (t14k = 0; t14k < 4; t14k++) { t14b[t14k].t14f = 3; t14b[t14k].t14h = 9; t14a[t14k] = 7; t14c[t14k] = 5; t14l[t14k] = 6; }
t14f(3); printf("%d %d %d %d %ld\n", t14b[1].t14f, t14b[1].t14h, t14a[1], t14c[1], t14l[1]); return 0; }
struct t15s { int t15g; int t15f : 5; unsigned t15h : 7; } t15b[4]; int t15a[4]; char t15c[4]; long t15l[4]; unsigned t15u;
t15f(t15i) { t15a[t15i - 2] += t15i; }
t15main() { int t15k; for (t15k = 0; t15k < 4; t15k++) { t15b[t15k].t15f = 3; t15b[t15k].t15h = 9; t15a[t15k] = 7; t15c[t15k] = 5; t15l[t15k] = 6; }
t15f(3); printf("%d %d %d %d %ld\n", t15b[1].t15f, t15b[1].t15h, t15a[1], t15c[1], t15l[1]); return 0; }
struct t16s { int t16g; int t16f : 5; unsigned t16h : 7; } t16b[4]; int t16a[4]; char t16c[4]; long t16l[4]; unsigned t16u;
t16f(t16i) { t16c[t16i - 2] *= t16i; }
t16main() { int t16k; for (t16k = 0; t16k < 4; t16k++) { t16b[t16k].t16f = 3; t16b[t16k].t16h = 9; t16a[t16k] = 7; t16c[t16k] = 5; t16l[t16k] = 6; }
t16f(3); printf("%d %d %d %d %ld\n", t16b[1].t16f, t16b[1].t16h, t16a[1], t16c[1], t16l[1]); return 0; }
struct t17s { int t17g; int t17f : 5; unsigned t17h : 7; } t17b[4]; int t17a[4]; char t17c[4]; long t17l[4]; unsigned t17u;
t17f(t17i) { t17l[t17i - 2] *= t17i; }
t17main() { int t17k; for (t17k = 0; t17k < 4; t17k++) { t17b[t17k].t17f = 3; t17b[t17k].t17h = 9; t17a[t17k] = 7; t17c[t17k] = 5; t17l[t17k] = 6; }
t17f(3); printf("%d %d %d %d %ld\n", t17b[1].t17f, t17b[1].t17h, t17a[1], t17c[1], t17l[1]); return 0; }
struct t18s { int t18g; int t18f : 5; unsigned t18h : 7; } t18b[4]; int t18a[4]; char t18c[4]; long t18l[4]; unsigned t18u;
t18f(t18i) { t18b[t18i - 2].t18h += t18i; }
t18main() { int t18k; for (t18k = 0; t18k < 4; t18k++) { t18b[t18k].t18f = 3; t18b[t18k].t18h = 9; t18a[t18k] = 7; t18c[t18k] = 5; t18l[t18k] = 6; }
t18f(3); printf("%d %d %d %d %ld\n", t18b[1].t18f, t18b[1].t18h, t18a[1], t18c[1], t18l[1]); return 0; }
struct t19s { int t19g; int t19f : 5; unsigned t19h : 7; } t19b[4]; int t19a[4]; char t19c[4]; long t19l[4]; unsigned t19u;
t19f(t19i) { t19b[t19i - 2].t19h = t19i; }
t19main() { int t19k; for (t19k = 0; t19k < 4; t19k++) { t19b[t19k].t19f = 3; t19b[t19k].t19h = 9; t19a[t19k] = 7; t19c[t19k] = 5; t19l[t19k] = 6; }
t19f(3); printf("%d %d %d %d %ld\n", t19b[1].t19f, t19b[1].t19h, t19a[1], t19c[1], t19l[1]); return 0; }
struct t20s { int t20g; int t20f : 5; unsigned t20h : 7; } t20b[4]; int t20a[4]; char t20c[4]; long t20l[4]; unsigned t20u;
t20f(t20i) { t20b[t20i - 2].t20h /= t20i; }
t20main() { int t20k; for (t20k = 0; t20k < 4; t20k++) { t20b[t20k].t20f = 3; t20b[t20k].t20h = 9; t20a[t20k] = 7; t20c[t20k] = 5; t20l[t20k] = 6; }
t20f(3); printf("%d %d %d %d %ld\n", t20b[1].t20f, t20b[1].t20h, t20a[1], t20c[1], t20l[1]); return 0; }
struct t21s { int t21g; int t21f : 5; unsigned t21h : 7; } t21b[4]; int t21a[4]; char t21c[4]; long t21l[4]; unsigned t21u;
t21f(t21i) { t21b[t21i - 2].t21h %= t21i; }
t21main() { int t21k; for (t21k = 0; t21k < 4; t21k++) { t21b[t21k].t21f = 3; t21b[t21k].t21h = 9; t21a[t21k] = 7; t21c[t21k] = 5; t21l[t21k] = 6; }
t21f(3); printf("%d %d %d %d %ld\n", t21b[1].t21f, t21b[1].t21h, t21a[1], t21c[1], t21l[1]); return 0; }
struct t22s { int t22g; int t22f : 5; unsigned t22h : 7; } t22b[4]; int t22a[4]; char t22c[4]; long t22l[4]; unsigned t22u;
t22f(t22i) { t22b[t22i - 2].t22h <<= t22i; }
t22main() { int t22k; for (t22k = 0; t22k < 4; t22k++) { t22b[t22k].t22f = 3; t22b[t22k].t22h = 9; t22a[t22k] = 7; t22c[t22k] = 5; t22l[t22k] = 6; }
t22f(3); printf("%d %d %d %d %ld\n", t22b[1].t22f, t22b[1].t22h, t22a[1], t22c[1], t22l[1]); return 0; }
struct t23s { int t23g; int t23f : 5; unsigned t23h : 7; } t23b[4]; int t23a[4]; char t23c[4]; long t23l[4]; unsigned t23u;
t23f(t23i) { t23b[t23i - 2].t23h ^= t23i; }
t23main() { int t23k; for (t23k = 0; t23k < 4; t23k++) { t23b[t23k].t23f = 3; t23b[t23k].t23h = 9; t23a[t23k] = 7; t23c[t23k] = 5; t23l[t23k] = 6; }
t23f(3); printf("%d %d %d %d %ld\n", t23b[1].t23f, t23b[1].t23h, t23a[1], t23c[1], t23l[1]); return 0; }
struct t24s { int t24g; int t24f : 5; unsigned t24h : 7; } t24b[4]; int t24a[4]; char t24c[4]; long t24l[4]; unsigned t24u;
t24f(t24i) { t24a[t24i - 2] <<= t24i; }
t24main() { int t24k; for (t24k = 0; t24k < 4; t24k++) { t24b[t24k].t24f = 3; t24b[t24k].t24h = 9; t24a[t24k] = 7; t24c[t24k] = 5; t24l[t24k] = 6; }
t24f(3); printf("%d %d %d %d %ld\n", t24b[1].t24f, t24b[1].t24h, t24a[1], t24c[1], t24l[1]); return 0; }
struct t25s { int t25g; int t25f : 5; unsigned t25h : 7; } t25b[4]; int t25a[4]; char t25c[4]; long t25l[4]; unsigned t25u;
t25f(t25i) { t25a[t25i - 2] = t25a[t25i - 1] * t25i; }
t25main() { int t25k; for (t25k = 0; t25k < 4; t25k++) { t25b[t25k].t25f = 3; t25b[t25k].t25h = 9; t25a[t25k] = 7; t25c[t25k] = 5; t25l[t25k] = 6; }
t25f(3); printf("%d %d %d %d %ld\n", t25b[1].t25f, t25b[1].t25h, t25a[1], t25c[1], t25l[1]); return 0; }
struct t26s { int t26g; int t26f : 5; unsigned t26h : 7; } t26b[4]; int t26a[4]; char t26c[4]; long t26l[4]; unsigned t26u;
t26f(t26i) { t26b[t26i - 2].t26h = t26b[t26i - 1].t26f * t26i; }
t26main() { int t26k; for (t26k = 0; t26k < 4; t26k++) { t26b[t26k].t26f = 3; t26b[t26k].t26h = 9; t26a[t26k] = 7; t26c[t26k] = 5; t26l[t26k] = 6; }
t26f(3); printf("%d %d %d %d %ld\n", t26b[1].t26f, t26b[1].t26h, t26a[1], t26c[1], t26l[1]); return 0; }
struct t27s { int t27g; int t27f : 5; unsigned t27h : 7; } t27b[4]; int t27a[4]; char t27c[4]; long t27l[4]; unsigned t27u;
t27f(t27i) { t27b[t27i - 2].t27h *= t27u = t27i; }
t27main() { int t27k; for (t27k = 0; t27k < 4; t27k++) { t27b[t27k].t27f = 3; t27b[t27k].t27h = 9; t27a[t27k] = 7; t27c[t27k] = 5; t27l[t27k] = 6; }
t27f(3); printf("%d %d %d %d %ld\n", t27b[1].t27f, t27b[1].t27h, t27a[1], t27c[1], t27l[1]); return 0; }
struct t28s { int t28g; int t28f : 5; unsigned t28h : 7; } t28b[4], *t28q; int t28a[4]; char t28c[4]; long t28l[4]; unsigned t28u;
t28f(t28i) { int t28k; register t28m; t28k = 1; t28m = 1; t28b[t28k++].t28h += t28i; t28u = t28k * 10 + t28m; }
t28main() { int t28k; t28q = t28b; for (t28k = 0; t28k < 4; t28k++) { t28b[t28k].t28f = 3 + t28k; t28b[t28k].t28h = 9 + t28k; t28a[t28k] = 7; t28c[t28k] = 5; t28l[t28k] = 6; }
t28f(3); for (t28k = 0; t28k < 4; t28k++) printf("%d %d %d %d %ld ", t28b[t28k].t28f, t28b[t28k].t28h, t28a[t28k], t28c[t28k], t28l[t28k]); printf("%d\n", t28u); return 0; }
struct t29s { int t29g; int t29f : 5; unsigned t29h : 7; } t29b[4], *t29q; int t29a[4]; char t29c[4]; long t29l[4]; unsigned t29u;
t29f(t29i) { int t29k; register t29m; t29k = 1; t29m = 1; t29b[t29k++].t29h *= t29i; t29u = t29k * 10 + t29m; }
t29main() { int t29k; t29q = t29b; for (t29k = 0; t29k < 4; t29k++) { t29b[t29k].t29f = 3 + t29k; t29b[t29k].t29h = 9 + t29k; t29a[t29k] = 7; t29c[t29k] = 5; t29l[t29k] = 6; }
t29f(3); for (t29k = 0; t29k < 4; t29k++) printf("%d %d %d %d %ld ", t29b[t29k].t29f, t29b[t29k].t29h, t29a[t29k], t29c[t29k], t29l[t29k]); printf("%d\n", t29u); return 0; }
struct t30s { int t30g; int t30f : 5; unsigned t30h : 7; } t30b[4], *t30q; int t30a[4]; char t30c[4]; long t30l[4]; unsigned t30u;
t30f(t30i) { int t30k; register t30m; t30k = 1; t30m = 1; t30b[++t30k].t30h <<= 2; t30u = t30k * 10 + t30m; }
t30main() { int t30k; t30q = t30b; for (t30k = 0; t30k < 4; t30k++) { t30b[t30k].t30f = 3 + t30k; t30b[t30k].t30h = 9 + t30k; t30a[t30k] = 7; t30c[t30k] = 5; t30l[t30k] = 6; }
t30f(3); for (t30k = 0; t30k < 4; t30k++) printf("%d %d %d %d %ld ", t30b[t30k].t30f, t30b[t30k].t30h, t30a[t30k], t30c[t30k], t30l[t30k]); printf("%d\n", t30u); return 0; }
struct t31s { int t31g; int t31f : 5; unsigned t31h : 7; } t31b[4], *t31q; int t31a[4]; char t31c[4]; long t31l[4]; unsigned t31u;
t31f(t31i) { int t31k; register t31m; t31k = 1; t31m = 1; t31b[t31i-2].t31h++; t31u = t31k * 10 + t31m; }
t31main() { int t31k; t31q = t31b; for (t31k = 0; t31k < 4; t31k++) { t31b[t31k].t31f = 3 + t31k; t31b[t31k].t31h = 9 + t31k; t31a[t31k] = 7; t31c[t31k] = 5; t31l[t31k] = 6; }
t31f(3); for (t31k = 0; t31k < 4; t31k++) printf("%d %d %d %d %ld ", t31b[t31k].t31f, t31b[t31k].t31h, t31a[t31k], t31c[t31k], t31l[t31k]); printf("%d\n", t31u); return 0; }
struct t32s { int t32g; int t32f : 5; unsigned t32h : 7; } t32b[4], *t32q; int t32a[4]; char t32c[4]; long t32l[4]; unsigned t32u;
t32f(t32i) { int t32k; register t32m; t32k = 1; t32m = 1; --t32q[t32m++].t32f; t32u = t32k * 10 + t32m; }
t32main() { int t32k; t32q = t32b; for (t32k = 0; t32k < 4; t32k++) { t32b[t32k].t32f = 3 + t32k; t32b[t32k].t32h = 9 + t32k; t32a[t32k] = 7; t32c[t32k] = 5; t32l[t32k] = 6; }
t32f(3); for (t32k = 0; t32k < 4; t32k++) printf("%d %d %d %d %ld ", t32b[t32k].t32f, t32b[t32k].t32h, t32a[t32k], t32c[t32k], t32l[t32k]); printf("%d\n", t32u); return 0; }
struct t33s { int t33g; int t33f : 5; unsigned t33h : 7; } t33b[4], *t33q; int t33a[4]; char t33c[4]; long t33l[4]; unsigned t33u;
t33f(t33i) { int t33k; register t33m; t33k = 1; t33m = 1; t33a[t33k++] *= t33i; t33u = t33k * 10 + t33m; }
t33main() { int t33k; t33q = t33b; for (t33k = 0; t33k < 4; t33k++) { t33b[t33k].t33f = 3 + t33k; t33b[t33k].t33h = 9 + t33k; t33a[t33k] = 7; t33c[t33k] = 5; t33l[t33k] = 6; }
t33f(3); for (t33k = 0; t33k < 4; t33k++) printf("%d %d %d %d %ld ", t33b[t33k].t33f, t33b[t33k].t33h, t33a[t33k], t33c[t33k], t33l[t33k]); printf("%d\n", t33u); return 0; }
struct t34s { int t34g; int t34f : 5; unsigned t34h : 7; } t34b[4], *t34q; int t34a[4]; char t34c[4]; long t34l[4]; unsigned t34u;
t34f(t34i) { int t34k; register t34m; t34k = 1; t34m = 1; t34a[++t34m] /= t34i; t34u = t34k * 10 + t34m; }
t34main() { int t34k; t34q = t34b; for (t34k = 0; t34k < 4; t34k++) { t34b[t34k].t34f = 3 + t34k; t34b[t34k].t34h = 9 + t34k; t34a[t34k] = 7; t34c[t34k] = 5; t34l[t34k] = 6; }
t34f(3); for (t34k = 0; t34k < 4; t34k++) printf("%d %d %d %d %ld ", t34b[t34k].t34f, t34b[t34k].t34h, t34a[t34k], t34c[t34k], t34l[t34k]); printf("%d\n", t34u); return 0; }
struct t35s { int t35g; int t35f : 5; unsigned t35h : 7; } t35b[4], *t35q; int t35a[4]; char t35c[4]; long t35l[4]; unsigned t35u;
t35f(t35i) { int t35k; register t35m; t35k = 1; t35m = 1; t35c[t35k++] %= 3; t35u = t35k * 10 + t35m; }
t35main() { int t35k; t35q = t35b; for (t35k = 0; t35k < 4; t35k++) { t35b[t35k].t35f = 3 + t35k; t35b[t35k].t35h = 9 + t35k; t35a[t35k] = 7; t35c[t35k] = 5; t35l[t35k] = 6; }
t35f(3); for (t35k = 0; t35k < 4; t35k++) printf("%d %d %d %d %ld ", t35b[t35k].t35f, t35b[t35k].t35h, t35a[t35k], t35c[t35k], t35l[t35k]); printf("%d\n", t35u); return 0; }
struct t36s { int t36g; int t36f : 5; unsigned t36h : 7; } t36b[4], *t36q; int t36a[4]; char t36c[4]; long t36l[4]; unsigned t36u;
t36f(t36i) { int t36k; register t36m; t36k = 1; t36m = 1; t36l[t36k++] <<= t36i; t36u = t36k * 10 + t36m; }
t36main() { int t36k; t36q = t36b; for (t36k = 0; t36k < 4; t36k++) { t36b[t36k].t36f = 3 + t36k; t36b[t36k].t36h = 9 + t36k; t36a[t36k] = 7; t36c[t36k] = 5; t36l[t36k] = 6; }
t36f(3); for (t36k = 0; t36k < 4; t36k++) printf("%d %d %d %d %ld ", t36b[t36k].t36f, t36b[t36k].t36h, t36a[t36k], t36c[t36k], t36l[t36k]); printf("%d\n", t36u); return 0; }
struct t37s { int t37g; int t37f : 5; unsigned t37h : 7; } t37b[4], *t37q; int t37a[4]; char t37c[4]; long t37l[4]; unsigned t37u;
t37f(t37i) { int t37k; register t37m; t37k = 1; t37m = 1; t37q++->t37h %= 5; t37u = t37k * 10 + t37m; }
t37main() { int t37k; t37q = t37b; for (t37k = 0; t37k < 4; t37k++) { t37b[t37k].t37f = 3 + t37k; t37b[t37k].t37h = 9 + t37k; t37a[t37k] = 7; t37c[t37k] = 5; t37l[t37k] = 6; }
t37f(3); for (t37k = 0; t37k < 4; t37k++) printf("%d %d %d %d %ld ", t37b[t37k].t37f, t37b[t37k].t37h, t37a[t37k], t37c[t37k], t37l[t37k]); printf("%d\n", t37u); return 0; }
struct t38s { int t38g; int t38f : 5; unsigned t38h : 7; } t38b[4], *t38q; int t38a[4]; char t38c[4]; long t38l[4]; unsigned t38u;
t38f(t38i) { int t38k; register t38m; t38k = 1; t38m = 1; (t38q += 2)->t38f *= 2; t38u = t38k * 10 + t38m; }
t38main() { int t38k; t38q = t38b; for (t38k = 0; t38k < 4; t38k++) { t38b[t38k].t38f = 3 + t38k; t38b[t38k].t38h = 9 + t38k; t38a[t38k] = 7; t38c[t38k] = 5; t38l[t38k] = 6; }
t38f(3); for (t38k = 0; t38k < 4; t38k++) printf("%d %d %d %d %ld ", t38b[t38k].t38f, t38b[t38k].t38h, t38a[t38k], t38c[t38k], t38l[t38k]); printf("%d\n", t38u); return 0; }
struct t39s { int t39g; int t39f : 5; unsigned t39h : 7; } t39b[4], *t39q; int t39a[4]; char t39c[4]; long t39l[4]; unsigned t39u;
t39f(t39i) { int t39k; register t39m; t39k = 1; t39m = 1; t39k = t39b[t39m].t39h *= t39i; t39u = t39k * 10 + t39m; }
t39main() { int t39k; t39q = t39b; for (t39k = 0; t39k < 4; t39k++) { t39b[t39k].t39f = 3 + t39k; t39b[t39k].t39h = 9 + t39k; t39a[t39k] = 7; t39c[t39k] = 5; t39l[t39k] = 6; }
t39f(3); for (t39k = 0; t39k < 4; t39k++) printf("%d %d %d %d %ld ", t39b[t39k].t39f, t39b[t39k].t39h, t39a[t39k], t39c[t39k], t39l[t39k]); printf("%d\n", t39u); return 0; }
struct t40s { int t40g; int t40f : 5; unsigned t40h : 7; } t40b[4], *t40q; int t40a[4]; char t40c[4]; long t40l[4]; unsigned t40u;
t40f(t40i) { int t40k; register t40m; t40k = 1; t40m = 1; t40m = t40b[t40k].t40f /= 2; t40u = t40k * 10 + t40m; }
t40main() { int t40k; t40q = t40b; for (t40k = 0; t40k < 4; t40k++) { t40b[t40k].t40f = 3 + t40k; t40b[t40k].t40h = 9 + t40k; t40a[t40k] = 7; t40c[t40k] = 5; t40l[t40k] = 6; }
t40f(3); for (t40k = 0; t40k < 4; t40k++) printf("%d %d %d %d %ld ", t40b[t40k].t40f, t40b[t40k].t40h, t40a[t40k], t40c[t40k], t40l[t40k]); printf("%d\n", t40u); return 0; }
struct t41s { int t41g; int t41f : 5; unsigned t41h : 7; } t41b[4], *t41q; int t41a[4]; char t41c[4]; long t41l[4]; unsigned t41u;
t41f(t41i) { int t41k; register t41m; t41k = 1; t41m = 1; t41l[1] = t41b[t41m].t41h * 1000L; t41l[2] = t41b[2].t41h *= 3; t41u = t41k * 10 + t41m; }
t41main() { int t41k; t41q = t41b; for (t41k = 0; t41k < 4; t41k++) { t41b[t41k].t41f = 3 + t41k; t41b[t41k].t41h = 9 + t41k; t41a[t41k] = 7; t41c[t41k] = 5; t41l[t41k] = 6; }
t41f(3); for (t41k = 0; t41k < 4; t41k++) printf("%d %d %d %d %ld ", t41b[t41k].t41f, t41b[t41k].t41h, t41a[t41k], t41c[t41k], t41l[t41k]); printf("%d\n", t41u); return 0; }
struct t42s { int t42g; int t42f : 5; unsigned t42h : 7; } t42b[4], *t42q; int t42a[4]; char t42c[4]; long t42l[4]; unsigned t42u;
t42f(t42i) { int t42k; register t42m; t42k = 1; t42m = 1; t42b[t42k].t42h = t42b[t42k].t42f = t42i * t42i; t42u = t42k * 10 + t42m; }
t42main() { int t42k; t42q = t42b; for (t42k = 0; t42k < 4; t42k++) { t42b[t42k].t42f = 3 + t42k; t42b[t42k].t42h = 9 + t42k; t42a[t42k] = 7; t42c[t42k] = 5; t42l[t42k] = 6; }
t42f(3); for (t42k = 0; t42k < 4; t42k++) printf("%d %d %d %d %ld ", t42b[t42k].t42f, t42b[t42k].t42h, t42a[t42k], t42c[t42k], t42l[t42k]); printf("%d\n", t42u); return 0; }
struct t43s { int t43g; int t43f : 5; unsigned t43h : 7; } t43b[4], *t43q; int t43a[4]; char t43c[4]; long t43l[4]; unsigned t43u;
t43f(t43i) { int t43k; register t43m; t43k = 1; t43m = 1; t43k = t43b[t43i-2].t43h++; t43u = t43k * 10 + t43m; }
t43main() { int t43k; t43q = t43b; for (t43k = 0; t43k < 4; t43k++) { t43b[t43k].t43f = 3 + t43k; t43b[t43k].t43h = 9 + t43k; t43a[t43k] = 7; t43c[t43k] = 5; t43l[t43k] = 6; }
t43f(3); for (t43k = 0; t43k < 4; t43k++) printf("%d %d %d %d %ld ", t43b[t43k].t43f, t43b[t43k].t43h, t43a[t43k], t43c[t43k], t43l[t43k]); printf("%d\n", t43u); return 0; }
struct t44s { int t44g; int t44f : 5; unsigned t44h : 7; } t44b[4], *t44q; int t44a[4]; char t44c[4]; long t44l[4]; unsigned t44u;
t44f(t44i) { int t44k; register t44m; t44k = 1; t44m = 1; t44m = t44b[t44i-2].t44f-- + 1; t44u = t44k * 10 + t44m; }
t44main() { int t44k; t44q = t44b; for (t44k = 0; t44k < 4; t44k++) { t44b[t44k].t44f = 3 + t44k; t44b[t44k].t44h = 9 + t44k; t44a[t44k] = 7; t44c[t44k] = 5; t44l[t44k] = 6; }
t44f(3); for (t44k = 0; t44k < 4; t44k++) printf("%d %d %d %d %ld ", t44b[t44k].t44f, t44b[t44k].t44h, t44a[t44k], t44c[t44k], t44l[t44k]); printf("%d\n", t44u); return 0; }
struct t45s { int t45g; int t45f : 5; unsigned t45h : 7; } t45b[4], *t45q; int t45a[4]; char t45c[4]; long t45l[4]; unsigned t45u;
t45f(t45i) { int t45k; register t45m; t45k = 1; t45m = 1; while (t45b[t45i-2].t45h++ < 20) t45m++; t45u = t45k * 10 + t45m; }
t45main() { int t45k; t45q = t45b; for (t45k = 0; t45k < 4; t45k++) { t45b[t45k].t45f = 3 + t45k; t45b[t45k].t45h = 9 + t45k; t45a[t45k] = 7; t45c[t45k] = 5; t45l[t45k] = 6; }
t45f(3); for (t45k = 0; t45k < 4; t45k++) printf("%d %d %d %d %ld ", t45b[t45k].t45f, t45b[t45k].t45h, t45a[t45k], t45c[t45k], t45l[t45k]); printf("%d\n", t45u); return 0; }
struct t46s { int t46g; int t46f : 5; unsigned t46h : 7; } t46b[4], *t46q; int t46a[4]; char t46c[4]; long t46l[4]; unsigned t46u;
t46f(t46i) { int t46k; register t46m; t46k = 1; t46m = 1; t46a[t46b[t46m].t46f++ - 4] = t46i; t46u = t46k * 10 + t46m; }
t46main() { int t46k; t46q = t46b; for (t46k = 0; t46k < 4; t46k++) { t46b[t46k].t46f = 3 + t46k; t46b[t46k].t46h = 9 + t46k; t46a[t46k] = 7; t46c[t46k] = 5; t46l[t46k] = 6; }
t46f(3); for (t46k = 0; t46k < 4; t46k++) printf("%d %d %d %d %ld ", t46b[t46k].t46f, t46b[t46k].t46h, t46a[t46k], t46c[t46k], t46l[t46k]); printf("%d\n", t46u); return 0; }
struct t47s { int t47g; int t47f : 5; unsigned t47h : 7; } t47b[4], *t47q; int t47a[4]; char t47c[4]; long t47l[4]; unsigned t47u;
t47f(t47i) { int t47k; register t47m; t47k = 1; t47m = 1; t47l[t47i-2] /= t47i; t47u = t47k * 10 + t47m; }
t47main() { int t47k; t47q = t47b; for (t47k = 0; t47k < 4; t47k++) { t47b[t47k].t47f = 3 + t47k; t47b[t47k].t47h = 9 + t47k; t47a[t47k] = 7; t47c[t47k] = 5; t47l[t47k] = 6; }
t47f(3); for (t47k = 0; t47k < 4; t47k++) printf("%d %d %d %d %ld ", t47b[t47k].t47f, t47b[t47k].t47h, t47a[t47k], t47c[t47k], t47l[t47k]); printf("%d\n", t47u); return 0; }
struct t48s { int t48g; int t48f : 5; unsigned t48h : 7; } t48b[4], *t48q; int t48a[4]; char t48c[4]; long t48l[4]; unsigned t48u;
t48f(t48i) { int t48k; register t48m; t48k = 1; t48m = 1; t48l[t48i-2] %= 4; t48u = t48k * 10 + t48m; }
t48main() { int t48k; t48q = t48b; for (t48k = 0; t48k < 4; t48k++) { t48b[t48k].t48f = 3 + t48k; t48b[t48k].t48h = 9 + t48k; t48a[t48k] = 7; t48c[t48k] = 5; t48l[t48k] = 6; }
t48f(3); for (t48k = 0; t48k < 4; t48k++) printf("%d %d %d %d %ld ", t48b[t48k].t48f, t48b[t48k].t48h, t48a[t48k], t48c[t48k], t48l[t48k]); printf("%d\n", t48u); return 0; }
struct t49s { int t49g; int t49f : 5; unsigned t49h : 7; } t49b[4], *t49q; int t49a[4]; char t49c[4]; long t49l[4]; unsigned t49u;
t49f(t49i) { int t49k; register t49m; t49k = 1; t49m = 1; t49l[t49i-2] += t49i; t49u = t49k * 10 + t49m; }
t49main() { int t49k; t49q = t49b; for (t49k = 0; t49k < 4; t49k++) { t49b[t49k].t49f = 3 + t49k; t49b[t49k].t49h = 9 + t49k; t49a[t49k] = 7; t49c[t49k] = 5; t49l[t49k] = 6; }
t49f(3); for (t49k = 0; t49k < 4; t49k++) printf("%d %d %d %d %ld ", t49b[t49k].t49f, t49b[t49k].t49h, t49a[t49k], t49c[t49k], t49l[t49k]); printf("%d\n", t49u); return 0; }
struct t50s { int t50g; int t50f : 5; unsigned t50h : 7; } t50b[4], *t50q; int t50a[4]; char t50c[4]; long t50l[4]; unsigned t50u;
t50f(t50i) { int t50k; register t50m; t50k = 1; t50m = 1; t50l[t50i-2] *= t50l[t50i-1]; t50u = t50k * 10 + t50m; }
t50main() { int t50k; t50q = t50b; for (t50k = 0; t50k < 4; t50k++) { t50b[t50k].t50f = 3 + t50k; t50b[t50k].t50h = 9 + t50k; t50a[t50k] = 7; t50c[t50k] = 5; t50l[t50k] = 6; }
t50f(3); for (t50k = 0; t50k < 4; t50k++) printf("%d %d %d %d %ld ", t50b[t50k].t50f, t50b[t50k].t50h, t50a[t50k], t50c[t50k], t50l[t50k]); printf("%d\n", t50u); return 0; }
struct t51s { int t51g; int t51f : 5; unsigned t51h : 7; } t51b[4], *t51q; int t51a[4]; char t51c[4]; long t51l[4]; unsigned t51u;
t51f(t51i) { int t51k; register t51m; t51k = 1; t51m = 1; t51m = t51l[t51k] *= t51l[t51i]; t51u = t51k * 10 + t51m; }
t51main() { int t51k; t51q = t51b; for (t51k = 0; t51k < 4; t51k++) { t51b[t51k].t51f = 3 + t51k; t51b[t51k].t51h = 9 + t51k; t51a[t51k] = 7; t51c[t51k] = 5; t51l[t51k] = 6; }
t51f(3); for (t51k = 0; t51k < 4; t51k++) printf("%d %d %d %d %ld ", t51b[t51k].t51f, t51b[t51k].t51h, t51a[t51k], t51c[t51k], t51l[t51k]); printf("%d\n", t51u); return 0; }
struct t52s { int t52g; int t52f : 5; unsigned t52h : 7; } t52b[4], *t52q; int t52a[4]; char t52c[4]; long t52l[4]; unsigned t52u;
t52f(t52i) { int t52k; register t52m; t52k = 1; t52m = 1; t52a[t52i-2] ^= t52i; t52u = t52k * 10 + t52m; }
t52main() { int t52k; t52q = t52b; for (t52k = 0; t52k < 4; t52k++) { t52b[t52k].t52f = 3 + t52k; t52b[t52k].t52h = 9 + t52k; t52a[t52k] = 7; t52c[t52k] = 5; t52l[t52k] = 6; }
t52f(3); for (t52k = 0; t52k < 4; t52k++) printf("%d %d %d %d %ld ", t52b[t52k].t52f, t52b[t52k].t52h, t52a[t52k], t52c[t52k], t52l[t52k]); printf("%d\n", t52u); return 0; }
struct t53s { int t53g; int t53f : 5; unsigned t53h : 7; } t53b[4], *t53q; int t53a[4]; char t53c[4]; long t53l[4]; unsigned t53u;
t53f(t53i) { int t53k; register t53m; t53k = 1; t53m = 1; t53a[t53i-2] = t53i - t53a[t53i-1]; t53u = t53k * 10 + t53m; }
t53main() { int t53k; t53q = t53b; for (t53k = 0; t53k < 4; t53k++) { t53b[t53k].t53f = 3 + t53k; t53b[t53k].t53h = 9 + t53k; t53a[t53k] = 7; t53c[t53k] = 5; t53l[t53k] = 6; }
t53f(3); for (t53k = 0; t53k < 4; t53k++) printf("%d %d %d %d %ld ", t53b[t53k].t53f, t53b[t53k].t53h, t53a[t53k], t53c[t53k], t53l[t53k]); printf("%d\n", t53u); return 0; }
main()
{
	t1main();
	t2main();
	t3main();
	t4main();
	t5main();
	t6main();
	t7main();
	t8main();
	t9main();
	t10main();
	t11main();
	t12main();
	t13main();
	t14main();
	t15main();
	t16main();
	t17main();
	t18main();
	t19main();
	t20main();
	t21main();
	t22main();
	t23main();
	t24main();
	t25main();
	t26main();
	t27main();
	t28main();
	t29main();
	t30main();
	t31main();
	t32main();
	t33main();
	t34main();
	t35main();
	t36main();
	t37main();
	t38main();
	t39main();
	t40main();
	t41main();
	t42main();
	t43main();
	t44main();
	t45main();
	t46main();
	t47main();
	t48main();
	t49main();
	t50main();
	t51main();
	t52main();
	t53main();
	return 0;
}
