"""Configuration of the recon toolkit (host/recon/progcfg.py) for uucico (nonsegmented); written by host/recon/setup.py."""
NAME = 'uucico'
ORIG = 'usr/lib/uucp/uucico'
OWN_LIM = 0x6f2e    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccvm'      # old compilers under WEGA_ROOT=$OLDROOT
