.TH FF M WEGA
.ad
.fi
.SH NAME
f\&f \- Dateinamen und Angaben zu den Dateien eines Dateisystems
.SH SYNTAX
.B /etc/f\&f
[ \fIoptions\fR ] \fIspecial\fR
.SH BESCHREIBUNG
.B Ff
liest die I-Liste und die Directorys des Dateisystems auf der
Geraetedatei
.I special
und gibt die Pfadnamen der Dateien aus, die den Auswahlkriterien
entsprechen. Weitere Angaben werden mit den Optionen ausgewaehlt.
Die Ausgabe ist nach Inode-Nummern geordnet, die Felder sind durch
Tabulatoren getrennt. Im Standardfall hat eine Zeile die Form
.sp
.RS
\fIPfadname  Inode-Nummer\fR
.RE
.sp
und mit allen Angaben die Form
.sp
.RS
\fIPfadname  Inode-Nummer  Groesse  Eigner\fR
.RE
.PP
In den folgenden Optionen ist
.I n
eine Dezimalzahl von Tagen zu 24 Stunden.
.BI + n
bedeutet mehr als
.IR n ,
.BI \- n
weniger als
.I n
und
.I n
genau
.I n
Tage.
.SH OPTIONEN
.TP 10
.B \-I
Die Inode-Nummer wird nicht ausgegeben.
.TP
.B \-l
Zusaetzlich werden alle Pfadnamen der Dateien mit mehreren
Links aufgelistet.
.TP
.BI \-p " prefix"
.I Prefix
wird jedem Pfadnamen vorangestellt (Standard ist ein Punkt).
.TP
.B \-s
Die Dateigroesse in Bytes wird ausgegeben.
.TP
.B \-u
Der Login-Name des Eigners wird ausgegeben.
.TP
.BI \-a " n"
Dateien, auf die vor
.I n
Tagen zugegriffen wurde.
.TP
.BI \-m " n"
Dateien, die vor
.I n
Tagen geaendert wurden.
.TP
.BI \-c " n"
Dateien, deren Inode vor
.I n
Tagen geaendert wurde.
.TP
.BI \-n " file"
Dateien, die nach der Datei
.I file
geaendert wurden.
.TP
.BI \-i " inode-list"
Nur die Dateien mit den angegebenen Inode-Nummern (durch Kommas
getrennt).
.SH BEISPIELE
Namen aller Dateien eines Dateisystems:
.sp
.RS
f\&f \-I /dev/root
.RE
.sp
Verzeichnis der Dateien, die in den letzten 24 Stunden geaendert wurden:
.sp
.RS
f\&f \-m \-1 /dev/usr > /tmp/liste
.RE
.sp
Pfadnamen der Inodes 451 und 76:
.sp
.RS
f\&f \-i 451,76 /dev/md1
.RE
.SH SIEHE AUCH
find(1), ncheck(M).
.SH EINSCHRAENKUNGEN
Fuer eine Datei mit mehreren Links wird ohne die Option
.B \-l
nur ein Pfadname ausgegeben. Fuer die mit
.B \-l
zusaetzlich ausgegebenen Namen gelten die Auswahlkriterien nicht.
.PP
Bei sehr grossen Dateisystemen kann der Speicher nicht ausreichen.
