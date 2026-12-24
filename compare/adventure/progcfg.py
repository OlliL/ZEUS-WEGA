"""Configuration of the recon toolkit (host/recon/progcfg.py) for adventure (nonsegmented); written by host/recon/setup.py."""
NAME = 'adventure'
ORIG = 'usr/games/lib/adventure'
OWN_LIM = 0x60fe    # the own code; the libc starts here (getpw)
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv0z'
