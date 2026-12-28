 .seg
 .comm 10,_k1
 .comm 2,_k2
 .psec pp
 .data
 .word _k1
 .extern _etext, _edata, _end
 .long _etext
 .long _edata
 .long _end
