"""Configuration of the recon toolkit (host/recon/progcfg.py) for sysgenzeus (nonsegmented); written by host/recon/setup.py."""
NAME = 'sysgenzeus'
ORIG = 'etc/sysgen'
OWN_LIM = 0x0c80    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvq'      # old compilers under WEGA_ROOT=$OLDROOT
