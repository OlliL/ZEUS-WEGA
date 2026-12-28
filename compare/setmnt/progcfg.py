"""Configuration of the recon toolkit (host/recon/progcfg.py) for setmnt (nonsegmented); written by host/recon/setup.py."""
NAME = 'setmnt'
ORIG = 'etc/setmnt'
OWN_LIM = 0x0164    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
