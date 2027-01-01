"""Configuration of the recon toolkit (host/recon/progcfg.py) for mktape (nonsegmented); written by host/recon/setup.py."""
NAME = 'mktape'
ORIG = 'etc/mktape'
OWN_LIM = 0x020a    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
