 .seg
 .psec c1
 .code
_h2:: .=.+100
_h3:: ret
 .psec d1
 .data
_hd:: .extern _h1
 .word 1
 .long _h1
