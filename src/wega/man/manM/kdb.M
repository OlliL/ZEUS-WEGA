.TH KDB M WEGA
.ad
.fi
.SH NAME
kdb \- Ein- und Ausschalten des Kerndebuggers
.SH SYNTAX
.B kdb
[
.BR y | on | n | off
]
.SH BESCHREIBUNG
.B Kdb
schaltet mit dem Argument
.B y
oder
.B on
den Debugger im Kern des Betriebssystems ein, mit
.B n
oder
.B off
aus. Dazu wird die Variable
.I kdebug
des Kerns auf 1 oder 0 gesetzt.
Ohne Argument wird der aktuelle Zustand ausgegeben.
.PP
Nur der Superuser kann den Zustand aendern.
.SH DATEIEN
/dev/kmem	Speicher des Kerns
.br
/wega	Symboltabelle des Kerns
.SH DIAGNOSTIK
Der Exitstatus ist 0, wenn der Debugger eingeschaltet ist, 1, wenn er
ausgeschaltet ist, und 2 bei einem Fehler. Enthaelt der Kern keinen
Debugger, wird "no namelist" ausgegeben. Andere Werte von
.I kdebug
als 0 und 1 gelten als Fehler.
