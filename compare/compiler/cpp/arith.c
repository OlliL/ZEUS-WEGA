/* the numbers of #if are long (issues #67, #68) */
#if 65536 == 0
wrong 1
#endif
#if 65536
right 2
#endif
#if 0xff == 255 && 0xAbC == 2748 && 0xfedcba == 16702650 && 0177777 == 65535
right 3
#endif
#if 40000 > 0 && 100000 * 3 == 300000 && 300000 / 7 == 42857 && 300000 % 7 == 1 && 70000 - 80000 == -10000
right 4
#endif
#if (1 << 20) == 1048576 && (-16 >> 2) == -4 && (1 << 32) == 0 && (-1 >> 40) == -1 && (1 << -1) == 0
right 5
#endif
#if 7 / 0 == 0 && 7 % 0 == 0 && (-7 / 2 == -3) && (-7 % 2 == -1) && (-2147483647 - 1) / -1 == -2147483647 - 1
right 6
#endif
#define ZERO 0
#if ZERO != 0 && 10 / ZERO > 1
wrong 7
#else
right 7
#endif
#if ~0 == -1 && !65536 == 0 && (65536 ? 1 : 2) == 1 && (65535 & 0x10001) == 1 && (65536 | 1) == 65537 && (65537 ^ 65536) == 1
right 8
#endif
#if 65536 || 0
right 9
#endif
#if 089
#endif
#if 12ab
#endif
#if 5L == 5
right 10
#endif
