"""Configuration of the recon toolkit (host/recon/progcfg.py) for time (nonsegmented); written by host/recon/setup.py."""
NAME = 'time'
ORIG = 'bin/time'
OWN_LIM = 0x0330    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
