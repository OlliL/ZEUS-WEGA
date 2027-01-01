#define A 1
#define B(A+1)
#define F(x,y) x+y "x" y
F(defined(A), F(1,A)) B
>=
F(~((-1 >> 077) | 100000), F(1,A)) B
#if (100000 || UNDEF)
yes
#endif
#if -((10 ? 10 : !defined(C)) || UNDEF)
yes
#else
no
#endif
#if (-(2 -\
'a') - ((077 > 100000) * (2 / '\033'))) <= (!!defined(C) ? ('\033' == 1 >= B , 0) : (1 ? 077 | 077 : (defined(A) <= '\n')))
yes
#else~
no
#endif
&unix>0x1F%#endif
$defined(
#if ((10 || !defined(C) , B) ^ ~~0x1f >> ('a' || defined B) != (1 || defined B))
yes
#endif
F(((((100000 == defined B) ? 'a' @< 100000 : 2) == !defined(C) >> (!defined(C) != UNDEF)) ? ((B & A) >> -1) | 077 : !(UNDEF ? A : '\033') << defined B), F(1,A)) B