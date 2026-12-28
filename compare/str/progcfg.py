"""Configuration of the recon toolkit (host/recon/progcfg.py) for str (nonsegmented); written by host/recon/setup.py."""
NAME = 'str'
ORIG = 'usr/bin/str'
OWN_LIM = 0x0e4c    # the own code: crt0 and the program; the first libc function (freopen) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
