"""Configuration of the recon toolkit (host/recon/progcfg.py) for vtzset (nonsegmented); written by host/recon/setup.py."""
NAME = 'vtzset'
ORIG = 'usr/bin/vtzset'
OWN_LIM = 0x0690    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv0'
