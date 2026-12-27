# The tapes of ZEUS 3.21 (increments 270, 292)

    python3 mkupdate.py --tree INSTALL.zeus --slibc slibc-tape.a --out zeus-3.21-upgrade.tap [--compare ORIGINAL.tap]
    python3 mktape.py --tree INSTALL.zeus --built DIR --update --out zeus-3.21-update-install.tap
    python3 mktape.py --tree ZEUS321_ROOT --built DIR --out zeus-3.21-install.tap --compare ORIGINAL.tap

1. The tape "ZEUS 3.21 UPDATE", byte-identical with the original (`tapes/images/zeus-3.21-upgrade.tap`).
2. The installation tape of 3.21 with the update in it. It never existed and has no original (GEN-14); its checksum in `host/release/images-zeus321.sha256` is that of the release. The tables stay those of the original tape;
   `--update` lays over them what INSTALL of the update does (`class Update`). Against the original tape only the files of the update, `LIB1`, `slibc.a`, the kernel, the directories with new names, their lists `.contents`
   and the dates of the dumps differ.
3. The original installation tape, from the root of ZEUS 3.21: the proof that the tool and its tables are still right (the tree of this branch no longer has the files of 3.21; the tape from the sources: the tag `v3.21`).

`INSTALL.zeus`: the install tree of the ZEUS build (`make install VARIANT=zeus`, `install.zeus` of `host/tools/checkall.sh -b`). The third is byte-identical with the original
(`tapes/images/zeus-3.21-install.tap` of github.com/tpaxia/Zilog_S8000, below `MAME_S8000`), which is needed for `--compare` only.

| File | Purpose |
|---|---|
| `mktape.py` | Makes the tape. |
| `mkupdate.py` | Makes the update tape. |
| `update/` | `update.csv`: the members of the update tape in their order, with mode, owner, date, the rest behind the end of the file and the place in the tree; `INSTALL`: its script. |
| `zeustape.py` | The formats: SIMH `.tap`, the output of `dump` and of `tar`, with what they leave of their buffers in the unused parts. |
| `install/tape.csv` | The 18 files of the tape in their order, the size of their records, the dates and labels of the dumps. |
| `install/NAME.csv` | A dump: a line per inode (mode, owner, times, block addresses, path). A package: a line per member of the tar file. |
| `install/NAME.dir` | A dump: the entries of its directories, deleted ones with inode 0. |
| `contents.csv` | The lists `.contents` of upkeep(M) that do not follow the rule (below): three of learn. |
| `missing/` | **What only the tape has** in an old version: the data of the original, 1:1. The column `source` names the file; empty: the file `path` of the install tree. |
| `extract_tape.py` | One-time reader of the original; wrote `install/` and `missing/`. Never used at build time. |

The lists `.contents` (94, binary: mode, uid, gid, name of 16 bytes per entry) are made, not stored: every entry of the directory in its order, as `upkeep -i`; in a package its members in the order of the tar file.

`missing/` holds 3 files, which stay (owner 2026-12-25): `crontab`, `tmac.m` and `tmac.v` as the level 0 dump has them, older than those of 3.21 (level 1 replaces them; they are on no installed disk).

Everything else comes from the tree (increment 272). A program that is only on the tape (`boot0`, `sawbz`, `samkfs`, `sarestor`) is built by `make tape TAPE=DIR` in `src/zeus/cmd`;
`mktape.py --built DIR` takes it from there.
