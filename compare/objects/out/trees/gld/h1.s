 .seg
 .psec c1
 .code
 .extern _h2, _h3, _hd
_h1:: calr _h2
 ldr r2,_h3
 ldar rr4,_h2
 ld r1,_h3
 ldl rr2,|_hd|
 ldb rl1,|_hd+1|
 ret
