"""Configuration of the recon toolkit (host/recon/progcfg.py) for date (nonsegmented); written by host/recon/setup.py."""
NAME = 'date'
ORIG = 'bin/date'
OWN_LIM = 0x06ac    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
