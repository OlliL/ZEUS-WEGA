"""Corpus of ex (host/recon/corpusrun.py): the original /bin/ex against the build (src/common/cmd/ex: ex/vi 2.13 of Plexus with the
edits of WEGA, ccv0a, the old cas, shrink.sh, libc-v11.a, libtermlib-v1.a), on the cases of compare/ex/tests.txt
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
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
INSTALLED = True	# called from a shell (stty)
ROOT_WRITES = ['usr/preserve/', 'usr/spool/mail/', 'tmp/', 'x.out']	# the preserved buffers, the mail about them
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'ex t.in',
                             prefix=('env: EXINIT=set directory=.',))
