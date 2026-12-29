"""Configuration of the recon toolkit (host/recon/progcfg.py) for slink (nonsegmented); written by host/recon/setup.py."""
NAME = 'slink'
ORIG = 'usr/bin/slink'
OWN_LIM = 0x0f1e    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv1'
