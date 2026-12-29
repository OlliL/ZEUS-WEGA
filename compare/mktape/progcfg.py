"""Configuration of the recon toolkit (host/recon/progcfg.py) for mktape (nonsegmented); written by host/recon/setup.py."""
NAME = 'mktape'
ORIG = 'etc/mktape'
OWN_LIM = 0x020a    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvq'      # the candidate of the dating (D1 ?); old compilers under WEGA_ROOT=$OLDROOT
