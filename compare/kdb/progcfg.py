"""Configuration of the recon toolkit (host/recon/progcfg.py) for kdb (nonsegmented); written by host/recon/setup.py."""
NAME = 'kdb'
ORIG = 'etc/kdb'
OWN_LIM = 0x03be    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
