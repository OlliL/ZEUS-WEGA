"""Configuration of the recon toolkit (host/recon/progcfg.py) for id (nonsegmented); written by host/recon/setup.py."""
NAME = 'id'
ORIG = 'usr/bin/id'
OWN_LIM = 0x014c    # the own code: crt0 and the program; the first libc function (getgrgid) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
