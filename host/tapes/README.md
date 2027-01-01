# The installation tape of ZEUS (increments 270, 320)

    python3 mktape.py --tree INSTALL.zeus --built DIR --out zeus-4.0-install.tap

`INSTALL.zeus`: the install tree of the ZEUS build (`install.zeus` of `host/tools/checkall.sh -b`), the manual pages packed (`src/packman.sh`) or plain.
`DIR`: the programs that are only on the tape (`boot0`, `sawbz`, `samkfs`, `sarestor`), built by `make tape TAPE=DIR` in `src/zeus/cmd`. `host/release/zeus-images.sh` does all of it.

The tape has the 18 files of 3.21 in their order, so that its installation manual and `/etc/package` fit, and the package `net` behind them; the head of `mktape.py` names them. The whole of `/` and of `/usr` is in the dumps of level 0; those of level 1
behind them hold nothing and are there because `sarestor` reads two for each. (Zilog had split the system into a common and a special part. The original tape and the tool that makes it byte for byte: the tag `v3.21`.)

| File | Purpose |
|---|---|
| `mktape.py` | Makes the tape, reads it back and compares it. |
| `manifest.csv` | What is on the tape and the disks: path, mode, owner, links, devices, and the package. **A new program of ZEUS gets its line here**, then `host/release/mkexpected.py --zeus write TREE`. |
| `zeusfiles.py` | Reads the manifest with the contents of the tree, fills a file system, compares one. Also for `host/release/mkzeusdisk.py`: the disks are made from the tree, not from the tape. |
| `zeustape.py` | The formats: SIMH `.tap`, the output of `dump` and of `tar`. |

Every time on the tape and the disks is that of `src/RELEASE_DATE`. The lists `.contents` of upkeep(M) are made: every entry of the directory by name, in a package those of the package.

The package `net` (4.0) is the last file of the tape: the files of the floppies net1 and net2 of WEGA with the modules of ZEUS for the kernel. What belongs in `/etc` lies below `/z/net/etc` there and `/z/net/netinst` copies it, if it is not
there yet; the manifest has it under `/etc`, as it is installed. `mktape.py` holds the sizes against `/etc/package`.

The proof: the installation from the tape in MAME and its disk against the one of `mkzeusdisk.py` (`make -C host zeus-images-test`).
