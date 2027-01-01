 .seg
_v1 := 5
 .psec pp
 .code
 ld r1,#_v1
_vabs:: ret
 .bss
_vb:: .=.+300
