include.c	cpp	include.c	differs exit 7 7: stdout
include.c	cpp	-Isub include.c	differs exit 6 6: stdout
include.c	cpp	-Isub -I. include.c	differs exit 5 5: stdout
z2_1563.c	cpp	-I. -Iinclude z2_1563.c t.i	differs exit 1 1: stderr
z2_176.c	cpp	-I. -Iinclude z2_176.c t.i	differs exit 254 255: exit stderr t.i
