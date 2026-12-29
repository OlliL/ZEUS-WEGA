"""Configuration of the recon toolkit (host/recon/progcfg.py) for vhm (nonsegmented); written by host/recon/setup.py."""
NAME = 'vhm'
ORIG = 'usr/games/vhm'
OWN_LIM = 0x0e8a    # the own code: crt0 and the program; libcurses starts here (box)
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv0'
