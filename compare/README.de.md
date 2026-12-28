# `compare/` – alles, was wir über ein Programm wissen, außer seinem Quelltext

*(English version: [README.md](README.md))*

Dieser Baum enthält ZEUS 3.3 und WEGA 3.3, das UNIX des Zilog System 8000 und des DDR-Rechners P8000. Die Quellen liegen in `src/`. Dieses Verzeichnis, `compare/`, enthält alles andere,
was zu einem Programm gehört: wie es getestet wird, was bei der Rekonstruktion herausgefunden wurde (bis Release 3.21 waren die nachgebauten Programme **Byte für Byte identisch** mit den Originalen)
und wie sein Quelltext mit UNIX System III zusammenhängt.

`src/` muss ein sauberer Quellbaum bleiben, den man auf eine echte Maschine kopieren und dort bauen könnte. Deshalb liegt nichts von dem Material hier neben den Quellen.

Diese Datei erklärt, was man hier findet, und am ausführlichsten, wie der **Korpus** funktioniert und wie man selbst
einen schreibt.

---

## Inhalt

1. [Was in diesem Verzeichnis liegt](#1-was-in-diesem-verzeichnis-liegt)
2. [Befunde: `findings.json`, `FINDINGS.md`, `SYSIII.md`](#2-befunde-findingsjson-findingsmd-sysiiimd)
3. [`progcfg.py`: Einstellungen der Rekonstruktionswerkzeuge](#3-progcfgpy-einstellungen-der-rekonstruktionswerkzeuge)
4. [Der Korpus: die Idee](#4-der-korpus-die-idee)
5. [Einen Korpus laufen lassen](#5-einen-korpus-laufen-lassen)
6. [Wie ein Fall abläuft, Schritt für Schritt](#6-wie-ein-fall-abläuft-schritt-für-schritt)
7. [Drei Arten, Fälle zu schreiben](#7-drei-arten-fälle-zu-schreiben)
8. [Referenz: die Falldatei](#8-referenz-die-falldatei)
9. [Referenz: `corpus.py`](#9-referenz-corpuspy)
10. [Anleitung: ein Korpus von Grund auf](#10-anleitung-ein-korpus-von-grund-auf)
11. [Gute Fälle schreiben](#11-gute-fälle-schreiben)
12. [Was der Emulator kann und was nicht](#12-was-der-emulator-kann-und-was-nicht)
13. [Fehlersuche](#13-fehlersuche)
14. [Begriffe](#14-begriffe)

---

## 1. Was in diesem Verzeichnis liegt

Es gibt ein Unterverzeichnis pro Programm (oder pro Gruppe von Programmen, die sich einen Korpus teilen). Der Name ist
der Name des Programms: `compare/tar/` gehört zu `/bin/tar`, `compare/cpp/` zu `/lib/cpp`. Auch ein Programm, das in
`src/common/cmd` nur aus einer Quelldatei besteht (wie `rm.c`), hat hier ein eigenes Verzeichnis.

| Datei oder Verzeichnis | Was es ist | Geschrieben von |
|---|---|---|
| `corpus.py` | Die Definition des Korpus des Programms: welches Programm, auf welchen Systemen, welche Fälle. | Hand |
| `expected.txt` | Die aufgezeichneten Ergebnisse aller seiner Fälle, vollständig. | `corpus.sh record` |
| `tests.txt` | Fälle als Blöcke einer einzigen Textdatei (dc, rm, rmdir, mv, tar). | Hand |
| `cases/FALL/` | Fälle als je ein Verzeichnis: eine Datei `case` und die Startdateien in `in/` (ar). | Hand |
| `fixtures.py`, `tree.py`, `test/`, `link/`, `cmdlines.txt` | Material, aus dem ein Korpus seine Fälle macht: Testprogramme, Objektdateien, Kommandozeilen. | Hand |
| `findings.json` | Pro Funktion des Programms: wo sie im Original liegt und ob unsere übersetzte Funktion identisch ist. | Werkzeuge + Hand |
| `FINDINGS.md` | Ein lesbarer Bericht, erzeugt aus `findings.json`. | erzeugt |
| `SYSIII.md` | Wie der WEGA-Quelltext mit dem System-III-Quelltext zusammenhängt, aus dem er entstand. | Hand |
| `progcfg.py` | Einstellungen der Rekonstruktionswerkzeuge in `host/recon/` (Adressen, Module, Compiler). | Hand |
| `NOTES.md`, `HANDOFF.md`, `MODULES`, `ADDRESSES`, `DATA` | Arbeitsnotizen einer langen Rekonstruktion (popt, cas). | Hand |

Zu keinem einzelnen Programm gehören:

- **`CORPORA`** – die Liste der Programme, deren Korpus `checkall` ausführt, die langsamsten zuerst. Ein neuer Korpus kommt durch eine Zeile hier dazu; nichts wird automatisch gefunden.
- **`objects/`** – die Testobjekte, Archive, Bibliotheken und kleinen Programme, mit denen die Korpora arbeiten (`out/`), mit ihren Quellen und `make.sh ROOT`, das alle neu macht. Sie wurden einmal gemacht und
  bleiben so, damit eine Änderung des Compilers oder der libc nicht die Eingaben von `nm`, `ld` oder `ar` ändert.
- **`compiler/`** – die Eingaben der Compilerpässe und Assembler: Quellen, geschrieben und erzeugt, um die Zweige der Pässe zu erreichen (`tools/`: wie sie gefunden wurden), der Zwischencode, den nur ein
  Generator macht, und `passes.py`, das daraus die Fälle macht. Eine Datei `loops` nennt die Läufe, die nie enden.
- **`binutils/tree.py`** – ein gemeinsamer Helfer der Korpora von `size`, `strip`, `nm` und `ranlib`.

Kein Korpus liest eine Quelle aus `src/` oder eine Datei eines Originalsystems.

---

## 2. Befunde: `findings.json`, `FINDINGS.md`, `SYSIII.md`

Ein Programm zu rekonstruieren heißt, C-Quelltext zu schreiben, den der *alte* Compiler seiner Zeit in genau den
Original-Maschinencode übersetzt. Solange diese Arbeit läuft, muss man Funktion für Funktion wissen, wie weit man ist.

**`findings.json`** hat einen Eintrag pro Funktion des Programms:

```json
"iputb": { "file": "ifile.c", "orig": "0x0042", "status": "exact" }
```

- `file` – die Quelldatei, in der die Funktion steht,
- `orig` – ihre Adresse im Original-Binary,
- `status` – `exact` (unsere übersetzte Funktion ist identisch, Sprung- und Aufrufziele eingeschlossen), `masked`
  (identisch bis auf einen bekannten Unterschied des alten Assemblers, `call` gegen `calr`) oder `open` (noch
  verschieden),
- `note` – nur wenn es etwas Besonderes zu wissen gibt: ein geratener Name, toter Code, eine ungewöhnliche Quellform.

Der Kopf der Datei sagt, mit welchem Compiler und welchem Vergleich gemessen wurde und bei welchem Commit. Den Status
schreibt `host/recon/findings.py`; die Notizen werden von Hand geschrieben.

**`FINDINGS.md`** wird aus `findings.json` erzeugt (`host/recon/findings.py NAME`). Nie von Hand ändern.

**`SYSIII.md`** vergleicht den WEGA-Quelltext mit dem System-III-Quelltext, von dem er abstammt (und mit den
Plexus-Quellen, einem verwandten Z8000-UNIX): wie viele Zeilen gleich sind, was WEGA hinzugefügt hat und wo der
Quelltext eine ungewöhnliche Form annehmen musste, damit die Original-Bytes herauskommen.

Fehler, die in einem Originalprogramm gefunden werden, stehen *nicht* hier. Sie kommen in eine zentrale Tabelle,
„Bugs and quirks of the originals", in `host/KNOWLEDGE.md`.

---

## 3. `progcfg.py`: Einstellungen der Rekonstruktionswerkzeuge

Die Werkzeuge in `host/recon/` (Disassemblieren, Vergleich Funktion für Funktion, Modelle der alten Compiler) nehmen ein
Programm beim Namen und lesen seine `progcfg.py`: den Pfad des Originals, wo sein eigener Code endet und die Bibliothek
beginnt, die Liste der Module in Linkreihenfolge, welcher Compiler es gebaut hat. `host/recon/README.md` erklärt die
Felder. Der Korpus benutzt diese Datei **nicht**; er hat seine eigene `corpus.py`.

---

## 4. Der Korpus: die Idee

Der Korpus beantwortet eine Frage: **Tut das Programm noch das, was es tat?** Seine Fälle wurden gegen die Originale von ZEUS 3.21 und WEGA 3.1 geschrieben, die im Emulator `host/z8k-emu/z8k-emu` neben den
nachgebauten Programmen liefen, bis jeder Unterschied behoben oder erklärt war (Inkremente 110 bis 300). Dann wurden die Ergebnisse unserer Programme **aufgezeichnet**: `expected.txt` enthält für jeden Fall, was
jeder Schritt ausgibt, seinen Exit-Status und jede hinterlassene Datei mit ihrem Inhalt. Seitdem wird kein Original mehr gebraucht.

Ein Lauf vergleicht:

- das **native** Programm, gebaut aus `src/`, im Root seines Systems im Emulator, mit dem aufgezeichneten Ergebnis;
- das **Host**-Programm (die C99-Portierungen der Compilerkette, `host/`), wo es eines gibt, mit dem nativen auf demselben Fall. Ein Fehler, den beide haben, zeigt sich gegen die Aufzeichnung, ein Fehler von
  einem der beiden zwischen ihnen.

Ein aufgezeichnetes Ergebnis wird nur für eine gewollte Änderung geändert, mit ihrem Grund und ihrem Issue im Commit (HOWTO_reconstruct.md, V33-7): `git diff` von `expected.txt` zeigt genau, was der Benutzer sehen wird.

`SYSTEMS` in `corpus.py` nennt die Systeme des Korpus (`('zeus', 'wega')` oder eines davon); `system: NAME ...` eines Falls wählt daraus. Was auf beiden gleich ist, steht einmal in `expected.txt` (`== FALL`), sonst
je System (`== FALL (zeus)`).

### Ein Fall

Ein **Fall** ist ein kleiner, in sich geschlossener Test: ein Verzeichnis mit Startdateien und eine Liste von
**Schritten**. Ein Schritt startet ein Programm mit Argumenten. Beispiel (der Fall `mv-dir` von mv):

```
-- d1/f                  ← eine Startdatei d1/f (leer)
-- case
step: mv d1 d2           ← mv ausführen
expect: missing d1       ← was danach gelten muss
expect: file d2/f contains ''
expect: exit 0
```

---

## 5. Einen Korpus laufen lassen

Die Programme laufen in einem **Root**, dem installierten Baum ihres Systems. `make -C host checkall NAME=33` lässt beide in seinem Verzeichnis liegen; ein Link macht sie zum Standard:

```sh
ln -s /tmp/wega_check.33/root.zeus tmp/root.zeus
ln -s /tmp/wega_check.33/root.wega tmp/root.wega
```

(oder `python3 host/tools/mkroot.py INSTALL zeus OUT` aus irgendeinem Installationsbaum; `SHIP_ZEUS`, `SHIP_WEGA` nennen andere). Dann:

```sh
host/tools/corpus.sh tar            # der Korpus von tar
host/tools/corpus.sh -f slash rm    # nur die Fälle, deren Name „slash" enthält
host/tools/corpus.sh                # jeder Korpus aus compare/CORPORA
```

Ein geändertes Programm kommt durch sein install-Ziel in den Root (`make install PREFIX=ROOT` in seinem Verzeichnis, mit den Werkzeugen von `make -C host wbin`).

```
yacc: 36 of 36 as recorded, 18 cases on the host too, 6 s
```

Ein Unterschied wird als Diff zwischen dem aufgezeichneten Ergebnis (`-`) und dem jetzigen (`+`) gezeigt; `HOST differs from native` ist einer zwischen den beiden Programmen. Exit-Status 1, wenn es einen gibt.

### Aufzeichnen

```sh
host/tools/corpus.sh record -f slash rm     # diese Fälle, die anderen bleiben
git diff compare/rm/expected.txt
```

Jeder Fall läuft zweimal; einer mit zwei verschiedenen Ergebnissen wird als `UNSTABLE` gemeldet und muss repariert werden. Ergebnisse ansehen, ohne die aufgezeichneten anzufassen, etwa beim Schreiben von Fällen:
`REFDIR=/tmp/x host/tools/corpus.sh record rm` schreibt `/tmp/x/rm.txt`.

### Optionen und Umgebung

| Option / Variable | Bedeutung |
|---|---|
| `-s zeus`, `-s wega` | nur dieses System |
| `-f TEXT` | nur Fälle, deren Name TEXT enthält |
| `-v` | der ganze Unterschied, nicht nur die ersten Zeilen |
| `-n` | ohne das Host-Programm |
| `SHIP_ZEUS`, `SHIP_WEGA` | die Roots (Standard `tmp/root.zeus`, `tmp/root.wega`) |
| `JOBS`, `CORPORA` | wie viele Fälle eines Korpus, wie viele Korpora gleichzeitig laufen |
| `CORPUS_TMP` | wohin die Arbeitsverzeichnisse kommen (Standard: ein Verzeichnis in `/dev/shm`) |
| `CORPUS_KEEP=DIR` | wo nativ und Host verschieden sind: was beide hinterlassen und ausgegeben haben, bleibt unter DIR |
| `REFDIR=DIR` | `DIR/NAME.txt` statt `compare/NAME/expected.txt` |

Das Format von `expected.txt` beschreibt der Kopfkommentar von `host/recon/corpusref.py`. Alles steht vollständig darin, Binärdateien als Hexdump; nur was sich wiederholt, steht einmal da.

---

## 6. Wie ein Fall abläuft, Schritt für Schritt

Wer das kennt, versteht jede Meldung des Runners.

1. **Startdateien.** Die Startdateien des Falls werden in ein frisches Verzeichnis kopiert, `CORPUS_TMP/.../prog/FALL.0`, für das Host-Programm `.../host/FALL.0`: Verzeichnisse **gleicher Länge und gleichen
   Namens**, damit ein Programm, das sein Arbeitsverzeichnis ausgibt oder speichert, überall dieselben Bytes liefert.
2. **Die Schritte laufen der Reihe nach**, jeder in diesem Verzeichnis, mit `umask 022`:
   - `step: PROG ARGS` – `z8k-emu -r ROOT -0 PROG /PFAD ARGS` (z. B. `/bin/tar`), beim Host-Programm das Linux-Binary direkt. `argv[0]` ist das Wort, wie es dasteht (`-0`).
   - `step: ANDERES ARGS` (ein Programm, das nicht getestet wird, z. B. `step: ls -l`) – `/bin/ANDERES` des Roots, auf beiden Seiten: ein Werkzeug des Falls.
   - `host: ZEILE` – eine Zeile der Linux-Shell (`sh -c`), zur Vorbereitung: Dateien anlegen, Zeiten und Rechte setzen.
3. **Festgehalten** wird pro Schritt: stdout, dann stderr (markiert mit `-- stderr`) und der Exit-Status. Nach dem letzten Schritt: jeder Eintrag des Verzeichnisses (Typ, Rechte, Inhalt, Linkzahl – nicht Besitzer
   und Zeiten) und jede Datei, die der Fall in den Root geschrieben hat: der Emulator hält sie in einer Schicht des Falls, der Root selbst ändert sich nie. Ein Schreibzugriff in den Root, den der Fall nicht angibt,
   lässt ihn scheitern (`ROOT_WRITES`, Abschnitt 8).
4. **Erwartungen** (`expect:`-Zeilen) werden bei jedem Lauf des nativen Programms geprüft.
5. **Verglichen** wird mit `expected.txt`, und das Host-Programm mit dem nativen.

---

## 7. Drei Arten, Fälle zu schreiben

Alle drei ergeben dieselbe Art von Fall; man wählt, was zum Programm passt.

### a) `tests.txt`: viele kleine Fälle in einer Datei (empfohlen für Kommandos)

Benutzt von dc, rm, rmdir, mv, tar. Eine Textdatei, ein Block pro Fall. Das Format liest `host/recon/casefile.py`.

```
== interactive
# man: -i asks for every file; a line starting with y removes it
-- a
-- b
-- answers
y
n
-- case
step: rm -i a b
stdin: answers
expect: output is 'a: b: '
expect: missing a
expect: file b contains ''
```

Regeln eines Blocks:

- `== NAME` beginnt einen Fall. Namen kurz halten (sie werden zu Verzeichnisnamen).
- Die Zeilen nach `== NAME` bis zur ersten `-- `-Zeile sind die Standard-Eingabedatei (`t.in`, oder was der Korpus
  sagt, z. B. `t.dc` bei dc). Die meisten Fälle benutzen stattdessen benannte Dateien.
- `-- DATEI` – die folgenden Zeilen sind die Datei DATEI (ein Pfad wie `d/sub/f` legt die Verzeichnisse an). Ein
  `-- DATEI` ohne Zeilen ist eine leere Datei.
- `-- case` – die folgenden Zeilen sind Zeilen der Falldatei (Abschnitt 8): `host:`, `step:`, `stdin:`, `expect:` …
- `-- expect` – die folgenden Zeilen sind die **genaue** gesamte Ausgabe des letzten Schritts (wird zu
  `expect: output is …`).
- Eine Zeile, die mit `#` beginnt, ist ein Kommentar von `tests.txt` (dc selbst kennt keine Kommentare).
- `\ooo` in einer Dateizeile ist das Byte mit diesem Oktalwert. Damit schreibt man Bytes, die ein Editor verlieren
  würde: `\040` für ein Leerzeichen am Zeilenende, `\011` für einen Tabulator, `\344` für ein Byte über 127.
- Ohne jeden `step:` wird der Standardschritt des Korpus angehängt.

Die `corpus.py` eines solchen Korpus ist winzig (die vollständige von rmdir):

```python
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'rmdir'
ORIG = 'bin/rmdir'
PROG = 'rmdir'
SYSTEMS = ('zeus', 'wega')	# die Systeme des Korpus (system: eines Falls wählt daraus)
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'rmdir t.in')
```

### b) `cases/FALL/`: ein Verzeichnis pro Fall

Benutzt von ar. Gut, wenn ein Fall echte binäre Startdateien braucht (die kommen nach `cases/FALL/in/`) oder sehr lang
ist.

```
compare/ar/cases/libc.a/case
```
```
# ar: the table of contents of a libc.a
host: cp $CORPUS_OBJECTS/ns/libc.a .
step: ar tv libc.a
variant:
variant: TZ=MET-1MEST
variant: TZ=PST8PDT
expect: exit 0
expect: output contains doprnt.o
```

Der Runner findet diese Verzeichnisse selbst; `corpus.py` braucht dafür kein `generate()`.

### c) Ein Generator in `corpus.py`

Benutzt von den Compilerpässen, den Linkern, cas. Eine Funktion `generate(g)` liefert Fälle: `g.case(src, prep, text, name=NAME)`; `prep(src, verzeichnis)` ist eine Python-Funktion, die die Startdateien in das
Verzeichnis legt, `text` die Falldatei. `host/recon/casefile.py` hat, was die meisten brauchen: `casefile.objects({...})` (Dateien aus `compare/objects/out`), `casefile.one(g, NAME, DATEIEN, ZEILEN)`,
`casefile.Tree(VERZEICHNIS, DATEIEN)` (ein ganzes Verzeichnis von Testobjekten); in `tests.txt` tun das die Zeilen `-- DATEI < OBJEKT` und `== object DATEI < OBJEKT`. In `host:`-Zeilen ist `$CORPUS_OBJECTS`
das Verzeichnis `compare/objects/out`. Die Pässe der Compiler nehmen alle ihre Fälle aus `compare/compiler/passes.py`:

```python
NAME = 'gopt'
ORIG = 'lib/gopt'
PROG = 'gopt'
CANDIDATES = {'host': 'host/cc/gopt/gopt'}

def generate(g):
    return passes.generate(g, PROG)
```

```
step: popt $V in.s out.s
variant:
variant: -l
variant: -d
```

`$V` wird durch die Wörter der Variantenzeile ersetzt (eine leere `variant:`-Zeile heißt: keine Wörter).

---

## 8. Referenz: die Falldatei

Ein Feld pro Zeile; eine Zeile, die mit `#` beginnt, ist ein Kommentar.

| Feld | Bedeutung |
|---|---|
| `step: WÖRTER` | Ein WEGA-Programm im Emulator ausführen. Die Wörter werden wie von einer Shell getrennt (Anführungszeichen wirken), aber es gibt **keine Shell**: kein `>`, `|`, `;`, `$(...)`. Ein Wort mit `*`, `?`, `[` wird im Fallverzeichnis expandiert. `$V` sind die Wörter der Variante. Das erste Wort ist `PROG` (das getestete Programm) oder ein Name aus `ALIASES`; jedes andere erste Wort startet auf jeder Seite das originale `/bin/WORT`. |
| `stdin: DATEI` | Die Standardeingabe des vorigen Schritts (eine Datei des Fallverzeichnisses). Ohne sie ist stdin leer. |
| `env: NAME=WERT` | Umgebung des vorigen Schritts; vor dem ersten Schritt: jedes Schritts. |
| `host: ZEILE` | Eine Zeile der Linux-Shell zwischen den Schritten (`sh -c`): Vorbereitung, `chmod`, `touch -d`, `ln`. `$WEGA_ROOT` (der Root), `$WEGA_HOST` (`host/`) und `$CORPUS_OBJECTS` sind gesetzt. Auch ihre Ausgabe und ihr Exit-Status werden festgehalten. |
| `variant: NAME=WERT … WORT …` | Der Fall läuft einmal pro `variant:`-Zeile: `NAME=WERT`-Paare kommen in die Umgebung, andere Wörter nach `$V`. Keine `variant:`-Zeile: Der Fall läuft einmal. |
| `system: NAME …` | Die Systeme, auf denen der Fall läuft (`wega`, `zeus`); ohne die Zeile alle aus `SYSTEMS` in `corpus.py`. Ein Name, den der Korpus nicht nennt, ist ein Fehler. |
| `expect: exit N` | Der letzte Schritt endet mit Status N. |
| `expect: output contains TEXT` | Die Ausgabe irgendeines Schritts enthält TEXT (mit Leerzeichen in Anführungszeichen: `'unable to open'`). |
| `expect: output is TEXT` | Die gesamte Ausgabe des letzten Schritts ist TEXT (`\n` für Zeilenende). stderr steht hinter `-- stderr\n`. |
| `expect: file PFAD contains TEXT` | Die Datei existiert hinterher und enthält TEXT (`''`: sie existiert einfach). |
| `expect: file PFAD same-as ANDERE` | Zwei Dateien des Verzeichnisses sind gleich (oder `in/DATEI` eines handgeschriebenen Falls). |
| `expect: missing PFAD` | Die Datei ist hinterher weg. |
| `machine: console [keep]` | Das minimale Terminal: stdin und stdout jedes Schritts sind die Konsole (`isatty`, `ttyname` liefern `/dev/console`, die tty-ioctls funktionieren). Nötig für Programme, die nur an der Systemkonsole laufen (getud, putud, format). Ihre Einstellungen gehören einem Prozess; `keep`: dem Fall (jeder Prozess und Schritt sieht, was einer davon gesetzt hat: stty). |
| (corpus.py) `ROOT_COPY = ['etc/mnttab']` | Dateien des Baums, die ein Fall ändert: jeder Fall bekommt eine eigene Kopie in seiner Schicht über ROOT. Die Schicht wird verglichen (die Dateien als Gast-Pfade, `/etc/mnttab`), aber `expect: file` sieht nur das Fallverzeichnis: für eine Erwartung kopiert ein weiterer Schritt die Datei dorthin (`step: /bin/cp /etc/mnttab mt`). Eine `host:`-Zeile findet die Schicht unter `"$PWD.overlay"` (eine Datei ohne Schreibrecht: `host: chmod 444 "$PWD.overlay/etc/mnttab"` mit `machine: user 100 100`). Beispiel: `compare/setmnt`. |
| (corpus.py) `ROOT_WRITES = ['usr/spool/at/']` | Pfade des Baums (ein Verzeichnis mit `/` am Ende), die das Programm ohne eine Kopie des Falls schreiben darf. Jeder andere Schreibzugriff in den Baum (z8k-emu `Z8K_WRITELOG`), den der Fall nicht vor dem Schritt selbst in die Schicht gelegt hat (`ROOT_COPY`, `INSTALLED`, eine `host:`-Zeile, die nach `"$PWD.overlay"` schreibt) und der am Ende des Falls eine Änderung ist, lässt den Fall scheitern: „writes into the tree not declared". Eine Änderung ist eine neue Datei oder ein neues Verzeichnis, ein anderer Inhalt oder ein anderer Modus als im Baum, oder ein entfernter Name des Baums; eine temporäre Datei, die das Programm anlegt und wieder löscht (`/usr/tmp/clintNNN` von lint), ist keine. Ein Name des Baums, den der Fall nicht finden darf: ein leeres `"$PWD.overlay/DIR/.wh.NAME"` (ein Whiteout); `rm` in der Schicht blendet die Datei des Baums nicht aus. Ein Whiteout blendet nur die Datei des Baums aus, nicht eine Datei gleichen Namens in der Schicht: bei einer Datei aus `ROOT_COPY` (ihre Kopie liegt in der Schicht) muss der Fall die Kopie zusätzlich löschen, `rm "$PWD.overlay/DIR/NAME"` (`compare/cron`, no-table). |
| (corpus.py) `INSTALLED = True` | Das Programm wird auch aus Shells aufgerufen: auch das Host-Programm liegt an seinem Platz im Baum (`ORIG` und die Pfade von `ALIASES`) in einer Schicht über ROOT, die jeder Fall hat (z8k-emu `Z8K_OVERLAY`). Ein Shell-Skript startet `/bin/sh` mit `$0` = diesem Pfad, wie WEGAs sh. Was ein Fall in ein Verzeichnis der Schicht schreibt, bleibt in der Schicht (der Baum ändert sich nicht). |
| `machine: drive N DATEI [ro]` | Diskettenlaufwerk N (0..3) ist das Image DATEI im Fallverzeichnis (`ro`: für den 8-Bit-Teil schreibgeschützt): jedes `/dev/fd*`, `/dev/rfd*` dieses Laufwerks liest und schreibt es. Eine UDOS-Diskette macht `host: python3 $WEGA_HOST/tools/udosfs.py format DATEI` (gefüllt mit `udosfs.py put`). |
| `operator: [at 'TEXT'] [insert driveN DATEI] [type 'TEXT']` | (nach einem `step:`, beliebig viele, der Reihe nach) Was der Bediener tut, wenn TEXT in der Ausgabe des Schritts erschienen ist (nach dem Text der Aktion davor; ohne `at`: wenn der Schritt beginnt): legt die Diskette DATEI des Falls in Laufwerk N (sie bleibt für die nächsten Schritte darin), tippt TEXT auf die Standardeingabe (`\n` ein Zeilenende). Die Standardeingabe des Schritts bleibt bis zur letzten Aktion offen. Beispiel: `compare/tar/tests.txt`, die disks-Fälle (ein Archiv über zwei Disketten). |
| `machine: ud` | `/dev/ud` ist der 8-Bit-Teil des P8000 (`host/z8k-emu/models/ud8.py`) mit den Laufwerken des Falls; was er auf seiner eigenen Konsole ausgibt, steht am Ende des Protokolls als `8-bit console:`. Braucht `machine: console` (wie unter WEGA). |
| `machine: eprom DATEI TYP [board=N] [short] [busy=S]` | Der EPROM-Programmer hinter `/dev/ud` (braucht `machine: ud`): das EPROM vom TYP (`e2708` ... `e27512`) in seiner Fassung ist DATEI (gelöscht, alles FFH, angelegt, wenn sie fehlt); `board=1` die alte Karte, `board=2` die neue (Vorgabe); `short`: die Karte meldet einen Kurzschluss; `busy=S`: die Karte arbeitet bei jeder Anforderung S Sekunden, damit ein `signal:` das wartende Programm erreicht (Beispiel: `compare/pburn/tests.txt`, die Signal-Fälle). |
| `machine: device NAME BACKEND [excl] [console]` | Ein Gerät aus WEGAs `/dev` mit einem Backend des Emulators (`image:DATEI` im Fallverzeichnis, `host:`, `proc:`, `console`; `host/z8k-emu/README.md`). Die Platten: `md2` und `rmd2` sind eine Partition. |
| `machine: kernel`, `segment`, `ram`, `set`, `raw`, `proc`, `inode`, `file`, `text`, `tty`, `regs`, `dump` | Der Speicher der Maschine: die Tabellen des Kernels, wie der Fall sie beschreibt (`host/tools/mkmachine.py`: die Wörter jeder Art; die Layouts der Strukturen mit dem Compiler des Kernels gemessen, `kernel_layout.json`; die Symbole und die initialisierten Daten aus `/wega`). `/dev/mem`, `/dev/kmem` und die Swap-Partition lesen ihn, `dump DATEI` schreibt ihn als Crash-Dump ins Fallverzeichnis (`ps -k`, `pstat`). Beispiel: die Vorlage `dump` in `compare/ps/tests.txt`. Jede Maschine hat ihren Speicher (ohne eine solche Zeile die Kerneldaten aus `/wega`) und darin die lebende Prozesstabelle: die Gastprozesse des Laufs. |
| `machine: mount GERÄT VERZ` | Ein Dateisystem, das beim Start der Maschine eingehängt ist (das Gerät der Dateien unter VERZ, st_dev); ohne eine solche Zeile WEGAs md2 /, md0 /usr, md3 /tmp. |
| `machine: pids` | Die Prozessnummern eines Schritts sind in jedem Lauf gleich (100, dann nach dem Baum der Forks): das Salz von passwd, die temporären Namen eines Programms. `pids.N/log` im Maschinenverzeichnis des Laufs (`-k`, oder `--show`: `CORPUS_TMP/corpusrun/NAME/show/run.0.machine`) nennt sie. Ein `kill` erreicht nur einen Prozess desselben Schritts (einer aus einem früheren Schritt landet nur in `kill.log`): ein Daemon wird in einem Shell-Schritt gestartet und beendet (`compare/update`). |
| `machine: time SEKUNDEN` | Die Uhr des Gasts steht auf SEKUNDEN seit 1970: Zeiten, die ein Programm schreibt oder ausgibt, ändern sich zwischen den Läufen nicht. |
| `signal: SIG after SEKUNDEN` / `signal: SIG at 'TEXT'` / `signal: SIG at file NAME 'TEXT'` | (nach einem `step:`) Das Signal SIG (ein WEGA-Name: `HUP INT QUIT ILL TRAP IOT EMT FPE KILL BUS SEGV SYS PIPE ALRM TERM USR1 USR2 CLD PWR`, oder seine Nummer) geht an die Prozessgruppe des Schritts, wie ^C eines Terminals: nach SEKUNDEN, oder sobald TEXT in seiner Ausgabe erschienen ist, oder in der Datei NAME des Fallverzeichnisses (ein Programm, das in ein Geräteabbild schreibt: `compare/write`); dann wartet er, bis die Prozesse blockiert sind, höchstens 3 s (stdout in eine Pipe ist gepuffert: TEXT wird erst gefunden, wenn das Programm ihn ausschreibt). Die Standardeingabe des Schritts bleibt bis dahin offen, ein lesendes Programm wartet also. Die Handler des Programms laufen wie unter WEGA. Ein durch ein Signal beendeter Schritt steht mit `exit=-N` und der WEGA-Nummer N im Protokoll (`expect: exit -3`). Beispiel: `compare/dc/tests.txt`, Fälle `interrupt` und `sigquit`. |
| `machine: user UID GID` | Die Schritte laufen als WEGA-Benutzer UID mit Gruppe GID (0 ist root), egal welcher Host-Benutzer: der Emulator entscheidet die Rechte nach den Regeln des Kernels, die Dateien des Falls gehören UID, GID, die des Baums root (`host/z8k-emu/README.md`, "Users"). Ein Host-Programm läuft als Host-Benutzer: er läuft diese Fälle nicht (die Zusammenfassung zählt sie gesondert). Der Kandidat bekommt den Besitzer, den das Original im Baum hat (root): ein set-user-id-Programm (mv, rmdir) ist root wie unter WEGA. Beispiele: die user-Fälle von `compare/tar/tests.txt`, `mv`, `rm`, `rmdir`, `compare/ar/cases/user*`. |
| `machine: use NAME`, `machine: drop ART SCHLÜSSEL` | (`tests.txt`) Die Maschinenzeilen der Vorlage `== machine NAME [default]` (`host/recon/casefile.py`; `default`: die jedes Falls ohne `use`-Zeile, `use none`: keine Vorlage) vor den eigenen des Falls; eine spätere Zeile derselben Art und desselben Schlüssels ersetzt eine frühere (die der Vorlage, die des Präfixes aus `corpus.py`), `drop` entfernt eine. Jeder Fall läuft auf einer Maschine: WEGAs `/dev`, nie das des Hosts. |

Erwartungen belegen, dass ein Fall wirklich testet, was er behauptet (mehr in
Abschnitt 11).

---

## 9. Referenz: `corpus.py`

| Name | Pflicht | Bedeutung |
|---|---|---|
| `NAME` | ja | der Name des Korpus |
| `ORIG` | ja | das Programm, ein Pfad im Root ohne führendes `/` (`'bin/tar'`), oder je System einer: `{'zeus': ..., 'wega': ...}` |
| `PROG` | ja | das Wort, das in `step:`-Zeilen „das getestete Programm" bedeutet |
| `SYSTEMS` | ja | `('zeus', 'wega')` oder eines davon |
| `CANDIDATES` | | `{'host': 'host/ar/ar'}` – das Host-Programm, verglichen mit dem nativen |
| `HOST_KNOWN` | | `{'syntax-3': 'issue #59'}` – Fälle (Muster), in denen das Host-Programm bekanntermaßen etwas anderes tut, und warum. Ein Eintrag, dessen Fall nicht mehr abweicht, ist ein Fehler. |
| `SYSTEMS` | | die Systeme des Korpus, heute `('wega',)` (ZEUS mit Inkrement 200). Ein Fall läuft auf allen, oder nur auf denen seiner `system:`-Zeilen; ein System, das der Korpus nicht nennt, ist ein Fehler, nie ein Auslassen. Das System gehört zum Fall und zu seinem Schlüssel. |
| `ALIASES` | | ein Programm, mehrere Namen: `{'cp': 'bin/cp', 'ln': 'bin/ln'}` (Wort → Pfad); mv wählt seine Arbeit nach seinem Namen. |
| `generate(g)` | | liefert erzeugte Fälle (Abschnitt 7c, oder `casefile.generate` für `tests.txt`) |
| `normalize(what, data)` | | macht undefinierte Teile vor dem Vergleich gleich: `what` ist `'output'` (die Ausgabe eines Schritts, ein String) oder ein Dateiname (deren Bytes). dc benutzt es für Adressen, die sein Debug-Befehl ausgibt. |
| `after_step(argv, rc, out, err, dir)` | | läuft nach jedem Schritt, darf Ausgabe kürzen oder Dateien entfernen, die das Programm undefiniert hinterlässt; gibt `(out, err)` zurück. |
| `TIMEOUT` | | Sekunden pro Schritt (Standard 600); ein Schritt, der länger läuft, endet mit Exit-Status `-999`. |
| `IN_TMP` | | `True`: Das Fallverzeichnis ist `/tmp/FALL` des Gasts (nötig, wenn ein Programm `/bin/pwd` fragt, wo es ist, wie tar). |
| `HOST_ENV`, `host_setup(dir)` | | Umgebung und Einrichtung des Host-Programms (die Pässe, die ein Treiber neben sich findet). |
| `host_keep(dir)`, `host_fixed(name, native, host, kept, dir)` | | für ein Host-Programm mit Korrekturen, die das native nicht hat: der Name der Korrektur, die jeden Unterschied erklärt, sonst `None` (`compare/plzsys/plzhost.py`). |

---

## 10. Anleitung: ein Korpus von Grund auf

Diese Anleitung geht durch, wie man einen Korpus für ein kleines Kommando anlegt. Wir nehmen `rmdir` (den gibt es schon,
so dass man das Ergebnis mit `compare/rmdir/` vergleichen kann).

### Schritt 1: das Programm kennenlernen

Die **Handbuchseite** lesen (im Root, mit `pcat`):

```sh
host/z8k-emu/z8k-emu -r tmp/root.wega /usr/bin/pcat /usr/man/man1/rm.1    # rmdir ist in rm(1) beschrieben
```

Dann den **Quelltext** lesen (`src/common/cmd/rmdir.c`). Aufschreiben:

- alles, was das Handbuch verspricht (jede Option, jede Aufrufform),
- jede Meldung, die der Quelltext ausgeben kann, und wie man sie erreicht,
- alles Merkwürdige: Grenzen (Puffergrößen), ungewöhnliche Prüfungen, Stellen, an denen der Quelltext falsch aussieht.

Bei rmdir zeigt der Quelltext unter anderem: eine Usage-Meldung mit Exit-Status 2; „non-existent", „not a directory",
„not empty", „unreadable", „no permission", „cannot remove current directory", „cannot remove . or .."; und eine
eigenartige Prüfung auf `.` und `..` (sie schaut auf `strrchr(name, '/')`, das auf den Schrägstrich zeigt, so dass
`rmdir d/.` durchrutscht).

### Schritt 2: Verzeichnis und `corpus.py` anlegen

```sh
mkdir compare/rmdir
```

Die kleine `corpus.py` aus Abschnitt 7a kopieren und `NAME`, `ORIG`, `PROG` anpassen.

### Schritt 3: die ersten Fälle schreiben

`compare/rmdir/tests.txt`:

```
== empty
# man: rmdir removes the named directories, which must be empty
-- case
host: mkdir a b
step: rmdir a b
expect: missing a
expect: missing b
expect: exit 0

== not-empty
# src: "rmdir: NAME not empty" on the standard error, exit status 2
-- d/f
-- case
step: rmdir d
expect: output contains 'rmdir: d not empty'
expect: exit 2
```

Die Erwartungen **aus Handbuchseite und Quelltext** schreiben – bevor irgendetwas läuft.

### Schritt 4: ansehen, was das Programm tut

```sh
REFDIR=/tmp/x host/tools/corpus.sh record rmdir; less /tmp/x/rmdir.txt
```

Für jeden Fall vergleichen, was das Programm getan hat, mit dem, was man erwartet hat:

- **Erwartung erfüllt** – gut.
- **Erwartung nicht erfüllt** – den Grund *im Quelltext* suchen. Entweder war die Erwartung falsch (korrigieren und in den Kommentar schreiben, was man gelernt hat), oder das Programm hat einen Fehler: er wird ein
  Issue (HOWTO_reconstruct.md, ISS-1), der Fall bleibt und erwartet, was das Programm heute tut.
- Nie die Ausgabe in eine Erwartung kopieren, ohne sie zu verstehen. Dann würde die Erwartung nichts beweisen.

### Schritt 5: aufzeichnen

```sh
host/tools/corpus.sh record rmdir
host/tools/corpus.sh rmdir
```

`compare/rmdir/expected.txt` vor dem Commit einmal ganz lesen: ab jetzt sagt es, was richtig ist.

### Schritt 6: beweisen, dass der Korpus Fehler findet (Mutationstest)

Ein Korpus, der nie fehlschlägt, ist wertlos. Eine absichtlich kaputte Kopie des Programms bauen, in eine Kopie des Roots legen (`SHIP_WEGA`) und den Korpus laufen lassen: er muss Unterschiede melden. Bei rmdir
`exit(Errors? 2: 0)` in `exit(Errors? 1: 0)` ändern:

```
DIFF rmdir mixed (wega)
    -step 1 rmdir: exit=2
    +step 1 rmdir: exit=1
```

Wie viel des Programms die Fälle erreichen: `host/tools/corpuscov.py`.

### Schritt 7: in checkall aufnehmen

Eine Zeile `rmdir` in `compare/CORPORA` eintragen.

---

## 11. Gute Fälle schreiben

### Jeder Fall muss etwas Echtes testen

Ein Fall, der aus einem eigenen Grund scheitert (eine Fähigkeit, die dem Emulator fehlt, ein Tippfehler in einer `host:`-Zeile), gibt bei jedem Lauf dasselbe Ergebnis, und nichts wurde getestet.
Deshalb: **jeder Fall bekommt mindestens eine Erwartung**, die zeigt, dass das Programm wirklich das getan hat, worum es im Fall geht.

### Erwartungen kommen aus Handbuch und Quelltext

Nicht aus einem Lauf des Programms. Wenn es einem widerspricht, entscheiden Handbuch und Quelltext, wer recht hat. Was man
dabei gelernt hat, kommt in den Kommentar des Falls, z. B.:

```
# src: % is the remainder of the quotient computed with the scale k (with 2k, 7.5/2 = 3.75 leaves 0)
```

### Beide Seiten des Programms abdecken

- **Die öffentliche Schnittstelle**: jede Option und Aufrufform der Handbuchseite, die Beispiele des Handbuchs, jede
  Diagnose, die es aufführt.
- **Was der Quelltext darüber hinaus hat**: versteckte Optionen, jede Meldung, Grenzen, ungewöhnliche Wege. Jeden Fall im
  Kommentar mit `man:` oder `src:` und der betroffenen Funktion kennzeichnen.

### Fälle deterministisch machen

Ein Fall läuft immer wieder, zu verschiedenen Zeiten, in verschiedenen Verzeichnissen und unter verschiedener Last. Alles, was sich dabei ändert, macht ihn instabil:

| Gefahr | Abhilfe |
|---|---|
| **Zeiten.** Eine Datei, die eine `host:`-Zeile anlegt, hat die aktuelle Zeit; Programme, die Zeiten speichern (tar), unterscheiden sich dann. | Zeiten setzen: `host: touch -d '1988-03-04 05:06:07 UTC' DATEI`. Der tar-Korpus macht das für jede Datei jedes Falls. |
| **Die Reihenfolge der Verzeichniseinträge** hängt vom Dateisystem ab. | Beide Seiten laufen auf demselben Dateisystem mit denselben Namen, die Reihenfolge ist also gleich; nur keine Erwartungen schreiben, die eine Reihenfolge annehmen. |
| **Prozessnummern** (Namen temporärer Dateien). | Nicht in die Ausgabe lassen; `normalize()`, wenn ein Programm sie ausgibt. |
| **Übrig gebliebener Speicher** (nicht initialisierte Puffer, die in Dateien geschrieben werden). | Alle Seiten benutzen denselben Verzeichnisnamen; der Rest muss durch den Aufbau gleich sein oder normalisiert werden. |
| **Adressen**, die Debug-Befehle ausgeben. | `normalize()` (dc macht das für `Y`). |
| **Leerzeichen am Zeilenende** in `tests.txt`. | Editoren entfernen sie: `\040` benutzen. |

### Was kein Fall werden darf

Verhalten, das vom **Speicherlayout des Binarys** abhängt – Schreiben hinter ein Feld, Lesen nie beschriebenen Speichers: die nächste Änderung des Compilers oder der libc ändert es. Es ist ein Issue; der Fall geht, oder
`normalize()` schneidet das Undefinierte heraus. Es steht im Kopfkommentar von `corpus.py` („Not in the corpus: …"), ebenso Verhalten, das der Emulator noch nicht bietet.

### Bekannte Fehler werden aufgezeichnet

Hat das Programm einen Fehler, den noch niemand behoben hat, bleibt der Fall, und der Fehler ist das aufgezeichnete Ergebnis; die Korrektur ändert es im selben Commit. Beispiel: dc läuft
bei einer Zahl mit zwei Dezimalpunkten (`1.2.3`) endlos; der Fall `two-points` erwartet genau das
(`expect: exit -999`, die Zeitgrenze).

---

## 12. Was der Emulator kann und was nicht

Der Emulator (`host/z8k-emu/`, Einzelheiten in seiner `README.md`) führt ein WEGA-Programm als normaler Linux-Benutzer
aus:

**Er bietet:** Argumente, Umgebung, Dateien unterhalb des WEGA-Baums und des Arbeitsverzeichnisses,
`fork`/`exec`/`wait`, Pipes, Verzeichnisse im WEGA-Format, auf Wunsch eine feste Uhrzeit (`machine: time`), das `/tmp` des
Gasts als eigenes Verzeichnis und einige für Korpora gebaute Modelle: einen Link auf ein Verzeichnis (`mv dir1 dir2`),
das `/tmp` des Gasts als eingehängtes Dateisystem, damit `/bin/pwd` funktioniert (`IN_TMP`), WEGAs `/dev` mit
Disketten-Images und dem 8-Bit-Teil hinter `/dev/ud` (`machine: drive`, `ud`) und eine minimale Konsole (`machine: console`).

**Er bietet (noch) nicht:** ein Terminal, das seine Einstellungen umsetzt (Echo, Raw-Modus, Bildschirm: vi), die
Besitzer des Original-Baums (mit `machine: user` gehören seine Dateien root), eine Core-Datei, wenn ein
Programm durch QUIT, SEGV und ähnliche stirbt. Ohne
`machine: console` ist `isatty` falsch – `rm` verhält sich deshalb wie mit `-f`. Ein Programm, das so etwas braucht, braucht zuerst ein **Modell** im
Emulator. Nach der Regel des Projekts wird ein Modell gebaut, wenn das erste Programm es braucht, mit eigenen Tests (als eine Art von `machine:`-Zeile).

**Das Einhängen ist nur lesend.** `mount` und `umount` des Emulators (`Z8K_MOUNTS`, vom Korpus von `mfs` benutzt) packen
ein Dateisystem-Image aus und zeigen es; was ein Programm dort schreibt, geht beim `umount` verloren, das Image ändert sich
nicht. Ein **schreibendes Einhängen** wird gebaut, wenn `mount` selbst wiederhergestellt wird (das Programm, das es
braucht). Bis dahin lebt ein Korpus mit der Grenze: Der Korpus von `new.install` legt die Dateisysteme mit dem
Original-`mkfs` und `labelit` auf Images an und hängt sie mit `mfs` ein; er prüft die Images, den Bootblock, die Meldungen
und die Dateien im Layer über dem Baum, aber nicht, was `makelost+found /tmp` und `/z` in die eingehängten Systeme
schreiben (nur, dass das Skript es meldet).

---

## 13. Fehlersuche

**`DIFF NAME FALL (SYSTEM)`** – das Programm tut etwas anderes als aufgezeichnet: ein Diff, `-` aufgezeichnet, `+` jetzt (die ersten Zeilen; `-v`: alle).

**`FALL (SYSTEM): HOST differs from native`** – C99-Portierung und natives Programm verhalten sich verschieden. `CORPUS_KEEP=DIR` behält, was beide hinterlassen haben.

**`FALL (SYSTEM): …` mit dem Text einer Erwartung** – sie gilt nicht. Quelltext lesen, dann entscheiden, wer unrecht hat.

**`UNSTABLE`** (beim Aufzeichnen) – zwei Läufe gaben zwei Ergebnisse. Etwas ist nicht deterministisch (Tabelle in Abschnitt 11).

**`recorded, but no case` / `no recorded result`** – die Fälle haben sich geändert, `expected.txt` nicht.

**Ein Fall scheitert nur unter Last** – ihn allein laufen lassen (`-f`). `CORPUS_SC_TRACE=NAME,...` schreibt die Systemaufrufe jedes Prozesses neben das Verzeichnis des Falls (`FALL.0.sctrace`).

**`a file of compare/objects is missing`** – eine `host:`-Zeile nennt eine Datei, die es dort nicht gibt.

**Ein Schritt endet mit `exit=-999` und `timeout`** – er lief länger als `TIMEOUT`. Eine Schleife im Fall? (In dc läuft
`[lyx]sy lyx` endlos: ein Aufruf am Ende eines Strings verschachtelt nicht.)

**`processes left running after the last step`** – der Fall hat einen Prozess hinterlassen (einen Daemon); der Runner
beendet ihn nach 20 s, und der Fall ist falsch. Ihn im Fall beenden (`machine: pids`, Abschnitt 8). Nie eine Nummer
`kill`en, die der Lauf nicht hat: `kill 0` (ein falsches Wort als Nummer) beendet den ganzen Lauf und lässt seine Prozesse
zurück; einer, der TERM ignoriert (update), wird mit `kill -9` über seine Host-PID beendet.

**`CASE …: unknown field` / `unknown expect`** – ein Tippfehler im Fall oder ein Problem mit Anführungszeichen:
`expect: output contains unable to open` hat zu viele Wörter; `'unable to open'` schreiben.

---

## 14. Begriffe

| Begriff | Bedeutung |
|---|---|
| **natives Programm** | Das aus `src/` gebaute Programm, ein Z8000-Programm, im Emulator ausgeführt. |
| **Host-Programm** | Die C99-Portierung eines Programms der Compilerkette (`host/`), direkt ausgeführt. |
| **Root** | Der installierte Baum eines Systems, das `/` des Emulators (`host/tools/mkroot.py`). |
| **aufgezeichnetes Ergebnis** | Was laut `expected.txt` ein Fall tut. |
| **Fall** | Ein Test: Startdateien, Schritte, Erwartungen. |
| **Schritt** | Ein Lauf eines Programms innerhalb eines Falls. |
| **Variante** | Derselbe Fall noch einmal mit anderer Umgebung oder anderen Optionen. |
| **Erwartung** | Eine Aussage über den Lauf, die gelten muss (`expect:`). |
| **checkall** | `make -C host checkall NAME=33`: baut beide Systeme; `checkall-full`: lässt auch jeden Korpus darauf laufen. |
| **Modell** | Ein Teil des Emulators, der etwas des WEGA-Systems nachahmt, das der Host nicht auf dieselbe Weise hat (Verzeichnis-Links, `/tmp` als eingehängtes Dateisystem; später ein Terminal, Geräte). |

Siehe auch: `host/recon/corpusrun.py` (der Runner; sein Kopfkommentar ist die formale Referenz), `host/recon/casefile.py`
(das Format von `tests.txt`), `host/increments/110-corpus-architecture.md` (der Entwurf und seine Entscheidungen),
`host/z8k-emu/README.md` (der Emulator).
