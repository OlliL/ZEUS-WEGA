# Changelog

One entry per release, seen from the release before it. Each program in short form; a fixed bug names its issue.
The entries stand by the place of their source: common, wega or zeus, there cmd (programs), lib (libraries, headers), uts (kernel), etc (files).
An entry with "(ZEUS only)" or "(WEGA only)" concerns the build for this system; the other build stays as WEGA 3.1 there.

Checked against the history: every commit of `d618be3e..1929601c` (from the tag `v3.1-wega` on, branch `zeus321`; checked 2026-12-23: the commit texts,
every changed source, the installed files against WEGA 3.1, the closed and fixed issues). What these commits add or fix stands below; the next check
begins behind `1929601c`.

## 3.21

The programs, libraries and passes not named here: as in WEGA 3.1; the SCCS lines and the copyright are those of ZEUS (WEGA had put `87wega3.2` or blanks in their place).

### common: src/common, the sources of both systems

#### common/cmd

##### New Features

- **300**, **300s**, **450** (new): filters for the printing terminals DASI 300, 300s and 450; **greek** (new) picks the one of `-T` or `$TERM`.
- **acctcms**, **acctprc2**: a click of memory has 256 bytes: the K core figures are four times those of WEGA 3.1.
- **acctcom** is in `/bin` (WEGA 3.1: `/usr/bin`).
- **acctprc1**: the holidays come from `/usr/lib/acct/holidays` as those of acctcon1 (WEGA 3.1: the table of 1983 in the program).
- **adb**: `F` shows a double right (WEGA 3.1 converted its first half as a float).
- (ZEUS only) **adb**: the version line and the name of the kernel are those of the system (S8000, `/zeus`).
- **adduser**: finds the free user number in one pass over the numbers in use; an empty answer or one of several words is no syntax error any more.
- **admin**: a name given twice with `-a` is entered once, one already in the list is not entered again.
- **at**: a memo file for the shell sets the variables of the environment with quotes and exports them.
- **bcheck** shows its copyright line.
- **cas**: the operator `^C` (complement of a constant expression); `^S` and `^O` no longer choose the short address form of an instruction by themselves; `-v` says "Z8000 assembler".
- **cc**, **scc**: one program, scc by its name or by `-Z`; `-g` (cparse, codgen, `-lg`), `-W<pass>,<flags>` (p, 0, 1, 2, a, l), `-Tv<file>` (the libc); flags for popt (`-:o`) arrive; the messages name the pass that failed. `-F` runs `/z/bin/lib/fas` (WEGA 3.1: fpf) and links libfpc.a and libfp.a; `-a` takes the letters p, 0, 1, 2, a, l, and `-B` alone is /lib/n (known: [#596], [#597]).
- **ckpacct**: takes a new `/usr/adm/pacct` from 1000 blocks on (WEGA 3.1: 800).
- **clear** (new): clears the screen of the terminal (`$TERM`, termcap).
- **code**: the option `-o` shows the codes in octal.
- **codgen**, **scodgen**: Fortran functions with several entries (`-F`, the command `N` of the intermediate file); structures of up to 4 bytes are taken from registers at the entry of a function; 119 formal parameters (WEGA 3.1: 10); the ascii table of the symbols holds 6500 bytes (4500); a file name as argument is an error; after a fatal error the exit status is 3 (64).
- **cparse**, **scparse**: a static variable without a value goes to the `.bss`; WEGA 3.1 wrote zeros into the data.
- **cparse**, **scparse**: HUP, INT and TERM are not caught any more; a file that cannot be made is a compiler error ("can't access intermediate file").
- **cparse**, **scparse**: segmented programs; string constants wait in a file (`NAME.T`, unlinked at once), not in memory; the buffer of one holds 800 bytes (WEGA 3.1: 512); 175 parameters and members on the stack (150), 150 break and continue labels (100), 950 entries of the dimension table (1000); option `-f` with the name of the source.
- **cpio**: the option `-h` swaps the bytes of the binary headers (an archive of a machine with the other byte order).
- **cpp**: names are significant to 64 characters (WEGA 3.1: 8).
- **csh**: `setenv` refuses more than 4000 bytes of environment ("Would exceed string limit"); control characters are written as they are (WEGA 3.1: `^X`); the values taken over from the environment at the start are quoted, an error there does not end the shell.
- **ct**: the option `-V` for a Vadic dialer; the line is set with termio.
- **cu**: `V` is allowed in a number (`ATDV...`), a number ends with a carriage return (WEGA 3.1: `<`).
- **datem**: years from 70 on (WEGA 3.1: 81).
- **df**: several options in one argument; the free blocks and i-nodes come from `ustat` or the super block, only `-f` walks the free list; "is not a file system" for a device without one; `-t` prints the total blocks and i-nodes; it no longer needs `/dev/kmem` ([#324]).
- **dqueuer**: a signal like SEGV or PIPE is written to the log before the daemon ends; `xq -s` removes the copy of the cancelled file.
- **ed**: `s/x/y/N` replaces the N-th match of a line (1 to 512); `-p STRING` sets the prompt; tab specifications (`<:t...:>`, fspec) in the first line of a file; `w` asks again when the file system is nearly full, writes an empty buffer and keeps the mode of the file; a hangup saves to `$HOME/ed.hup` when `ed.hup` cannot be made here; after a file with illegal characters `w` and `q` warn first.
- **ex**, **edit**, **vi**, **view**: a line to clear outside the screen is taken as its first or last line; WEGA 3.1 gave up with "Internal error: vclreol".
- **file**: "executable , not stripped , ".
- **flow**: the option `-I` for cpp (at most eight), in front or between the files.
- **fsck**: the free list spacing assumed without one in the super block is 7 102 (WEGA 3.1: 9 72), up to 256 blocks in a cylinder.
- (ZEUS only) **fsdb**, **kdb**, **quot**, **timex**, **ps**, **pstat**, **fsck**, **init**, **xq**, **plzcg**, **LOAD** name ZEUS, `/zeus` and Z8000.
- **gets**: an empty line gives the argument (the default) instead; WEGA 3.1 never wrote it.
- **getty**: speed 8 (4800 baud); the speeds 0 and 1 are 300 and 1200 baud for the whole login (WEGA 3.1 changed the speed behind the name); VTIME 0 while the name is read.
- **init**: no message of `perror` for a file or a program that does not open.
- **labelit**: the tape names of streamer and cartridge drives, tapes of `finc`, the i-node number of `ff` (`-n FF_INODE`), the number of i-nodes.
- **last** (new): the logins and logouts of `/usr/adm/wtmp`, the newest first, of all or of the users and terminals named; `-f FILE` reads another file.
- **leave** (new): calls when it is time to go (`leave hhmm`): 5 minutes and 1 minute before, at the time, then every minute until the user logs out.
- **lint**: its own name of the standard library is `unix` (WEGA 3.1: `wega`).
- **local**: only from the login shell ("Not login shell"); the commands for the local system (`local CMD`, in no manual) of WEGA 3.1 are gone; the `remote` of WEGA did not know them.
- **lp_nf**, **text_nf**: the file goes to the printer byte by byte (they dropped spaces at the end of a line and wrote overstrikes on a line of their own); they count no pages.
- **m4**: the name `unix` is defined, so that a file can test for it with `ifdef` (ZEUS and WEGA; on WEGA in addition to `wega`, which WEGA 3.1 had).
- **man**: without `/usr/man` the first directory of `/usr/lib/man.paths` that exists is taken.
- **mkfs**: the interleave without an argument is 9 (WEGA 3.1: 1).
- **mm**, **mmt**, `/usr/lib/macros/vmca`: the packages of System V (mmn 10.131, mmt 15.130, vmca 1.9), without comments and spare blanks; the strings `*-` and `An` are gone, `Tm` (trademark) is new in vmca; Bell Laboratories is the company name again unless `.AF` sets it.
- **more**, **page**: an unknown option gives the usage message.
- (ZEUS only) **more**: the help is in English.
- **mount**, **umount**, **setmnt**: 64 mounted file systems (WEGA 3.1: 40).
- **nq**, **lpr**: the temporary request file has a name of its own.
- **popt**, **spopt**: no byte shift by 8 is rewritten in front of a jump; a call through a register (`@rN`) counts as a use of it; spopt writes the entries of a switch table as `.addr` (WEGA 3.1: `.long`).
- **putfile**: a directory is refused with a message.
- **remote**: a read of the line does not end after a second without a character (VTIME 0; WEGA 3.1: 10).
- **scodgen**: every operand of the stack frame is relative to `_stkseg`.
- **sh**: a script without `#` or with `#!sh` runs in the shell itself, not in a new /bin/sh; the first 80 bytes (not the first line) decide whether it is no text.
- (ZEUS only) **spell**: the American word lists.
- **str**: asks for a copy by mail, for the business name and for the city; the report names the version of the system; the editor gets the description only; `-l` prints with nq (WEGA 3.1: lpr); the documentation report (`dtr`) is gone.
- **strprint**: waits 5 seconds before it removes the file that lpr prints.
- **stty** `raw`: VTIME is 0 (WEGA 3.1: 1).
- **su**: `su -` puts LOGNAME and SHELL into the environment as well.
- (ZEUS only) **su**: without a name the user is zeus.
- **tmac.an** (`man`): the line length comes from the register `LL`, a page length of 1 line at the end; the bottom line has the name of the system.
- **tmac.s**, **tmac.e**, **help** (SCCS): the texts of ZEUS.
- **uimage** says "not unix compatible".
- (ZEUS only) **units**: the disk zd.
- **/usr/lib/macros** `osdd`, `ptx`, `ucmp.n.m`, `ucmp.t.m`, **/usr/lib/tmac** `tmac.org`, `tmac.osd`, `tmac.ptx` (new): the macros for OSDD documents and the output of ptx, the parts of the compacted mm.
- **uucp**, **uux**, **uuxqt**, **uucico**, **uulog**, **uuname**, **uuclean**: the uucp of System III with the changes of Zilog in place of the BSD one: a job number and a status for every request, the public directory is `/usr/spool/uucppublic` (in WEGA for `uusend` too; WEGA 3.1: `/usr/spool/uucp/uucppublic`), options `-m` (mail), `-n` (tell the user there), `-r` (queue only); lines with 8 bits, 2400 and 19200 baud, a system called `passive` in L.sys.
- **uustat** (new): the state of the jobs and of the systems, `-k` takes a job back.
- **uusub** (new, `/usr/lib/uucp`): the traffic with the systems of a subnetwork.
- **uuto**, **uupick** (new): files for a user of another system, and fetching them; **uuclear**, **uustart** (new, `/usr/lib/uucp`).
- **uuxqt**: the commands a remote system may run stand in `/usr/lib/uucp/L-cmds` (WEGA 3.1: L-cmd, [#43]), `Any` allows all; without the file none is allowed (WEGA 3.1: every one).
- **which** (new): the program a command name of csh stands for (aliases, path).
- **whodo**: takes the columns of `ps -af` (WEGA 3.1: `ps -a`).
- **whois**: gives up after 2 seconds when another user holds the data base.
- **xq**: `-q QUEUE -cp R|N|D` sets the priority of a queue (rush, normal, deferred), `-cs F|S` its selection (first in first out, size).

##### Fixed Bugs

- **acctdusg**: a login name of 8 characters has room for its end.
- **accton**: no second message "accton error::" behind its own ([#32]).
- **admin**, **get**, **prs**, **rmchg**: the messages for included and excluded deltas come again ([#449]; not yet in comb, delta, unget).
- **awk**: a regular expression of 256 leaves or more is refused ("regular expression too long"); it overran three tables ([#591]).
- **cas**: r0 as index or base register and rr0 as base or indirect register are errors ("Cannot use r0 as an index register", ...), as r0 behind `@` was; the end of the file inside a comment is an error (WEGA 3.1 read on for ever); an operator with operands of a wrong type gives 0 behind its message (WEGA 3.1: what a register held, up to a crash; [#513]); `^O` of a constant gives the constant ([#554]); a long symbol name whose length less 7 is a multiple of 14 takes one entry less.
- **codgen**, **scodgen**: the exit code of a function gets all its values ([#190]); no test of an operator class against an operator while a tree is read ([#189]).
- **cparse**, **scparse**: an initialized structure that is never defined (`struct s x = { 1 };`) gives a message; the pass of ZEUS 3.21 died ([#154]).
- **cparse**, **scparse**: `typedef void NAME;` and `->` behind an array of structures are accepted; an octal constant whose digits exceed 16 bits is a long also when its value is cut back to them; the .S file has no members for a structure used but never defined ([#154], [#178]; its tag is undefined now); no right operand is read for `!` ([#153]).
- **cpp**: the hexadecimal digits a to f (A to F) in `#if` have the values 10 to 15; WEGA 3.1 took 0 to 5.
- **cu**: the number of characters after `~%put` and a diversion is right ([#398], not yet the one of an interrupted `~%put`).
- **df**: the result of `calloc` is tested, not the address it goes to ([#353]).
- **dqueuer**: its functions for the signals SEGV to PIPE are installed ([#305]).
- **ed**: the first line of a file is read for its tab specification only; WEGA 3.1 read it for nothing ([#4]).
- **error**: a line without words is skipped; it was classified by what lies behind the word list ([#592]).
- **fsck**: the counts of free blocks and free i-nodes in the super block are checked and set right ([#285]); a mounted file system is found with `ustat` ([#284]).
- (ZEUS only) **fsdb**: a byte is read and written with its value; the original of ZEUS 3.21 wrote 0 ([#610]).
- **getfile**: after a refused file and at the end of a file the answer of the local system is read into the variable, not to an address made of its value ([#355]).
- (WEGA only) **getty**, **UGETTY**: a login name typed slowly is accepted. This went wrong only in builds between WEGA 3.1 and this release: getty ended at once when no
  key was waiting ([#615]).
- **init**: a terminal type of up to eight characters fits into TERM of the environment.
- **ld**: the table entries of a symbol with a long name no longer keep an old hash slot; when an archive member was dropped again, WEGA 3.1 cleared through it.
- **mkfs**: the block of the root directory is subtracted from the count of free blocks ([#244]).
- **more**, **page**: run also without a terminal behind the standard error (WEGA 3.1: "Can't reopen stderr for reading").
- **popt**, **spopt**: a location name of more than 19 characters no longer overwrites the counters of `-d` ([#78]).
- **prs**: the two-letter keywords (`:Dt:`, `:DL:`, `:FL:` ...) and with them the default output are expanded ([#446]).
- **ranlib**: long names in `__.SYMDEF` ([#64]).
- **rm** `-i` without a file: the question for a directory names it ([#65], [#223]).
- **rmchg**, **rmdel**, **cdc**: the owner of the file or of the directory may change a delta of another user; WEGA 3.1 asked for the owner of both.
- **sld**: a long symbol name takes one table entry for each 14 bytes behind the first 8, as in the object file (WEGA 3.1 counted 16); its entries no longer keep an old hash slot; the list of the archive members holds 512 entries (256) and its overflow is an error.
- **uucp**, **uux**, **uucico**: a copy into a directory no longer takes the search permission from the directory ([#403]).
- **vi**, **leave**, faults only of builds after WEGA 3.1: the interrupt in the command mode of vi was lost ([#633]); leave went on calling with nobody logged in ([#636]).
- **whois**: the messages for a wrong field name show the name also in the byte-identical build ([#562]).
- **yacc**: a negative number of the tables in `y.tab.c` is written ` -40`, not `-  40` (the printf of the slibc of ZEUS 3.21; [#609]).

#### common/lib

##### New Features

- **doprnt.o**, **sdoprnt.o** (`/lib`, `%X` in upper case): `_doprnt` is called as the one of libc.a, without the buffer of the float arguments (WEGA 3.1 took it as the third argument).
- **include** `dial.h`, `sys/signal.h` (new): for `dial`; the signals, with `SIGSEG` and `SIGTRM` as second names.
- **include** `termio.h`: `EXTB`; `EXTA` is 016 (on the P8000 both 19200 baud as before).
- **libacu**, `/usr/acu/acutype`, `/usr/acu/acucap` (new): the ACUs of `dial`; a program that calls `dial` links with `-lacu`.
- **libc** `calloc` (libc.a): the size of an element is unsigned (up to 65535 bytes; WEGA 3.1: 32767).
- **libc** `crypt`: makes the key schedule itself; `setkey` is gone, `encrypt` only encrypts (one argument).
- **libc** `dial`, `undial` (new): a line to a remote through L-devices, the ACU described by the acucap data base (libacu).
- **libc** `mpx`, and `chkseg` of slibc.a, are gone.
- **libc** `sys_errlist`: three messages more: "Deadlock imminent", "No such segment", "Profiling failed".
- **libc** `syscon` (new): calls the system call 67 of the kernel of ZEUS 3.21 (what the machine has: memory, terminals, switches; `/etc/model` and `/etc/wbz` of ZEUS use it).
- **libc** `tzset`: without TZ the zone, its names and the daylight flag come from `ftime` (the kernel); WEGA 3.1 took EST, EDT and 5 hours.
- **libc**, **include** `stdio.h`: stdio takes 40 open files (`_NFILE`); WEGA 3.1 took 20.
- **libcurses**, `curses.h`: those of ZEUS 3.21, an older state (4.1cBSD) than WEGA 3.1's (4.2BSD): the flags `_ENDLINE` to `_FLUSH` have other values (programs must be compiled again). Not better: `scanw` stores only one item ([#602]), `mvscanw` cannot be linked ([#603]), `delch` ([#601]).
- **libdm**, `slibdm.a` (new): the library of the programs on a development module (dm(3)); as in ZEUS 3.21 a program that uses its input or output cannot be linked ([#605]). Also [#606], [#607], [#608].
- **libz8000**, `slibz8000.a`: the disassembler of WEGA 3.1's libu8000 under the name of ZEUS 3.21 (link with `-lz8000`), with the names of the ZEUS system calls.
- (WEGA only) **libz8000**: also installed under the name of WEGA 3.1, libu8000: programs linked with `-lu8000` need no change.

##### Fixed Bugs

- **include** `segio.h`: complete again; WEGA 3.1's ended in the middle of a comment after `CREAT`.
- (WEGA only) **libc** `tzset` without TZ, two faults of the original of ZEUS 3.21 that WEGA does not take over: a time zone east of Greenwich or outside the table of the
  names read beside the table ([#586]); with a zone more than 9 hours west of Greenwich the local time was wrong by 65536 seconds ([#632]).
- **libc** `ulimit`: calls the system call 64 (ulimit) in libc.a and slibc.a; WEGA 3.1 called 54 (ioctl) and 65 ([#203]).
- **libcurses**: `printw` takes any number of arguments and no longer cuts them to a byte ([#24], [#25]); `subwin` writes no messages ([#26]).
- **libPW** `repl`: replaces only the character given; WEGA 3.1 passed the two characters without an end to `trnslat`, so others were replaced too ([#560]).

#### common/etc

##### New Features

- **/etc/passwd**: a new user `guest`, and `local`, both without a password (WEGA 3.1: `local` locked, no `guest`); the home directory of `uucp` is `/usr/lib/uucp`, its password another one. The file is that of ZEUS but for the line of the superuser.
- (ZEUS only) The time zone PST8PDT, `tty3` in `/etc/inittab`, the user zeus, the times of `crontab`, the holidays of 1984, the devices of `L-devices`, the news item `zeus`.
- `/usr/pub/termlist`: the text of ZEUS, some twenty terminals more.

### wega: src/wega, the sources only WEGA has

#### wega/uts

##### New Features

- **kernel**: tells the programs that the zone has summer time (`DSTFLAG` 1), so the time is right in summer also when TZ is not set; WEGA 3.1 needed TZ=MEZ-1MES for it.
- **kernel**: the system call 64, `ulimit`: a program can ask for its limit of the file size, set it, and ask for the highest break. WEGA 3.1 had no such call.
- **kernel**: the system call 67, `syscon` of libc: gives the size of the kernel, the memory for programs and the number of terminals. The fields for switches of
  the CPU board, FPP, cache and ECC memory are 0 (not on the P8000).

##### Known Limitations

- **kernel** `ulimit`: the limit is kept, but a write beyond it is not refused, and it is 0 until it is set, not the 5000 blocks ulimit(2) names; the kernel of ZEUS 3.21
  does the same ([#637]).

## WEGA 3.1 (2026-12-22)

WEGA 3.1 restored byte-identically from the sources (tag `v3.1-wega`).

[#4]: https://github.com/OlliL/ZEUS-WEGA/issues/4
[#24]: https://github.com/OlliL/ZEUS-WEGA/issues/24
[#25]: https://github.com/OlliL/ZEUS-WEGA/issues/25
[#26]: https://github.com/OlliL/ZEUS-WEGA/issues/26
[#32]: https://github.com/OlliL/ZEUS-WEGA/issues/32
[#43]: https://github.com/OlliL/ZEUS-WEGA/issues/43
[#64]: https://github.com/OlliL/ZEUS-WEGA/issues/64
[#65]: https://github.com/OlliL/ZEUS-WEGA/issues/65
[#78]: https://github.com/OlliL/ZEUS-WEGA/issues/78
[#153]: https://github.com/OlliL/ZEUS-WEGA/issues/153
[#154]: https://github.com/OlliL/ZEUS-WEGA/issues/154
[#178]: https://github.com/OlliL/ZEUS-WEGA/issues/178
[#189]: https://github.com/OlliL/ZEUS-WEGA/issues/189
[#190]: https://github.com/OlliL/ZEUS-WEGA/issues/190
[#203]: https://github.com/OlliL/ZEUS-WEGA/issues/203
[#223]: https://github.com/OlliL/ZEUS-WEGA/issues/223
[#244]: https://github.com/OlliL/ZEUS-WEGA/issues/244
[#284]: https://github.com/OlliL/ZEUS-WEGA/issues/284
[#285]: https://github.com/OlliL/ZEUS-WEGA/issues/285
[#305]: https://github.com/OlliL/ZEUS-WEGA/issues/305
[#324]: https://github.com/OlliL/ZEUS-WEGA/issues/324
[#353]: https://github.com/OlliL/ZEUS-WEGA/issues/353
[#355]: https://github.com/OlliL/ZEUS-WEGA/issues/355
[#398]: https://github.com/OlliL/ZEUS-WEGA/issues/398
[#403]: https://github.com/OlliL/ZEUS-WEGA/issues/403
[#446]: https://github.com/OlliL/ZEUS-WEGA/issues/446
[#449]: https://github.com/OlliL/ZEUS-WEGA/issues/449
[#513]: https://github.com/OlliL/ZEUS-WEGA/issues/513
[#554]: https://github.com/OlliL/ZEUS-WEGA/issues/554
[#560]: https://github.com/OlliL/ZEUS-WEGA/issues/560
[#562]: https://github.com/OlliL/ZEUS-WEGA/issues/562
[#586]: https://github.com/OlliL/ZEUS-WEGA/issues/586
[#591]: https://github.com/OlliL/ZEUS-WEGA/issues/591
[#592]: https://github.com/OlliL/ZEUS-WEGA/issues/592
[#596]: https://github.com/OlliL/ZEUS-WEGA/issues/596
[#597]: https://github.com/OlliL/ZEUS-WEGA/issues/597
[#601]: https://github.com/OlliL/ZEUS-WEGA/issues/601
[#602]: https://github.com/OlliL/ZEUS-WEGA/issues/602
[#603]: https://github.com/OlliL/ZEUS-WEGA/issues/603
[#605]: https://github.com/OlliL/ZEUS-WEGA/issues/605
[#606]: https://github.com/OlliL/ZEUS-WEGA/issues/606
[#607]: https://github.com/OlliL/ZEUS-WEGA/issues/607
[#608]: https://github.com/OlliL/ZEUS-WEGA/issues/608
[#609]: https://github.com/OlliL/ZEUS-WEGA/issues/609
[#610]: https://github.com/OlliL/ZEUS-WEGA/issues/610
[#615]: https://github.com/OlliL/ZEUS-WEGA/issues/615
[#632]: https://github.com/OlliL/ZEUS-WEGA/issues/632
[#633]: https://github.com/OlliL/ZEUS-WEGA/issues/633
[#636]: https://github.com/OlliL/ZEUS-WEGA/issues/636
[#637]: https://github.com/OlliL/ZEUS-WEGA/issues/637
