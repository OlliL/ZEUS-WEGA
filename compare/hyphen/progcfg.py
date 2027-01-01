"""Configuration of the recon toolkit (host/recon/progcfg.py) for hyphen (nonsegmented); written by host/recon/setup.py."""
NAME = 'hyphen'
ORIG = 'usr/bin/hyphen'
OWN_LIM = 0x029c    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
