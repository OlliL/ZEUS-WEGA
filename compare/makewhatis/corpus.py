"""Corpus of makewhatis (host/recon/corpusrun.py): /etc/makewhatis (src/common/cmd/makewhatis.sh), at its place
in the tree (INSTALLED), on the cases of compare/makewhatis/tests.txt. The script works in /usr/man (a temporary file in each of
the directories man1 ... man7, manM) and /tmp and writes /usr/lib/whatis: all of them are directories of the layer over the tree;
the man directories of the layer hold symbolic links to the pages of the tree (a case can change one of them: a copy)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'makewhatis'
ORIG = 'etc/makewhatis'
PROG = 'makewhatis'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INSTALLED = True
ROOT_COPY = ['usr/lib/whatis']
TIMEOUT = 600
# /usr/man of the case: the pages of compare/objects/manpages; those of the system are hidden (.wh.NAME) as far as there are any
LINKS = ('mkdir -p $Z8K_OVERLAY/tmp $Z8K_OVERLAY/usr; cp -r $CORPUS_OBJECTS/manpages $Z8K_OVERLAY/usr/man; chmod -R u=rwX,go=rX $Z8K_OVERLAY/usr/man; cd $Z8K_OVERLAY/usr/man; '
         'for d in *; do for f in $WEGA_ROOT/usr/man/$d/*; do n=$d/${f##*/}; test -f $n || : > $d/.wh.${f##*/}; done; done')


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/etc/makewhatis', prefix=['machine: user 0 0', 'machine: time 600000000', 'host: ' + LINKS])
