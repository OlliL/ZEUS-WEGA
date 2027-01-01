#ifdef unix
unix
#else
no
#endif
#ifndef unix
no
#else
yes
#endif
#define A 5
#if A
t
#endif
#if 1 + 2 == 3
T 0
#else
F 0
#endif
#if 2 - 1
T 1
#else
F 1
#endif
#if 3 * 2 == 6
T 2
#else
F 2
#endif
#if 7 / 2 == 3
T 3
#else
F 3
#endif
#if 7 % 4 == 3
T 4
#else
F 4
#endif
#if 1 << 3 == 8
T 5
#else
F 5
#endif
#if 16 >> 2 == 4
T 6
#else
F 6
#endif
#if 1 < 2
T 7
#else
F 7
#endif
#if 2 <= 1
T 8
#else
F 8
#endif
#if 1 > 2
T 9
#else
F 9
#endif
#if 2 >= 2
T 10
#else
F 10
#endif
#if 1 != 1
T 11
#else
F 11
#endif
#if 1 && 0
T 12
#else
F 12
#endif
#if 0 || 1
T 13
#else
F 13
#endif
#if ~0
T 14
#else
F 14
#endif
#if !0
T 15
#else
F 15
#endif
#if -1 < 0
T 16
#else
F 16
#endif
#if 6 & 3
T 17
#else
F 17
#endif
#if 6 | 1
T 18
#else
F 18
#endif
#if 6 ^ 6
T 19
#else
F 19
#endif
#if 1 ? 0 : 1
T 20
#else
F 20
#endif
#if 0 ? 0 : 1
T 21
#else
F 21
#endif
#if (1 , 0)
T 22
#else
F 22
#endif
#if (2)
T 23
#else
F 23
#endif
#if defined A
T 24
#else
F 24
#endif
#if defined(A)
T 25
#else
F 25
#endif
#if defined B
T 26
#else
F 26
#endif
#if !defined(B) && A == 5
T 27
#else
F 27
#endif
#if 'a' == 97
T 28
#else
F 28
#endif
#if '\n' == 10
T 29
#else
F 29
#endif
#if 'A' == 65
T 30
#else
F 30
#endif
#if 'ab'
T 31
#else
F 31
#endif
#if 0x10 == 16
T 32
#else
F 32
#endif
#if 0XfF == 255
T 33
#else
F 33
#endif
#if 010 == 8
T 34
#else
F 34
#endif
#if 10L
T 35
#else
F 35
#endif
#if UNDEF
T 36
#else
F 36
#endif
#if A
T 37
#else
F 37
#endif
#if 5 == A
T 38
#else
F 38
#endif
#if "s"
T 39
#else
F 39
#endif
#if 1 +
T 40
#else
F 40
#endif
#if (1
T 41
#else
F 41
#endif
#if 1)
T 42
#else
F 42
#endif
#if 
T 43
#else
F 43
#endif
#if $
T 44
#else
F 44
#endif
#if 1 2
T 45
#else
F 45
#endif
#if '\'' == 39
T 46
#else
F 46
#endif
#if '\t'
T 47
#else
F 47
#endif
#if '\b' + '\r' + '\f'
T 48
#else
F 48
#endif
#if '\x'
T 49
#else
F 49
#endif
#if 100000 > 65536
T 50
#else
F 50
#endif
#if /* c */ 1
T 51
#else
F 51
#endif
#if 0
#if 1
no
#else
no
#endif
#ifdef x
#ifndef y
#endif
#endif
#include "nofile"
#define Z 1
" ' unclosed
#else
Z
#endif
