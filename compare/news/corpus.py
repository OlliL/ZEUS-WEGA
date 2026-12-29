"""Corpus of news (host/recon/corpusrun.py): the original /usr/bin/news against the build (src/common/cmd/news, news.c of System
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
CANDIDATES = {'wega': 'src/common/cmd/news/news'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INPUT_FILES = ['usr/lib/news/' + f for f in ('.contents', 'news', 'zeus', 'wega')]	# news sorts the items by the time of their files
TIMEOUT = 60
ROOT_WRITES = ['tmp/.news_time']	# the time stamp of news in $HOME (/tmp)


def normalize(name, data):
    """the time of an item is that of its file in the tree: of the day it was built"""
    return re.sub(r'[A-Z][a-z][a-z] [A-Z][a-z][a-z] [ 0-9][0-9] [0-9][0-9]:[0-9][0-9]:[0-9][0-9] [0-9]{4}', 'Day Mon dd hh:mm:ss yyyy', data) if isinstance(data, str) else data


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'news', prefix=['machine: user 0 0'])	# the owner of an item is shown
