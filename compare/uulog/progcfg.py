"""Configuration of the recon toolkit (host/recon/progcfg.py) for uulog (nonsegmented); written by host/recon/setup.py."""
NAME = 'uulog'
ORIG = 'bin/uulog'
OWN_LIM = 0xa9e    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvm'      # old compilers under WEGA_ROOT=$OLDROOT
