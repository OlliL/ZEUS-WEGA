"""Configuration of the recon toolkit (host/recon/progcfg.py) for icpcntrl (nonsegmented); written by host/recon/setup.py."""
NAME = 'icpcntrl'
ORIG = 'etc/icpcntrl'
OWN_LIM = 0x0596    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv1'      # old compilers under WEGA_ROOT=$OLDROOT
