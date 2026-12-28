"""Configuration of the recon toolkit (host/recon/progcfg.py) for objhdr (nonsegmented); written by host/recon/setup.py."""
NAME = 'objhdr'
ORIG = 'usr/bin/objhdr'
OWN_LIM = 0x0496    # the own code: crt0 and the program; the first libc function (fopen) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
