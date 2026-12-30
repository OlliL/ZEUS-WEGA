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

/* rtc72421.c: the clock module with the RTC-72421 of Epson: is it there, what time is it */

#include "clock.h"

/*
 * The register E takes what is written to it, an open bus does not. Not the register F: a change of its bit R42124H can destroy the date and
 * the hour of the running clock
 */
int
r421fnd()
{
	outb(R421REG(R421E), 015);
	if ((inb(R421REG(R421E)) & 017) != 015)
		return(0);
	outb(R421REG(R421E), R421MASK);
	return((inb(R421REG(R421E)) & 017) == R421MASK);
}

/* the digits stand still until r421rel(), which must come within a second; 0: the clock does not answer (its quartz stands) */
int
r421hld()
{
	register n;

	for (n = 0; n < 1000; n++) {
		outb(R421REG(R421D), R421IRQF|R421HOLD);
		if ((inb(R421REG(R421D)) & R421BUSY) == 0)
			return(1);
		r421rel();
	}
	return(0);
}

r421rel()
{
	outb(R421REG(R421D), R421IRQF);
}

/* two digits from register n on; -1: no number */
static int
rd2(n)
register n;
{
	register d1, d2;

	d1 = inb(R421REG(n)) & 017;
	d2 = inb(R421REG(n+1)) & 017;
	if (d1 > 9 || d2 > 9)
		return(-1);
	return(d1 + d2*10);
}

/* a clock that is stopped or not in the mode with 24 hours was never set, or lost its battery */
long
r421get()
{
	int year, month, day, hour, mins, secs;

	if ((inb(R421REG(R421F)) & 017) != R42124H || r421hld() == 0)
		return(0L);
	secs = rd2(R421SEC);
	mins = rd2(R421MIN);
	hour = rd2(R421HOUR);
	day = rd2(R421DAY);
	month = rd2(R421MON);
	year = rd2(R421YEAR);
	r421rel();
	return(clksec(year, month, day, hour, mins, secs));
}
