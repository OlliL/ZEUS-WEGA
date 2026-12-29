"""Configuration of the recon toolkit (host/recon/progcfg.py) for icpload (nonsegmented); written by host/recon/setup.py."""
NAME = 'icpload'
ORIG = 'etc/icpload'
OWN_LIM = 0x0e82    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvq'      # old compilers under WEGA_ROOT=$OLDROOT
