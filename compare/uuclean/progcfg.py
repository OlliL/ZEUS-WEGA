"""Configuration of the recon toolkit (host/recon/progcfg.py) for uuclean (nonsegmented); written by host/recon/setup.py."""
NAME = 'uuclean'
ORIG = 'usr/lib/uucp/uuclean'
OWN_LIM = 0x62a    # the own code: crt0 and the program; the libc starts here
ORIG_LIM = 0x10000  # the original is stripped
CC = '/bin/ccv1'      # old compilers under WEGA_ROOT=$OLDROOT
import os
SRCDIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'common', 'cmd', 'uucp')
