.po 1i
.TH SYSGEN M Zilog
.V 08/15/84 17:42:30
.\" @[$]sysgen.M	1.8	08/15/84 17:42:31 - Zilog Inc.
.ad
.fi
.SH NAME
sysgen  \-  generate a ZEUS kernel                 
.SH SYNOPSIS
.B sysgen 
[\fB-n\fR] [\fB-f\fR
.I file] [
.B -d
.I {11 11P 21 21P 31 31P}]
.SH DESCRIPTION
.B Sysgen 
is a ZEUS kernel generation utility. 
.B Sysgen
allows a user to interactively modify certain kernel
parameters,
configure up to four disk drives, include user
written device drivers, add line printers and tape drives into the ZEUS
kernel that is generated.
This is a system administrator's function that is outlined in
more detail in the ZEUS Administrator Manual.
The resulting kernel file is named zeus unless the 
.B -f
option is used.
.PP
The question about the network (TCP/IP) comes only when the package net is installed (see
.IR package (M));
it decides whether the kernel gets the network:
the kernel is then linked with the modules of /z/net and is about 110 Kbytes larger.
It is made there too, as /z/net/zeus, unless
.B -f
names another file: /usr has no room for it.
With the
.B -n
option the network is taken without the question, also together with
.B -d ,
which leaves it out otherwise.
The Intelligent TTY protocol of the ICP 8/02 does not go together with the network;
your own device drivers for terminals must be compiled with -DINET for such a kernel.
.PP
The
.B -d
option tells
.B sysgen
to use default answers to all the questions
normally asked.  The 
.B -d 11
option is used for the Model 11; the
.B -d 11P
option is for the Model 11 Plus.  The
.B -d 21
option is used for the Model 21; the
.B -d 21P
option is for the Model 21 Plus.  The
.B -d 31
option is used for the Model 31, and the
.B -d 31P
is for the Model 31 Plus.
.SH FILES
/etc/sysgen 
.br
/usr/sys/conf/z.c
.br
/usr/sys/conf/ver.c+
.br
/usr/sys/h/sysparm.h
.br
/z/net
.SH DIAGNOSTICS  
The user must have write permission in /usr/sys/conf.
.SH SEE ALSO
ZEUS Administrator Manual
