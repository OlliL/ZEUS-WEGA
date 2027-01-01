#!/usr/bin/env python3
"""mkstart.py - build the WEGA start disk (a UDOS disk, 80 cylinders x 2 sides x 16 sectors of 256 bytes) as a RAW image.

  mkstart.py --out OUTDIR --tree PREFIX --floppies DIR [--convert cqm,td0] [--dskconv PATH] [--files DIR]

  --out       the image is written to OUTDIR/start.raw
  --tree      the install tree (PREFIX of "make install"): the files of TREE below (boot, sa.*)
  --floppies  the directory of "make -C src floppies": the files of FLOPPIES below (boot0.*, the kernel wega of the start disk,
              the text variants of src/wega/etc/start, LF there, CR on the disk)
  --files     the other files of the disk (default: start/files in this directory: the UDOS programs, the firmware, the
              coupling software WEGA, README, OS.INIT; binaries kept, owner 2026-12-20)
  --convert   also write CopyQM (.cqm) and/or TeleDisk (.td0), see mkfloppies.py (libdsk 1.5.22 or newer, format p8000udos)

start.csv lists the files in the order of the directory: the descriptor attributes (type, properties, record length, block
length, entry point, records, bytes in the last record, dates with their two filler bytes, the bytes 28H..7FH) and the name of
the file below start/files.  The row DIRECTORY holds the attributes of the directory itself.  start/system.bin holds the
sectors of the UDOS system (boot sector, loader, GET/SAVE package: the sectors of UDOS 3.1 that belong to no file) at the
sectors of start/system.csv.  The files are written the way UDOS does it (udosfs.py): records padded with FFH.
A file the build makes (TREE, FLOPPIES) has its length from what was built and the date of the release (src/RELEASE_DATE), as the directory; the programs of UDOS
and the firmware keep their dates.
A file of start.csv that is missing in start/files is left out; at the end it is listed and the exit status is 1.
"""

import argparse
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "tools"))
import udosfs as U  # noqa: E402
import mkfloppies as M  # noqa: E402

DISK_NAME = "WEGA-STARTDISK"
# the files that the build makes: from the install tree and from the directory of "make floppies"
TREE = ("boot", "sa.cat", "sa.diags", "sa.format", "sa.install", "sa.mkfs", "sa.shipdisk", "sa.timer", "sa.verify")
FLOPPIES = ("boot0.fd", "boot0.rm", "boot0.ud", "wega", "mfs", "rc_csh", "checklist", "INSTALL")
TEXT = "20"	# the descriptor type of a text file: CR line ends


def le2(v):
    return bytes([v & 0xFF, v >> 8])


def built(size, rl, text):
    """records, bytes in the last record and the tail of the descriptor (28H to 7FH) for a file of size bytes that the build makes: the length and the last
    address (16 bits each), a text file with the FFH behind its end"""
    nrec = max((size + rl - 1) // rl, 1)
    n = size + text
    return nrec, size - (nrec - 1) * rl, b"\0\0" + le2(n & 0xFFFF) + bytes(4) + b"\xff" * 74 + b"\0\0" + le2(n - 1 & 0xFFFF) + b"\0\0"


def run(args):
    rows = list(csv.DictReader(open(os.path.join(HERE, "start.csv"))))
    files = args.files or os.path.join(HERE, "start", "files")
    convs = [e for e in (args.convert or "").split(",") if e]
    for e in convs:
        if e not in M.CONV:
            print("error: --convert: unknown format %s (cqm, td0)" % e, file=sys.stderr)
            return 1
    if convs:
        err = M.check_dskconv(args.dskconv)
        if err:
            print("error: " + err, file=sys.stderr)
            return 1
    os.makedirs(args.out, exist_ok=True)
    out = os.path.join(args.out, "start.raw")
    today = M.time.strftime("%y%m%d", M.time.gmtime(M.reldate.seconds()))
    U.format_disk(out, today, DISK_NAME)
    d = U.Disk(out)
    sysb = open(os.path.join(HERE, "start", "system.bin"), "rb").read()
    syss = [(int(r["sector"]), int(r["track"])) for r in csv.DictReader(open(os.path.join(HERE, "start", "system.csv")))]
    for k, a in enumerate(syss):
        d.put(a, sysb[k * U.SECT:(k + 1) * U.SECT])
    d.save_map(d.used() | set(syss))
    missing, errors = [], []
    for r in rows:
        if r["name"] == "DIRECTORY":	# the directory exists since the format; its attributes
            dd = bytearray(d.sector(U.DIR_DESC))
            dd[0x0C], dd[0x13] = int(r["type"], 16), int(r["props"], 16)
            d.put(U.DIR_DESC, dd)
            continue
        src = files
        if r["name"] in TREE:
            src = args.tree
        elif r["name"] in FLOPPIES:
            src = args.floppies
        path = os.path.join(src, r["store"])
        if not os.path.isfile(path):
            missing.append("missing %s (%s)" % (r["name"], path))
            continue
        rl = int(r["rl"], 16)
        data = open(path, "rb").read()
        if src == args.floppies and r["type"] == TEXT:
            data = data.replace(b"\n", b"\r")
        if src != files:
            nrec, count, tail = built(len(data), rl, r["type"] == TEXT)
            dates = {0x18: today.encode() + b"\xff\0", 0x20: today.encode() + b"\xff\0"}
        else:
            nrec, count, tail = int(r["records"]), int(r["count"]), bytes.fromhex(r["tail"])
            dates = {0x18: r["created"].encode("latin-1") + bytes.fromhex(r["cfill"]), 0x20: r["changed"].encode("latin-1") + bytes.fromhex(r["mfill"])}
        if len(data) > nrec * rl:
            errors.append("%s: %d bytes are more than %d records of %d" % (r["name"], len(data), nrec, rl))
            continue
        data = data.ljust(nrec * rl, b"\xff")
        desc_set = dict(dates)
        desc_set[0x11] = le2(int(r["blen"], 16))
        desc_set[0x14] = le2(int(r["entry"], 16))
        try:
            d.write_file(r["name"], int(r["type"], 16), rl, data, count, "000000", props=int(r["props"], 16),
                         desc_tail=tail, secret=bool(int(r["secret"])), desc_set=desc_set)
        except OSError as e:
            errors.append("%s: %s" % (r["name"], e))
    d.save()
    for e in convs:
        err = M.convert(args.dskconv, out, e, "p8000udos")
        if err:
            errors.append(err)
    for m in missing + errors:
        print("error: " + m, file=sys.stderr)
    print("start disk in %s, %d files missing, %d errors" % (args.out, len(missing), len(errors)))
    return 1 if missing or errors else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", required=True)
    ap.add_argument("--tree", required=True)
    ap.add_argument("--floppies", required=True)
    ap.add_argument("--files")
    ap.add_argument("--convert", help="also write these formats beside the RAW image: cqm, td0 (comma separated)")
    ap.add_argument("--dskconv", default="dskconv", help="dskconv of libdsk %s or newer" % ".".join(map(str, M.DSKCONV_MIN)))
    sys.exit(run(ap.parse_args()))


if __name__ == "__main__":
    main()
