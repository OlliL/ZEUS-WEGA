.TH UUSUB M WEGA
.ad
.fi
.SH NAME
uusub \- Ueberwachung eines uucp-Netzes
.SH SYNTAX
.B /usr/lib/uucp/uusub
.I options
.SH BESCHREIBUNG
.B Uusub
definiert ein Teilnetz von Systemen, die ueber
.BR uucp (1)
gekoppelt sind, und ueberwacht die Verbindungen und den
Datenverkehr mit diesen Systemen.
.SH OPTIONEN
Die Optionen
.BR \-a ,
.B \-d
und
.B \-f
sind dem Nutzer
.B uucp
vorbehalten.
.TP 8
.BI \-a sys
Nimmt das System
.I sys
in das Teilnetz auf.
.TP
.BI \-c sys
Stellt eine Verbindung zum System
.I sys
her; bei
.B all
nacheinander zu allen Systemen des Teilnetzes.
.TP
.BI \-d sys
Entfernt das System
.I sys
aus dem Teilnetz.
.TP
.B \-f
Setzt die Verbindungsstatistik auf Null zurueck.
.TP
.B \-l
Ausgabe der Verbindungsstatistik.
.TP
.B \-r
Ausgabe der Statistik des Datenverkehrs.
.TP
.BI \-u hour
Ermittelt die Statistik des Datenverkehrs der letzten
.I hour
Stunden.
.SH AUSGABE
Die Verbindungsstatistik enthaelt fuer jedes System:
.PD 0
.TP 16
sysname
Name des Systems
.TP
#call
Anzahl der Verbindungsversuche seit dem letzten Aufruf mit
.B \-f
.TP
#ok
Anzahl der erfolgreichen Verbindungen
.TP
latest-oktime
Zeitpunkt der letzten erfolgreichen Verbindung
.TP
#noacu
erfolglos, da kein Geraet frei war
.TP
#login
erfolglos, da das Login fehlschlug
.TP
#nack
erfolglos, da das System nicht antwortete
.TP
#other
erfolglos aus anderen Gruenden
.PD
.PP
Die Statistik des Datenverkehrs enthaelt fuer jedes System die Anzahl
der gesendeten Dateien (sfile) und Bytes (sbyte) sowie der empfangenen
Dateien (rfile) und Bytes (rbyte) in dem Zeitraum, der beim letzten
Aufruf mit
.B \-u
angegeben wurde.
.SH BEISPIELE
.IP
/usr/lib/uucp/uusub \-c all \-u 24
.PP
wird typisch einmal am Tag von
.BR cron (M)
gestartet.
.SH DATEIEN
/usr/spool/uucp/SYSLOG     Protokoll der Uebertragungen
.br
/usr/lib/uucp/L_sub        Verbindungsstatistik
.br
/usr/lib/uucp/R_sub        Statistik des Datenverkehrs
.SH SIEHE AUCH
uucp(1),
uustat(1).
