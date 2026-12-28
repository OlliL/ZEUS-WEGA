"""Configuration of the recon toolkit (host/recon/progcfg.py) for neqn (nonsegmented); written by host/recon/setup.py."""
NAME = 'neqn'
ORIG = 'usr/bin/neqn'
OWN_LIM = 0x3340    # the own code: crt0 and the program; the first libc function (fopen) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
SRCDIR = 'src/common/cmd/text/neqn.d'
