"""Configuration of the recon toolkit (host/recon/progcfg.py) for regcmp (nonsegmented); written by host/recon/setup.py."""
NAME = 'regcmp'
ORIG = 'bin/regcmp'
OWN_LIM = 0x0b24    # the own code: crt0 and the program; the first libc function (fopen) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
