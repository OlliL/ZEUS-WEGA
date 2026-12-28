"""Configuration of the recon toolkit (host/recon/progcfg.py) for prs (nonsegmented); written by host/recon/setup.py."""
NAME = 'prs'
ORIG = 'usr/bin/prs'
OWN_LIM = 0x316a    # the own code: crt0, the program, comobj and libPW; the first libc function starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
