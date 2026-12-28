"""Configuration of the recon toolkit (host/recon/progcfg.py) for xargs (nonsegmented); written by host/recon/setup.py."""
NAME = 'xargs'
ORIG = 'usr/bin/xargs'
OWN_LIM = 0x0952    # the own code: crt0 and the program; the first libc function (__callex) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
