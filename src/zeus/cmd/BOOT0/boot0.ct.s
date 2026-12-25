// boot0.ct.s: the primary boot program of the installation tape (ZEUS 3.21, file 0). The monitor (Z T) reads it from the cartridge
// to address 0 and starts it. It moves itself to %F800, reads the next file of the tape, the boot program (/usr/boot), to
// address 0 and starts that. r7, r5 and r4, the values of the monitor for the boot program, are not touched.
// Written from the program; the names are guessed, those of the ports are of ../../uts/boot/ct.c.

CTIV	:= %0040;		// the cartridge controller
CTCMD	:= %0042;
CTADRL	:= %0044;
CTADRH	:= %0046;
CTCNT	:= %0048;
CTSTAT0	:= %004A;
CTRESET	:= %004E;

MOVED	:= %F800;		// this program, and below it its stack
LOAD	:= %0000;		// the boot program

.code
start:
	ld	r0,#%4000
	ldctl	fcw,r0
	ld	r2,#MOVED
	lda	r1,begin
	ld	r0,#%007A		// last - begin
	ldirb	@r2,@r1,r0
	jp	MOVED

// from here on only relative addresses
begin:
	ld	r15,#MOVED
retry:
	calr	wait
	ld	r0,#%0003
	calr	command
	ld	r0,#%000A
	calr	command
	ld	r0,#%000B
	calr	command
	ld	r0,#%000F
	calr	command
	ld	r0,#%000E
	calr	command
	ldk	r0,#0
	out	CTRESET,r0
	ld	r0,#%0009
	calr	command
	in	r0,CTSTAT0
	bit	r0,#0
	jr	ne,retry
	ld	r0,#%0106		// over one file: this program
	calr	command
	ld	r0,#LOAD
	out	CTADRL,r0
	ldk	r0,#0
	out	CTADRH,r0
read:					// 16k at a time, to the end of the file; the controller counts the address on
	ld	r0,#%4000
	out	CTCNT,r0
	ld	r0,#%0001
	calr	command
	in	r0,CTSTAT0
	bit	r0,#1
	jr	eq,read
	jp	LOAD

// command r0 to the controller, and wait for its end
command:
	out	CTCMD,r0
wait:
	ld	r0,#%012C
delay:
	djnz	r0,delay
busy:
	in	r0,CTIV
	bit	r0,#9
	jr	ne,busy
	ret
last:
