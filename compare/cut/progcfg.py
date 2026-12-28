"""Configuration of the recon toolkit (host/recon/progcfg.py) for cut (nonsegmented); written by hand."""
NAME = 'cut'
ORIG = 'usr/bin/cut'
OWN_LIM = 0x0404    # the own code: crt0 and the program; the first libc function (__callex) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
