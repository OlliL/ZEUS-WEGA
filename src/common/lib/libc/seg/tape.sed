# the header of malloc.o in the slibc.a of the tape: date, uid, gid, mode, size of 3.21 (the second .byte line)
/^\/\/ malloc.o/{
n
n
s/.*/	.byte	%00,%1b,%17,%f8,%8c,%03,%00,%81,%a4,%00,%00,%0b,%48/
}
