"""Corpus of ar (host/recon/corpusrun.py): the scenario of every command (cases/scenario) and the table of contents of the
libraries of the system (cases/libc.a, slibc.a), each in five time zones (tv prints dates); the original against the shipped
build and the host build."""
NAME = 'ar'
ORIG = 'bin/ar'
PROG = 'ar'
CANDIDATES = {'wega': 'src/common/cmd/ar', 'host': 'host/ar/ar'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 210)
VERSION = '3.21'
ROOT_FILES = ['lib/libc.a', 'lib/slibc.a']
