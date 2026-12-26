# Installation floppies (increment 180)

Builds the WEGA installation floppies **root1..root5** and **usr1..usr9** as RAW images (720 KB = 1440 blocks of
512 bytes, 80 cylinders, 2 heads, 9 sectors) from the install tree, without the emulator. doc1 and doc2 (manuals) are not
part of it.

## Quick start

```sh
# all of it in one: make -C host release (host/release/release.sh: build/wega/images, build/out/wega)
# 1. the install tree (PREFIX) comes from "make install" / host/tools/checkall.sh -b
# 2. what the floppies and the start disk need besides it (boot0.*, the kernel of the start disk, the text variants) and the host pack
make -C src floppies FLOPPIES=/path/to/floppies
make -C host/pack

# 3. the floppies and the start disk
python3 mkfloppies.py --tree PREFIX --floppies /path/to/floppies --pack ../pack/pack --out OUT
python3 mkstart.py --tree PREFIX --floppies /path/to/floppies --out OUT
python3 mkpkg.py --tree PREFIX --out OUT
```

On macOS the file system is case-insensitive by default (`etc/INIT` and `etc/init` both exist in the tree): the tree and the
output must be on a case-sensitive volume (`sh host/tools/macvol.sh`). The writer checks the exact case of every name.

## Files

| File | Purpose |
|---|---|
| `manifest.csv` | What lies on which floppy. **Maintained by hand.** Columns: `floppy,dir,mode,uid,gid,major,minor,name,diskname`. |
| `mkfloppies.py` | The writer. |
| `check_manifest.py PREFIX` | Lists the manifest files an install tree lacks (exit 1 if any). Also provides `source()` for the writer. |
| `packages.csv`, `mkpkg.py` | The floppies of the packages for /z: learn1, learn2, games, see below. |
| `start.csv`, `start/`, `mkstart.py` | The start disk, see below. |

### manifest.csv

One line per entry. `dir` is the directory below the prefix (root floppies: below `PREFIX`, usr floppies: below
`PREFIX/usr`). `mode` is the CONTENTS notation: type (`-` file, `n` empty file, `d`, `b`, `c`, `l` link to the previous
entry), flag characters `u`, `g`, `t`, then three octal digits. `name` is the name **on the floppy**, `diskname` (optional)
the name on the target disk; the source in the tree is `dir/(diskname or name)`. A name `X.z` on the floppy without such a
file in the tree is made by packing `X` with the host `pack` (the man pages). CONTENTS of every floppy is generated from
this file. A file of the manifest that is missing in the tree, or does not fit, is left out of the image and its CONTENTS;
it is listed at the end and the exit status is 1 (the images are written anyway).

### Image layout (as the originals, `mkfs`-style)

Block 0 boot block (root1: `boot0.fd`, else 0xE5), block 1 super block, blocks 2..58 i-list (i-node 1: mode 0x8000, the one for bad blocks, as `mkfs`), root directory from block 59,
then CONTENTS and the files in manifest order. An indirect block follows the first ten data blocks of a file, a double
indirect block the next 128. The free list is built the way `mkfs` does it (highest block first, chain blocks of 50
entries); free blocks are 0xE5.

### Times

Everything has the time `$SOURCE_DATE_EPOCH`, default 600000000 (01/05/89), as on the disks (`host/release/mkdisk.py`): two runs give the same image.

## Options of mkfloppies.py

| Option | |
|---|---|
| `--tree PREFIX` | the install tree |
| `--floppies DIR` | directory of `make -C src floppies` (`boot0.fd`) |
| `--pack PACK` | host `pack` (`host/pack/pack`) |
| `--out DIR` | images are written to `DIR/<floppy>.raw` |
| `--only a,b` | only these floppies |
| `--convert cqm,td0` | also write CopyQM (`.cqm`) and/or TeleDisk (`.td0`) beside the RAW images |
| `--dskconv PATH` | the `dskconv` of libdsk; **1.5.22 or newer** is required (checked, else an error). Homebrew has only 1.4.2 without `dskconv`: build libdsk from seasip.info. |

The conversion is `dskconv -format ibm720 X.raw X.cqm -otype copyqm` (`tele` for TeleDisk). The geometry must be given,
otherwise `dskconv` guesses 180 KB and truncates. CopyQM files differ from the originals only in 8 header bytes (creation
time, two geometry bytes, one checksum byte); they are not byte-identical, only the RAW images are the aim. TeleDisk
output is reproducible.

Exit status 1 and a message at the end for: missing files, a file that does not fit (`does not fit: NAME`), a missing
`boot0.fd`, differing sources for one floppy file, a failed pack or conversion.

## Byte identity with WEGA 3.1

Not here any more (owner 2026-12-25): the originals had left-overs of deleted files in 643 free blocks, i-nodes and directory entries, and a layout of their own; the tables that brought
them back (`legacy/`) are deleted. The 14 floppies and the start disk of 3.1, byte for byte the originals, are made by the tag `v3.1-wega`.

## The packages for /z (owner 2026-12-25)

What does not belong to the system comes as the software for WEGA always did (the pattern: WEGA-EMSCP): a tar written straight onto a floppy, with README and INSTALL (`src/wega/pkg/FLOPPY/`, German).
`learn1`: the program and the German courses; `learn2`: the courses there are only in English; `games`; `net1`, `net2`: the network (4.0): programs, servers, tables and pages; the modules for sysgen, headers and libraries. `make install` puts the files into `PREFIX/z` (ZEUS: /usr/games, /usr/lib/learn), the manual pages into
/usr/man; `packages.csv` says what lies on which floppy, `mkpkg.py` writes them and the sizes into INSTALL. The files of net1 for /etc go to /z/net/etc; `/z/net/netinst` copies those that are not in /etc yet. On WEGA, the floppy in drive 1, as the super-user: `cd /tmp ; tar -xv README INSTALL ; csh INSTALL`.

## The start disk (increment 180)

`w31start` is a UDOS disk (80 cylinders x 2 sides x 16 sectors of 256 bytes), built by `mkstart.py` (`--out DIR [--tree PREFIX
--floppies DIR] [--convert cqm,td0] [--dskconv PATH]`; CopyQM/TeleDisk with the libdsk format `p8000udos` of `libdskrc`). `start.csv` is the manifest (the files in the
order of the directory, descriptor attributes, dates); the files the build makes come from the install tree (`boot`, `sa.*`) and from the directory of
`make floppies` (`boot0.*`, the kernel `wega` of `src/wega/uts/conf`, the text variants `mfs`, `rc_csh`, `checklist`, `INSTALL` of
`src/wega/etc/start`, LF there, CR on the disk); `start/files/` holds the data of the others 1:1 (UDOS programs, firmware, `DO`, `DAY`,
`README`, `OS.INIT`, the coupling software `WEGA` as `WEGA.koppel`: binaries, owner 2026-12-20), `start/system.bin` with `system.csv` the 38 sectors of the UDOS system that belong to no file. A missing file is
listed at the end (exit 1). The file system is `host/tools/udosfs.py`.

## Known / open

- The `.cqm` of `dskconv` holds the time of its writing: two runs differ there (the `.td0` does not).
- The installation with `sa.install` from the start disk and the 14 floppies in MAME: `host/release/installtest.py` (2026-12-21: the
  disk holds the expected list).
