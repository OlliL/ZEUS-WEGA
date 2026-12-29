"""Configuration of the recon toolkit (host/recon/progcfg.py) for local (nonsegmented); written by host/recon/setup.py."""
NAME = 'local'
ORIG = 'bin/local'
OWN_LIM = 0x0118    # the own code: crt0 and main; the first libc function starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvm'
