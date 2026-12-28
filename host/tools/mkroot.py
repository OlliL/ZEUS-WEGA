#!/usr/bin/env python3
"""mkroot.py INSTALL SYSTEM OUT: the root the corpora run in: the installed tree with the modes of host/release/expected-SYSTEM321.csv (an install into an empty
root does not set them all: set-user-id of mv, passwd, ...). The user who runs this can read every file and write every directory."""
import csv
import os
import subprocess
import sys

inst, system, out = sys.argv[1:]
here = os.path.dirname(os.path.realpath(__file__))
os.makedirs(out)
subprocess.run(['cp', '-a', inst + '/.', out], check=True)
n = 0
for x in csv.DictReader(open('%s/../release/expected-%s321.csv' % (here, system))):
    p = out + x['path']
    if x['type'] in ('f', 'd') and x['mode'] and os.path.exists(p) and not os.path.islink(p):
        m = int(x['mode'], 8) | (0o700 if x['type'] == 'd' else 0o400)
        if os.stat(p).st_mode & 0o7777 != m:
            os.chmod(p, m)
            n += 1
print('%s: %d modes set' % (out, n))
