"""Configuration of the recon toolkit (host/recon/progcfg.py) for unget (nonsegmented); written by host/recon/setup.py."""
NAME = 'unget'
ORIG = 'usr/bin/unget'
OWN_LIM = 0x1cda    # the own code: crt0, the program, comobj and libPW; the first libc function starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
