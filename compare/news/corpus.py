"""Corpus of news (host/recon/corpusrun.py): /usr/bin/news (src/common/cmd/news, news.c of System
III with the WEGA changes: /usr/lib/news, setret, stdout unbuffered, the pause after 22 lines; the shipped cc and libc.a),
on the cases of compare/news/tests.txt (host/recon/casefile.py): the items of /usr/lib/news of the tree, -a -n -s, named
items, the time stamp $HOME/.news_time, the messages."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'news'
ORIG = 'usr/bin/news'
PROG = 'news'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60
ROOT_WRITES = ['tmp/.news_time']	# the time stamp of news in $HOME (/tmp)


def normalize(name, data):
    """the time of an item is that of its file in the tree: of the day it was built"""
    return re.sub(r'[A-Z][a-z][a-z] [A-Z][a-z][a-z] [ 0-9][0-9] [0-9][0-9]:[0-9][0-9]:[0-9][0-9] [0-9]{4}', 'Day Mon dd hh:mm:ss yyyy', data) if isinstance(data, str) else data


ITEMS = ['host: d=$Z8K_OVERLAY/usr/lib/news; mkdir -p $d; cp $CORPUS_OBJECTS/etc/item1 $d/zeus; cp $CORPUS_OBJECTS/etc/item2 $d/news; cp $CORPUS_OBJECTS/etc/item3 $d/wega',
         "host: d=$Z8K_OVERLAY/usr/lib/news; touch -d '1983-05-01 10:00 UTC' $d/news; touch -d '1983-06-01 10:00 UTC' $d/zeus; touch -d '1983-07-01 10:00 UTC' $d/wega"]


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'news', prefix=['machine: user 0 0'] + ITEMS)	# the owner of an item is shown
