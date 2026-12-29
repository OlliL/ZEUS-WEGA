"""Corpus of the tar of ZEUS 3.21 (host/recon/corpusrun.py): the original /bin/tar against the shipped build of src/zeus/cmd/tar.c, on the
cases of compare/tarzeus/tests.txt (host/recon/casefile.py). WEGA has a tar of its own (compare/tar, src/wega/cmd/tar.c); the cases both
have go back to it, with what the tar of ZEUS says and does. The cases run in the guest /tmp (IN_TMP), so that pwd finds /tmp/CASE; every
file has the time 1988-03-04 05:06:07 UTC before the case starts."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'tarzeus'
ORIG = 'bin/tar'
PROG = 'tar'
CANDIDATES = {'wega': 'src/zeus/cmd/tar'}
SYSTEMS = ('zeus',)	# the tar of WEGA is another program: compare/tar
VERSION = '3.21'
INPUT_FILES = ['etc/group']	# what the case absolute archives: the original's on both sides
TIMEOUT = 60
IN_TMP = True
TOUCH = "host: find . -exec touch -h -d '1988-03-04 05:06:07 UTC' {} +"


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'tar tf t.in', prefix=[TOUCH])


def fixed(name, data):
    """an archive as the tar of the shipped build writes it (-DSHIPPED, putfile): the rest of the last block of a file is
    zero, where the original writes what its buffer held before (issue #553). The
    archive is walked by its headers (a header that does not check is the end); a link has no data."""
    out = bytearray(data)
    p = 0
    while p + 512 <= len(out):
        h = bytes(out[p:p + 512])
        try:
            sum_ = int(h[148:156].strip(b' \0') or b'-1', 8)
            size = int(h[124:136].strip(b' \0') or b'0', 8)
        except ValueError:
            break
        if sum_ != sum(h[:148]) + 8 * 32 + sum(h[156:]):
            break
        p += 512
        if h[156:157] == b'1':
            continue
        end = p + (size + 511) // 512 * 512
        if end > len(out):	# the file goes on on the next disk
            break
        out[p + size:end] = bytes(end - p - size)
        p = end
    # behind the end: flushtape writes the buffer of the last record once more, the blocks not used since are those of a record before
    k0 = p // 512 + 2
    blocks = [bytes(data[k * 512:k * 512 + 512]) for k in range(len(data) // 512)]
    for n in range(1, 21):
        if k0 < len(blocks) and k0 >= n and all(blocks[k] == blocks[k - n] for k in range(k0, len(blocks))):
            for k in range(k0, len(blocks)):
                out[k * 512:k * 512 + 512] = out[(k - n) * 512:(k - n) * 512 + 512]
            break
    return bytes(out)
