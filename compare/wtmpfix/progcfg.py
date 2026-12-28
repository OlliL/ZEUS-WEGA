"""Configuration of the recon toolkit (host/recon/progcfg.py) for wtmpfix (nonsegmented); written by host/recon/setup.py."""
NAME = 'wtmpfix'
ORIG = 'usr/lib/acct/wtmpfix'
OWN_LIM = 0x051e    # the own code: crt0 and the program; the first libc function (rdwr) starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/cc'
import os
SRCDIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'common', 'cmd', 'acct')
