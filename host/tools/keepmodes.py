#!/usr/bin/env python3
"""keepmodes.py ORIGINAL TREE: every file and directory of TREE that ORIGINAL has too gets the mode it has there.

An install copies over the files of a running system, and cp keeps the mode of a file that is there (setuid with it). checkall installs into an empty
root and lays that over a copy of the original: this puts the modes back as such an install leaves them (increment 235)."""
import os
import sys


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__.split('\n')[0])
    orig, tree = sys.argv[1:]
    n = 0
    for dp, dn, fn in os.walk(orig, topdown=False):	# a directory after what is in it: it may lose the right to write
        for f in fn + ['']:
            o = os.path.join(dp, f) if f else dp
            t = os.path.join(tree, os.path.relpath(o, orig))
            if os.path.islink(o) or os.path.islink(t) or not os.path.exists(t) or os.path.isdir(o) != os.path.isdir(t):
                continue
            m = os.stat(o).st_mode & 0o7777
            if os.path.isdir(o):
                m |= 0o700	# the runs and the clean-up are the user's
            m |= 0o400	# a file of mode 004 must be readable for the user who runs this
            if os.stat(t).st_mode & 0o7777 != m:
                os.chmod(t, m)
                n += 1
    print('keepmodes: %d modes as in %s' % (n, orig))
    return 0


if __name__ == '__main__':
    sys.exit(main())
