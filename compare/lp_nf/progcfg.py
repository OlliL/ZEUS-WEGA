"""Configuration of the recon toolkit (host/recon/progcfg.py) for lp_nf (nonsegmented); written by host/recon/setup.py."""
NAME = 'lp_nf'
ORIG = 'usr/lib/lp_nf'
OWN_LIM = 0x0c30    # the own code: crt0 and the program; the first libc function (__callex) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
