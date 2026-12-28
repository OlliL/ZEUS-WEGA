"""Configuration of the recon toolkit (host/recon/progcfg.py) for yacc (segmented, E611, one code segment); by hand."""
NAME = 'yacc'
ORIG = 'usr/bin/yacc'
OWN_LIM = 0x569a    # the own code ends at _fopen (the first libc member, the slibc order)
ORIG_LIM = 0x10000  # the original is stripped
SEG = True
CC = '/bin/scc'
CODESEGS = {0: (0, 28928)}
MODULES = ['y1', 'y2', 'y3', 'y4']
