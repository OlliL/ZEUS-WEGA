t MODULE
EXTERNAL
xp PROCEDURE
GLOBAL
q1 PROCEDURE
ENTRY
nop
nop
wval
END q1
tproc PROCEDURE
ENTRY
back: nop
ld r5,# #SIZEOF q1
ld r5,#SIZEOF tproc
ld r5,#SIZEOF q2
ld r5,#SIZEOF back
ld r5,#SIZEOF fwd
ld r5,#SIZEOF xp
ld a,#SIZEOF q1+2
ldl rr4,SIZEOF q2
wval SIZEOF q1
ld r5,SIZEOF q1(r3)
fwd: ret
END tproc
q2 PROCEDURE
ENTRY
nop
ret
END q2
END t
