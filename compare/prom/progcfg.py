"""Configuration of the recon toolkit (host/recon/progcfg.py) for prom (nonsegmented); written by host/recon/setup.py."""
NAME = 'prom'
ORIG = 'usr/bin/prom'
OWN_LIM = 0x0fac    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv0'
