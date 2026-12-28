"""Configuration of the recon toolkit (host/recon/progcfg.py) for acctcom (nonsegmented); written by host/recon/setup.py."""
NAME = 'acctcom'
ORIG = 'usr/bin/acctcom'
OWN_LIM = 0x1d66    # the own code: crt0 and the program; the first libc function (getpwnam) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
