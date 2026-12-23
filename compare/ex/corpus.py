"""Corpus of ex (host/recon/corpusrun.py): the original /bin/ex of ZEUS 3.21 against the build (src/common/cmd/ex: ex/vi 2.13 of Plexus with the
edits of Zilog, ccv0a, the old cas, shrink.sh, libc-v23.a, libtermlib), on the cases of compare/ex/tests.txt
(host/recon/casefile.py): ex in line mode with the commands on stdin (not a terminal: no prompt), the file of the case as
t.in; vi and view with the minimal terminal (machine: console, TERM=P8 of /etc/termcap), the keys typed by the operator.
EXINIT sets directory=. so that the temporary file lies in the case directory, not in the /tmp of the tree. A non-terminal
stdin ends the commands at the first error (exit 0): one case per error. The cases with "console tty" run on the kernel's terminal, the keys
typed ahead (file k), also ex in line mode: there an error throws away what is typed ahead, so the next command is typed behind its
message (operator: at), and the end of the input does not end ex: each case leaves by q. vi on terminals of every kind (TERMCAP of the case:
insert mode, scrolling region, delete mode, no addressing, hard copy). Recovery: ex2.13preserve and ex2.13recover of the tree.
The candidate of checkall is the build by the shipped cc (make shipped: cc, /lib/libc.a, /usr/lib/libtermlib.a, the shipped
cas); with -DSHIPPED dosub computes sp - genbuf + linebuf, which that cc does not fold to 0."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'ex'
ORIG = 'bin/ex'
PROG = 'ex'
ALIASES = {'edit': 'bin/edit', 'vi': 'bin/vi', 'view': 'bin/view'}
CANDIDATES = {'wega': 'src/common/cmd/ex/ex'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
INSTALLED = True	# called from a shell (stty)
ROOT_WRITES = ['usr/preserve/', 'usr/spool/mail/', 'tmp/', 'x.out']	# the preserved buffers, the mail about them
TIMEOUT = 60
# the terminal of the P8000, from /etc/termcap of WEGA 3.1: ZEUS 3.21 has none of that name
P8 = (r'P8|P8000-A|P8000 ADM31:al=\EE:am:bs:ce=\ET:cm=\E=%+ %+ :cl=50\E*^^:co#80:dc=\EW:dl=\ER:cd=\EY:ho=^^:li#24:ma=^Z^L^K^P^L j^Jk^Pl :kl=^H:kd=^J:ku=^K:kr='
      r'^L:kh=^^:NM=\E(\EG0:NB=\E(\EG2:NR=\E(\EG4:NS=\E(\EG6:AL=\E)\EG0:AB=\E)\EG2:AR=\E)\EG4:AS=\E)\EG6:OV#1:mi:nd=^L:up=^K:so=\EG4:se=\EG0:sg#1:us=\EGC:ue=\EG0:ug#1:')


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ex t.in',
                             prefix=('env: EXINIT=set directory=.', 'env: TERMCAP=' + P8))
