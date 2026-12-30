/*-
 * Copyright (c) 2009 Oliver Lehmann <oliver@FreeBSD.org>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

/* r421set.c: sets the clock module with the RTC-72421 of Epson. Every function: 0: the clock does not answer */

#include "../../../uts/dev/clock/clock.h"

/* two digits from register n on */
static
wr2(n, v)
register n, v;
{
	outb(R421REG(n), v%10);
	outb(R421REG(n+1), v/10);
}

/* after the loss of the battery all registers are undefined, and a time that was never started stands: the mode with 24 hours, 0 o'clock on 1.1.1980 */
static int
init()
{
	if ((inb(R421REG(R421F)) & 017) == R42124H)
		return(1);
	outb(R421REG(R421F), R42124H);		/* it runs, else it stays busy */
	if (r421hld() == 0)
		return(0);
	outb(R421REG(R421F), R42124H|R421STOP|R421RST);
	wr2(R421SEC, 0);
	wr2(R421MIN, 0);
	wr2(R421HOUR, 0);
	wr2(R421DAY, 1);
	wr2(R421MON, 1);
	wr2(R421YEAR, 80);
	outb(R421REG(R421WDAY), 2);
	r421rel();
	outb(R421REG(R421F), R42124H);
	return(1);
}

/* the date (year 0 to 99); the time runs on */
int
r421dat(year, month, day)
register year, month, day;
{
	if (init() == 0 || r421hld() == 0)
		return(0);
	wr2(R421DAY, day);
	wr2(R421MON, month);
	wr2(R421YEAR, year);
	outb(R421REG(R421WDAY), (int)((clksec(year, month, day, 0, 0, 0)/86400L + 4) % 7));	/* 1.1.1970: a Thursday */
	r421rel();
	return(1);
}

/* the time; it stands until r421go() */
int
r421tim(hour, mins)
register hour, mins;
{
	if (init() == 0 || r421hld() == 0)
		return(0);
	outb(R421REG(R421F), R42124H|R421STOP|R421RST);
	wr2(R421SEC, 0);
	wr2(R421MIN, mins);
	wr2(R421HOUR, hour);
	r421rel();
	return(1);
}

r421go()
{
	outb(R421REG(R421F), R42124H);
}
