"""Configuration of the recon toolkit (host/recon/progcfg.py) for df (nonsegmented); written by host/recon/setup.py."""
NAME = 'df'
ORIG = 'bin/df'
OWN_LIM = 0x050c    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
