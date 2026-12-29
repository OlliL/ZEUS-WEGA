"""Configuration of the recon toolkit (host/recon/progcfg.py) for uux (nonsegmented); written by host/recon/setup.py."""
NAME = 'uux'
ORIG = 'bin/uux'
OWN_LIM = 0x24ee    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvm'      # old compilers under WEGA_ROOT=$OLDROOT
