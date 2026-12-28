"""Configuration of the recon toolkit (host/recon/progcfg.py) for xstr (nonsegmented); written by host/recon/setup.py."""
NAME = 'xstr'
ORIG = 'usr/bin/xstr'
OWN_LIM = 0x098e    # the own code: crt0 and the program; the first libc function (freopen) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
