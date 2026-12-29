.TH KILLALL M WEGA
.ad
.fi
.SH NAME
killall \- Beenden aller aktiven Prozesse
.SH SYNTAX
.B /etc/killall
[ \fIsignal\fR ]
.SH BESCHREIBUNG
.B Killall
sendet allen Prozessen das Signal
.I signal
(siehe
.BR kill (1)),
Standard ist 9. Ausgenommen sind die ersten zwei Prozesse des
Systems (Swapper und
.BR init (M))
und die Prozesse der eigenen Prozessgruppe.
.PP
Das Programm wird vor dem Anhalten des Systems von /etc/rc benutzt,
um alle Prozesse mit geoeffneten Dateien zu beenden, damit die
Dateisysteme mit
umount (siehe
.BR mount (M))
geloest werden koennen.
.SH DATEIEN
/etc/rc
.br
/dev/kmem	Prozesstabelle
.SH SIEHE AUCH
kill(1), ps(1), signal(2), rc(M), down(M).
