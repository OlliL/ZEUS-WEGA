"""Configuration of the recon toolkit (host/recon/progcfg.py) for reserv (nonsegmented); written by host/recon/setup.py."""
NAME = 'reserv'
ORIG = 'usr/bin/reserv'
OWN_LIM = 0x0d38    # the own code: crt0 and the program; the first libc function (getgrgid) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvq'      # the candidate of the dating (D1 ?); old compilers under WEGA_ROOT=$OLDROOT
