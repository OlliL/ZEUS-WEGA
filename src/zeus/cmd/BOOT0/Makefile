# zeus/cmd/BOOT0: the primary boot program of the installation tape of ZEUS 3.21 (file 0 of the tape); increment 272. The
# disk needs none: the monitor finds the boot program (../../uts/boot) in the file system. WEGA's: src/wega/cmd/BOOT0.
#
#   make                       build boot0.ct
#   make tape TAPE=dir         put it into dir as boot0 (host/tapes/mktape.py takes it from there)
#   make install               nothing: it is on the tape only
#   make clean                 remove the object and the image
#
# Without a header: 148 bytes, loaded to address 0.

SHELL = /bin/sh

CAS = casvx
LD = ldvx
STRIP = strip
TAPE = .

all: boot0.ct

boot0.ct.o: boot0.ct.s
	$(CAS) -u -o boot0.ct.o boot0.ct.s

boot0.ct: boot0.ct.o
	$(LD) -s -o boot0.ct boot0.ct.o
	$(STRIP) -h boot0.ct

tape: boot0.ct
	cp boot0.ct $(TAPE)/boot0

install:

clean:
	rm -f boot0.ct boot0.ct.o

.PHONY: all tape install clean
