"""Configuration of the recon toolkit (host/recon/progcfg.py) for SYS (nonsegmented); written by host/recon/setup.py."""
NAME = 'SYS'
ORIG = 'usr/bin/SYS'
OWN_LIM = 0x037a    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv0'
