"""Configuration of the recon toolkit (host/recon/progcfg.py) for devnm (nonsegmented)."""
NAME = 'devnm'
ORIG = 'etc/devnm'
OWN_LIM = 0x012a    # the own code: crt0 and the program; the first libc function (printf) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
