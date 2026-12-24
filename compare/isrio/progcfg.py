"""Configuration of the recon toolkit (host/recon/progcfg.py) for isrio (nonsegmented); written by host/recon/setup.py."""
NAME = 'isrio'
ORIG = 'usr/bin/isrio'
OWN_LIM = 0x0140    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv0'
