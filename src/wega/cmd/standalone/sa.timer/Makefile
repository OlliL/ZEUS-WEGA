# sa.timer: shows and sets the clock module (U130 or RTC-72421). What reads the clocks is the source of the kernel, ../../../uts/dev/clock.
# Compiled and linked as the other sa.* programs (../Makefile, which calls this one)

SHELL = /bin/sh

VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

AS = as
CC = cc
CFLAGS = -O
LD = ld
STRIP = strip
PREFIX = /

CLOCK = ../../../uts/dev/clock
BMISC_C = ../../../uts/conf/bmisc.c

OBJ = sa.timer.o u130set.o r421set.o gettime.o u130.o rtc72421.o sa.function.o sa.inout.o bmisc.o

all: sa.timer

sa.timer: $(OBJ)
	$(LD) -o $@ $(OBJ)

sa.timer.o: sa.timer.c $(CLOCK)/clock.h
	$(CC) $(CFLAGS) -c $(INC) sa.timer.c

u130set.o: u130set.c $(CLOCK)/clock.h
	$(CC) $(CFLAGS) -c $(INC) u130set.c

r421set.o: r421set.c $(CLOCK)/clock.h
	$(CC) $(CFLAGS) -c $(INC) r421set.c

gettime.o: $(CLOCK)/gettime.c $(CLOCK)/clock.h
	$(CC) $(CFLAGS) -c $(INC) $(CLOCK)/gettime.c

u130.o: $(CLOCK)/u130.c $(CLOCK)/clock.h
	$(CC) $(CFLAGS) -c $(INC) $(CLOCK)/u130.c

rtc72421.o: $(CLOCK)/rtc72421.c $(CLOCK)/clock.h
	$(CC) $(CFLAGS) -c $(INC) $(CLOCK)/rtc72421.c

sa.function.o: ../sa.function.s
	$(AS) -o $@ ../sa.function.s

sa.inout.o: ../sa.inout.s
	$(AS) -o $@ ../sa.inout.s

bmisc.o: $(BMISC_C)
	$(CC) $(CFLAGS) -c $(INC) $(BMISC_C)

install: sa.timer
	sh ../../../../mkdirs.sh $(PREFIX)
	cp sa.timer $(PREFIX)/sa.timer
	$(STRIP) $(PREFIX)/sa.timer
	chmod 400 $(PREFIX)/sa.timer

clean:
	rm -f $(OBJ) sa.timer

.PHONY: all install clean
