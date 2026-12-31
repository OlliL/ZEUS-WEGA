#!/usr/bin/env python3
"""mkfloppies.py - build the WEGA installation floppies root1..5 and usr1..9 as RAW images (720 KB, 1440 blocks of 512 bytes).

  mkfloppies.py --tree PREFIX --floppies DIR --pack PACK --out OUTDIR [--only root1,usr3,...]

  --tree      the install tree (PREFIX of "make install"); root floppies take from PREFIX, usr floppies from PREFIX/usr
  --floppies  the directory of "make -C src floppies" (boot0.fd, the boot block of root1)
  --pack      the host pack (host/pack/pack); the manuals are on the floppies as NAME.z, the tree has them unpacked
  --out       the images are written to OUTDIR/NAME.raw

All times are that of the release (host/tools/reldate.py), as those of the disks (host/release/mkdisk.py): two runs give the same image.

What is on a floppy is given by manifest.csv (this directory): the floppy, the directory below the prefix, mode, owner, the
file on the floppy and its name on the disk.  The images are always built.  A file of the manifest that the tree lacks (or
that does not fit) is left out of the image and of its CONTENTS; at the end they are listed and the exit status is 1.

The file system: block 0 boot block (root1: boot0.fd; else 0xE5), block 1 super block, blocks 2..58 the i-list, the root
directory from block 59, then CONTENTS and the files in manifest order; an indirect block follows the first ten blocks of a
file.  The free list is built the way mkfs does it, from the highest block down; free blocks are 0xE5.
"""

import argparse
import csv
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from check_manifest import source  # noqa: E402
sys.path.insert(0, os.path.join(HERE, "..", "tools"))
import reldate  # noqa: E402

BS = 512
NBLK = 1440
ILIST_FIRST = 2
ILIST_BLOCKS = 57
NINODES = ILIST_BLOCKS * 8
ROOT_BLOCK = 59
S_ISIZE = 59            # as written by the original release (not the size of the i-list)
NDIRECT = 10
PPB = BS // 4
FILL = bytes([0xE5]) * BS
FLOPPIES = ["root%d" % i for i in range(1, 6)] + ["usr%d" % i for i in range(1, 10)]
CONTENTS_MAX = 15 * BS  # sa.install reads up to 15 blocks
IFREG, IFDIR = 0o100000, 0o040000


class NoSpace(Exception):
    pass


def parse_mode(m):
    """"-u--751" -> 0o100000|ISUID|0o751 (the type letter d, b, c, - and n of the CONTENTS)."""
    t = {"-": IFREG, "n": IFREG, "d": IFDIR, "b": 0o060000, "c": 0o020000}[m[0]]
    f = (0o4000 if m[1] == "u" else 0) | (0o2000 if m[2] == "g" else 0) | (0o1000 if m[3] == "t" else 0)
    return t | f | int(m[4:7], 8)


def contents_text(rows, keep):
    """The CONTENTS of a floppy; keep(row) says whether a file (mode "-") stays.  Links follow the entry before them."""
    out = []
    cur = None
    prev = False
    for r in rows:
        if r["mode"] == "l":
            if not prev:
                continue
            body = "l " + r["name"]
        else:
            prev = r["mode"][0] != "-" or keep(r)
            if not prev:
                continue
            if r["mode"][0] in "bc":
                body = " ".join([r["mode"], r["uid"], r["gid"], r["major"], r["minor"], r["name"]])
            else:
                body = " ".join([r["mode"], r["uid"], r["gid"], r["name"]] + ([r["diskname"]] if r["diskname"] else []))
        if r["dir"] != cur:
            cur = r["dir"]
            out.append(cur)
        out.append(body)
    return ("\n".join(out) + "\n").encode("ascii")


def counts(nbytes):
    """(data blocks, indirect blocks) of a file: single indirect from block 10, double indirect from 10 + 128."""
    nd = (nbytes + BS - 1) // BS
    if nd <= NDIRECT:
        return nd, 0
    if nd <= NDIRECT + PPB:
        return nd, 1
    kids = (nd - NDIRECT - PPB + PPB - 1) // PPB
    if kids > PPB:
        raise NoSpace("file too large")
    return nd, 2 + kids


def alloc(nd, take):
    """Blocks in the order the first release has them: data 0..9, the indirect block, data 10..137, the double indirect
    block, then an indirect block before each 128 data blocks.  -> (data, indirect list [single, double, children])"""
    data, ind = [], []
    for i in range(nd):
        if i == NDIRECT:
            ind.append(take())
        if i == NDIRECT + PPB:
            ind.append(take())
        if i >= NDIRECT + PPB and (i - NDIRECT - PPB) % PPB == 0:
            ind.append(take())
        data.append(take())
    return data, ind


def freelist(order):
    """The free list as mkfs makes it, blocks freed in this order -> (nfree, list of the super block, {chain block: head})"""
    lst = [0] * 50
    n = 1
    chains = {}
    for b in order:
        if n == 50:
            chains[b] = struct.pack(">h50I", 50, *lst)
            lst = [0] * 50
            lst[0] = b
            n = 1
        else:
            lst[n] = b
            n += 1
    return n, lst, chains


def inode_bytes(mode, nlink, uid, gid, size, data, ind, times):
    addr = list(data[:NDIRECT]) + [0] * (NDIRECT - len(data[:NDIRECT]))
    addr += [ind[0] if len(data) > NDIRECT else 0, ind[1] if len(data) > NDIRECT + PPB else 0, 0]
    raw = struct.pack(">HhHHI", mode, nlink, uid, gid, size)
    raw += b"".join(a.to_bytes(3, "big") for a in addr) + b"\0"
    return raw + struct.pack(">III", *times)


def build_floppy(fl, files, contents_rows, boot, when):
    """-> (image bytes, [names that do not fit]).

    files           [(name on the floppy, data, mode, uid, gid)] in manifest order
    contents_rows   function(set of the names of files that are present) -> CONTENTS bytes
    boot            the first block of the image (or None: 0xE5)
    when            the time of everything
    """
    present = {f[0] for f in files}
    cdata = contents_rows(present)
    cmode, cuid, cgid = 0o100644, 0, 0

    ents = [("CONTENTS", cdata, cmode, cuid, cgid)] + list(files)
    if len(cdata) > CONTENTS_MAX:
        raise NoSpace("CONTENTS of %s is longer than 15 blocks" % fl)

    # names in the root directory
    dirents = [".", ".."] + [e[0] for e in ents]
    ndirb = max(1, (len(dirents) * 16 + BS - 1) // BS)

    # which files fit
    avail = NBLK - ROOT_BLOCK - ndirb
    nofit = []
    need = {}
    for e in ents:
        nd, ni = counts(len(e[1]))
        need[e[0]] = (nd, ni)
    total = 0
    keep = []
    for e in ents:
        n = sum(need[e[0]])
        if total + n > avail:
            nofit.append(e[0])
            continue
        total += n
        keep.append(e)
    if nofit and "CONTENTS" in nofit:
        raise NoSpace("CONTENTS of %s does not fit" % fl)
    if nofit:
        gone = set(nofit)
        present -= gone
        cdata = contents_rows(present)
        keep = [("CONTENTS", cdata, cmode, cuid, cgid)] + [e for e in keep if e[0] != "CONTENTS"]
        dirents = [nm for nm in dirents if nm not in gone]

    # blocks and i-nodes: ascending, the root directory first
    pool = iter(range(ROOT_BLOCK, NBLK))
    claimed = {"/": alloc(ndirb, lambda: next(pool))}
    ino = {"/": 2}
    for k, e in enumerate(keep):
        claimed[e[0]] = alloc(need[e[0]][0], lambda: next(pool))
        ino[e[0]] = 3 + k

    img = bytearray(FILL * NBLK)
    ilist = bytearray(BS * ILIST_BLOCKS)

    def put(num, raw):
        ilist[(num - 1) * 64:num * 64] = raw

    def blk(b, data):
        img[b * BS:(b + 1) * BS] = data.ljust(BS, b"\0")

    put(1, struct.pack(">H", IFREG).ljust(64, b"\0"))	# i-node 1: the one for bad blocks, as mkfs makes it

    # the root directory
    dd = bytearray()
    for nm in dirents:
        dd += struct.pack(">H", ino["/"] if nm in (".", "..") else ino[nm]) + nm.encode("latin-1").ljust(14, b"\0")
    dblocks, dind = claimed["/"]
    for k, b in enumerate(dblocks):
        blk(b, bytes(dd[k * BS:(k + 1) * BS]))
    put(2, inode_bytes(0o40777, 2, 0, 0, len(dd), dblocks, dind, (when,) * 3))

    for name, data, mode, uid, gid in keep:
        d, i = claimed[name]
        for k, b in enumerate(d):
            blk(b, data[k * BS:(k + 1) * BS])
        if i:
            blk(i[0], struct.pack(">%dI" % len(d[NDIRECT:NDIRECT + PPB]), *d[NDIRECT:NDIRECT + PPB]))
        if len(i) > 1:
            kids = i[2:]
            blk(i[1], struct.pack(">%dI" % len(kids), *kids))
            rest = d[NDIRECT + PPB:]
            for k, kb in enumerate(kids):
                part = rest[k * PPB:(k + 1) * PPB]
                blk(kb, struct.pack(">%dI" % len(part), *part))
        put(ino[name], inode_bytes(mode, 1, uid, gid, len(data), d, i, (when,) * 3))

    # free blocks: the list, highest first
    used = {b for d, i in claimed.values() for b in d + i}
    free = [b for b in range(NBLK - 1, ROOT_BLOCK - 1, -1) if b not in used]
    nfree, lst, chains = freelist(free)
    for b, head in chains.items():
        blk(b, head)

    # block 0 and the super block
    freeinos = list(range(3 + len(keep), NINODES + 1))
    s = bytearray(BS)
    struct.pack_into(">HIh", s, 0, S_ISIZE, NBLK, nfree)
    struct.pack_into(">50I", s, 8, *lst)
    struct.pack_into(">h100H", s, 208, len(freeinos[:100]), *(freeinos + [0] * 100)[:100])
    struct.pack_into(">IIHhh", s, 414, when, len(free), len(freeinos), 1, 72)
    s[428:434] = fl.encode().ljust(6, b"\0")
    s[434:440] = b"1".ljust(6, b"\0")
    blk(0, boot if boot is not None else FILL)
    blk(1, bytes(s))
    img[ILIST_FIRST * BS:(ILIST_FIRST + ILIST_BLOCKS) * BS] = ilist
    return bytes(img), nofit


def exact(path, cache={}):
    """isfile with the case of every name checked: on a case-insensitive volume a file of another case is not this one."""
    d, n = os.path.split(path)
    if d not in cache:
        try:
            cache[d] = set(os.listdir(d))
        except OSError:
            cache[d] = set()
    return n in cache[d] and os.path.isfile(path)


def pack_file(pack, path):
    with tempfile.TemporaryDirectory() as t:
        shutil.copyfile(path, os.path.join(t, "f"))
        r = subprocess.run([os.path.abspath(pack), "f"], cwd=t, capture_output=True)
        z = os.path.join(t, "f.z")
        if not os.path.isfile(z):
            return None, r.stdout.decode("latin-1", "replace").strip()
        return open(z, "rb").read(), ""


DSKCONV_MIN = (1, 5, 22)
CONV = {"cqm": "copyqm", "td0": "tele"}	# extension -> libdsk driver


def check_dskconv(path):
    """The dskconv of libdsk must be at least DSKCONV_MIN (older ones lack the CopyQM and TeleDisk writers); -> error text or None."""
    try:
        out = subprocess.run([path, "--version"], capture_output=True, text=True).stdout
    except OSError as e:
        return "dskconv %s: %s" % (path, e.strerror)
    m = re.search(r"libdsk version (\d+)\.(\d+)\.(\d+)", out)
    if not m:
        return "dskconv %s: no libdsk version found" % path
    if tuple(map(int, m.groups())) < DSKCONV_MIN:
        return "dskconv %s: libdsk %s is too old, %s or newer is needed" % (path, ".".join(m.groups()), ".".join(map(str, DSKCONV_MIN)))
    return None


def fixtime(path):
    """the time of the conversion in the head of a CopyQM image (107: time, 109: date as DOS has them; 132: the checksum, the sum of the
    133 bytes is 0) becomes that of the release, so that two runs give the same file; -> error text or None"""
    t = time.gmtime(reldate.seconds())
    with open(path, "r+b") as f:
        h = bytearray(f.read(133))
        if h[:2] != b"CQ" or sum(h) & 0xFF:
            return "%s: not the head of a CopyQM image" % os.path.basename(path)
        h[107:111] = struct.pack("<HH", t.tm_hour << 11 | t.tm_min << 5 | t.tm_sec // 2, t.tm_year - 1980 << 9 | t.tm_mon << 5 | t.tm_mday)
        h[132] = -sum(h[:132]) & 0xFF
        f.seek(0)
        f.write(h)
    return None


def convert(dskconv, raw, ext, fmt="ibm720"):
    """RAW -> .cqm or .td0 beside it; fmt is a libdsk format name: ibm720 (720 KB floppies) or p8000udos (libdskrc in this
    directory: 80x2x16x256, the start disk); -> error text or None."""
    out = raw[:-3] + ext
    if os.path.exists(out):
        os.remove(out)
    with tempfile.TemporaryDirectory() as home:	# libdsk reads the formats of its user from $HOME/.libdskrc
        shutil.copy(os.path.join(HERE, "libdskrc"), os.path.join(home, ".libdskrc"))
        r = subprocess.run([dskconv, "-format", fmt, raw, out, "-otype", CONV[ext]], capture_output=True, text=True,
                           env=dict(os.environ, HOME=home))
    if r.returncode or not os.path.isfile(out):
        return "%s: dskconv failed: %s" % (os.path.basename(out), (r.stdout + r.stderr).strip())
    return fixtime(out) if ext == "cqm" else None


def run(args):
    manifest = list(csv.DictReader(open(os.path.join(HERE, "manifest.csv"))))
    when = reldate.seconds()
    os.makedirs(args.out, exist_ok=True)
    boot0 = os.path.join(args.floppies, "boot0.fd")
    missing, errors = [], []
    convs = [e for e in (args.convert or "").split(",") if e]
    for e in convs:
        if e not in CONV:
            print("error: --convert: unknown format %s (cqm, td0)" % e, file=sys.stderr)
            return 1
    if convs:
        err = check_dskconv(args.dskconv)
        if err:
            print("error: " + err, file=sys.stderr)
            return 1
    todo = args.only.split(",") if args.only else FLOPPIES
    for fl in todo:
        rows = [r for r in manifest if r["floppy"] == fl]
        files = []
        got = {}
        lost = {}
        for r in rows:
            if r["mode"] == "l" or r["mode"][0] != "-":
                continue
            src = source(args.tree, r)
            rel = os.path.relpath(src, args.tree)
            data = None
            if exact(src):
                data = open(src, "rb").read()
            elif src.endswith(".z") and exact(src[:-2]):
                data, why = pack_file(args.pack, src[:-2])
                if data is None:
                    errors.append("%s: pack %s: %s" % (fl, rel[:-2], why))
            if data is None:
                lost.setdefault(r["name"], []).append(rel)
            elif r["name"] in got:	# one file of the floppy for two places (usr5 sysparm.h): the sources must be the same
                if got[r["name"]] != data:
                    errors.append("%s: %s: the sources for %s differ" % (fl, rel, r["name"]))
            else:
                got[r["name"]] = data
                files.append((r["name"], data, parse_mode(r["mode"]), int(r["uid"]), int(r["gid"])))
        missing += ["%s: missing %s" % (fl, p) for n, ps in lost.items() if n not in got for p in ps]
        boot = None
        if fl == "root1":
            if os.path.isfile(boot0):
                boot = open(boot0, "rb").read()
            else:
                missing.append("%s: missing boot0.fd (make -C src floppies)" % fl)
                boot = b""
        names = {f[0] for f in files}

        def crows(present, rows=rows, names=names):
            return contents_text(rows, lambda r: r["name"] in present and r["name"] in names)

        try:
            img, nofit = build_floppy(fl, files, crows, boot, when)
        except NoSpace as e:
            errors.append("%s: %s" % (fl, e))
            continue
        missing += ["%s: does not fit: %s" % (fl, n) for n in nofit]
        with open(os.path.join(args.out, fl + ".raw"), "wb") as f:
            f.write(img)
        for e in convs:
            err = convert(args.dskconv, os.path.join(args.out, fl + ".raw"), e)
            if err:
                errors.append(err)
    for m in missing + errors:
        print("error: " + m, file=sys.stderr)
    print("%d images in %s, %d files missing, %d errors" % (len(todo), args.out, len(missing), len(errors)))
    return 1 if missing or errors else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--tree", required=True)
    ap.add_argument("--floppies", required=True)
    ap.add_argument("--pack", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--only")
    ap.add_argument("--convert", help="also write these formats beside the RAW images: cqm, td0 (comma separated)")
    ap.add_argument("--dskconv", default="dskconv", help="dskconv of libdsk %s or newer" % ".".join(map(str, DSKCONV_MIN)))
    sys.exit(run(ap.parse_args()))


if __name__ == "__main__":
    main()
