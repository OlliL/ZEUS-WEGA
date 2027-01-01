"""Configuration of the recon toolkit (host/recon/progcfg.py) for chkwhat (nonsegmented); written by host/recon/setup.py."""
NAME = 'chkwhat'
ORIG = 'bin/chkwhat'
OWN_LIM = 0x022a    # the own code: crt0 and the program; the first libc function (fopen) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
