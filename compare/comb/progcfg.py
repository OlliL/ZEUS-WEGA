"""Configuration of the recon toolkit (host/recon/progcfg.py) for comb (nonsegmented); written by host/recon/setup.py."""
NAME = 'comb'
ORIG = 'usr/bin/comb'
OWN_LIM = 0x2438    # the own code: crt0, the program, comobj and libPW; the first libc function starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
