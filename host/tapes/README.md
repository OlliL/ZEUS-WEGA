# The installation tape of ZEUS 3.21 (increment 270)

    python3 mktape.py --tree INSTALL.zeus --out zeus-3.21-install.tap [--compare ORIGINAL.tap]

`INSTALL.zeus`: the install tree of the ZEUS build (`make install VARIANT=zeus`, `install.zeus` of `host/tools/checkall.sh -b`). The result is byte-identical with the original
(`tapes/images/zeus-3.21-install.tap` of github.com/tpaxia/Zilog_S8000, below `MAME_S8000`), which is needed for `--compare` only.

| File | Purpose |
|---|---|
| `mktape.py` | Makes the tape. |
| `zeustape.py` | The formats: SIMH `.tap`, the output of `dump` and of `tar`, with what they leave of their buffers in the unused parts. |
| `install/tape.csv` | The 18 files of the tape in their order, the size of their records, the dates and labels of the dumps. |
| `install/NAME.csv` | A dump: a line per inode (mode, owner, times, block addresses, path). A package: a line per member of the tar file. |
| `install/NAME.dir` | A dump: the entries of its directories, deleted ones with inode 0. |
| `contents.csv` | The lists `.contents` of upkeep(M) that do not follow the rule (below): three of learn. |
| `missing/` | **What we have no source for yet**: the data of the original, 1:1. The column `source` names the file; empty: the file `path` of the install tree. |
| `extract_tape.py` | One-time reader of the original; wrote `install/` and `missing/`. Never used at build time. |

The lists `.contents` (94, binary: mode, uid, gid, name of 16 bytes per entry) are made, not stored: every entry of the directory in its order, as `upkeep -i`; in a package its members in the order of the tar file.

`missing/` holds 23 files:

- `sawbz`, `samkfs`, `sarestor`: the programs of the tape that are on no disk.
- `root0/`, `root1/`, `usr0/`, `usr1/` (the dumps): the frame files (`.profile`, `etc/termcap`, `usr/src/*.c` ...) and the versions of `crontab`, `tmac.m` and `tmac.v`
  that only the level 0 dump has (level 1 replaces them).

Increment 272 empties it: when the tree has a file, `mktape.py` says so; then empty its column `source` and delete it. A program that is only on the tape is built by
`make tape TAPE=DIR` in `src/zeus/cmd`; `mktape.py --built DIR` takes it from there before it looks in `missing/` (now: `boot0`).
