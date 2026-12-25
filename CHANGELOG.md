# Changelog

One entry per release, seen from the release before it. Each program in short form; a fixed bug names its issue.
The entries stand by the place of their source: common, wega or zeus, there cmd (programs), lib (libraries, headers), uts (kernel), etc (files).
New Features: what a user can do now; Changed Behaviour: what is different from the release before; Known Limitations: what does not work.
An entry with "(ZEUS only)" or "(WEGA only)" concerns the build for this system; the other build stays as WEGA 3.1 there.

Checked against the history: every commit of `d618be3e..3840b242` (from the tag `v3.1-wega` on, branch `zeus321`; checked 2026-12-23: the commit texts,
every changed source, the installed files against WEGA 3.1, the closed and fixed issues). What these commits add or fix stands below; the next check
begins behind `3840b242`.

## 3.21

Programs and libraries not named here do what they did in WEGA 3.1. The version lines inside the programs (`what`) and the copyright are those of ZEUS now.

### common: src/common, the sources of both systems

#### common/cmd

##### New Features

- **300**, **300s**, **450** (new): filters that prepare output of nroff for the printing terminals DASI 300, 300s and 450.
- **adventure** (new): the treasure hunt in the Colossal Cave, in /usr/games (WEGA: /z/games, on the floppy `games`), played with commands of one or two words (`help`, `info`); `suspend` keeps a game in a file.
- **arithmetic**, **backgammon**, **craps**, **fortune**, **hangman**, **quiz**, **wump** (new): games in /usr/games (WEGA: /z/games, on the floppy `games`). arithmetic asks sums, backgammon and craps are played against
  the computer, hangman lets a word of /usr/dict/words be guessed, wump is the hunt in the caves, quiz asks from the lists of its directory quiz.k (capitals, presidents,
  Latin ...; without an argument it shows them), fortune prints a saying.
- **cas**: the operator `^C` gives the complement of a constant expression.
- **cc**, **scc**: `-g` adds what a debugger needs and links `-lg`; `-W<pass>,<options>` hands options to one pass (p, 0, 1, 2, a, l); `-Tv<file>` takes another C library.
- **clear** (new): clears the screen of the terminal.
- **code**: the option `-o` shows the codes in octal.
- **codgen**, **scodgen**: Fortran functions with several entries (`-F`); functions with up to 119 parameters (WEGA 3.1: 10); more room for the names of a source file.
- **cparse**, **scparse**: string constants of up to 800 bytes (WEGA 3.1: 512); more parameters, local variables and nested loops in a function; `-f` names the source file for the messages.
- **cpio**: the option `-h` reads an archive with binary headers from a machine with the other byte order.
- **cpp**: names differ up to the 64th character (WEGA 3.1: the 8th).
- **ct**: the option `-V` for a Vadic dialer.
- **cu**: a telephone number may hold the letter `V`, as in `ATDV...`.
- **datem**: accepts the years from 1970 on (WEGA 3.1: from 1981 on).
- **df**: options can be written together (`-ft`); a device without a file system gives "is not a file system"; `-t` also prints the total number of blocks and i-nodes.
- **ed**: `s/x/y/N` replaces only the N-th match in a line (1 to 512); `-p STRING` sets a prompt; tab stops given in the first line of a file (`<:t...:>`) are followed; `w` asks
  again when the disk is nearly full, writes an empty buffer too and keeps the permissions of the file; on a hangup the text is saved in `$HOME/ed.hup` when
  the current directory cannot be written; `w` and `q` warn first when the file held illegal characters.
- **ff** (new): lists the names and i-numbers of the files of a file system, fast, read from the raw device. Keys choose the files by age (`a`, `m`, `c`), by i-number (`i`) or newer than a file (`n`), and show
  size (`s`), owner (`u`) and further names (`l`).
- **flow**: the option `-I` names directories for include files (at most eight).
- **getty**: speed 8 stands for 4800 baud.
- **greek** (new): filters output for the printing terminal given by `-T` or `$TERM`, by calling 300, 300s or 450.
- **isrio** (new): asks the terminal whether it is a RIO system (MCZ) and prints y or n; for shell scripts.
- **labelit**: knows the names of streamer and cartridge tape drives and the tapes of `finc`; `-n FF_INODE` writes the i-node number for `ff` on a tape; shows the number of i-nodes.
- **last** (new): lists who logged in and out, the newest first; for all, or for the users and terminals named; `-f FILE` reads another file than `/usr/adm/wtmp`.
- **learn** (new): lessons at the terminal: `learn` asks for the course (files, morefiles, editor, macros, eqn, C, and ftuser for first-time users), explains, lets the user try and checks the result; a course can be
  continued at a lesson number. Of UNIX V7, with a course and messages of Zilog. WEGA speaks German: the messages and the courses files, morefiles, editor (shorter than the
  English one) and C; ftuser, macros and eqn are English. In WEGA learn is not part of the system: it comes on two floppies of its own, `learn1` (the program and the German courses) and `learn2`
  (the English ones), each with README and INSTALL, and goes to /z/bin and /z/learn.
- **leave** (new): reminds you to go at a given time (`leave hhmm`): 5 minutes and 1 minute before, at the time, then every minute until you log out.
- **m4**: the name `unix` is defined, so a file can test for it with `ifdef`.
- **mount**, **umount**, **setmnt**: the table of mounted file systems holds 64 entries (WEGA 3.1: 40).
- **nroff** `-T300-12`: finds its terminal table (WEGA 3.1 had it as `tab-12` only; `-T-12` still works).
- **nroff**: the nroff of ZEUS 3.21. The register `.F` (`\n(.F`) gives the name of the input file; the codes SO and SI (016, 017) in the text go to the output; a type behind a tab stop (`.ta 1iR +1i`) no longer
  counts in the next relative stop; vertical tabs (013) and other control codes in the text are no longer cut ([#563], [#564]). nroffv7 and troffv7 stay in WEGA.
- **prom** (new): sends an executable file to a PROM programmer, in the Tektronix format: part by part of the size of the PROM (`-l`), each after a question; `-b` splits it into low and high bytes, `-s` and
  `-o` choose segment and beginning, `-d` the device.
- **slink** (new): links modules to fixed addresses for downloading to other hardware (`-S ADDRESS FILE ...`); a gap in front of a module is filled.
- **str**: asks also for a copy by mail, the business name and the city; the report names the version of the system.
- **su**: `su -` also sets LOGNAME and SHELL in the environment.
- **/usr/lib/tabset** (four new files): the tab settings of the terminals beehive, diablo, teleray and xerox1720, for the entries of termcap that name them (`if=`).
- **SYS** (new): does system calls (open, creat, read, write, lseek, close) for a machine at the other end of the terminal line.
- **troff**: the troff of ZEUS 3.21, made from the same source as its nroff (that of WEGA 3.1 was the one of UNIX V7): the register `.F`, compacted macro packages (`-c`, `-k`, `.co`), right codes for the half point sizes
  ([#439]). In WEGA the one of V7 is still there as troffv7, and the compacted form of mm is not delivered: `-cm` takes the normal one, as in WEGA 3.1.
- **/usr/lib/macros**, **/usr/lib/tmac** (new): the macros for OSDD documents (`osdd`, `tmac.osd`), for the output of ptx (`ptx`, `tmac.ptx`).
- **/usr/src** (new): the sources of local, remote, getfile and putfile with a Makefile, as ZEUS delivers them, to build the programs on another UNIX system.
- **uuclear**, **uustart** (new, `/usr/lib/uucp`): scripts for the administrator: uuclear empties the logs and removes what was left behind, uustart starts the waiting jobs.
- **uucp**, **uux** and the programs around them: every request has a job number and a status; options `-m` (mail when it is done), `-n` (tell the user on the other system) and `-r`
  (queue it only); lines with 8 bits, with 2400 and with 19200 baud; a system can be marked `passive` in L.sys. See also Changed Behaviour.
- **uustat** (new): shows the state of the uucp jobs and of the other systems; `-k` cancels a job.
- **uusub** (new, `/usr/lib/uucp`): watches the traffic with the systems of a subnetwork.
- **uuto**, **uupick** (new): send files to a user of another system, and fetch files that came this way.
- **vhm** (new): the game hangman on the whole screen, in /usr/games (WEGA: /z/games): the man is drawn part by part; the length of the word and the number of wrong guesses can be chosen.
- **vtzset** (new): loads the function keys of a VTZ terminal from a file; two such files, for a number pad and for vi, are in /usr/lib/vtz.
- **which** (new): shows which program a command name of csh stands for (aliases and path).
- **xq**: `-q QUEUE -cp R|N|D` sets the priority of a queue (rush, normal, deferred), `-cs F|S` the order of its jobs (first in first out, or by size).

##### Changed Behaviour

- **acctcms**, **acctprc2**: the figures for memory (K core) are four times those of WEGA 3.1, because a unit of memory is counted as 256 bytes.
- **acctcom** is in `/bin` (WEGA 3.1: `/usr/bin`).
- **acctprc1**: takes the holidays from `/usr/lib/acct/holidays`, as acctcon1 does (WEGA 3.1: from a table of 1983 inside the program).
- (ZEUS only) **adb**: the version line and the name of the kernel are those of ZEUS (S8000, `/zeus`).
- **admin**: a user name given twice with `-a`, or already in the list, is not entered again.
- **at**: a job for sh gets the variables of the environment quoted and exported.
- **bcheck**: prints its copyright line.
- **cas**: `^S` and `^O` alone no longer make an instruction use the short form of an address; `-v` prints "Z8000 assembler".
- **cc**, **scc**: are one program now, which works as scc when called by that name or with `-Z`; messages name the pass that failed; options for popt (`-:o`) reach it;
  `-a` takes the letters p, 0, 1, 2, a and l.
- (WEGA only) **cc**, **scc**: the option `-F` is gone, the P8000 has no floating point processor. (ZEUS: it runs `/z/bin/lib/fas` and links libfpc.a and libfp.a.)
- **ckpacct**: starts a new `/usr/adm/pacct` when the file has 1000 blocks (WEGA 3.1: 800).
- **codgen**, **scodgen**: a file name as argument is an error; after a fatal error the exit status is 3 (WEGA 3.1: 64).
- **cparse**, **scparse**: a static variable without an initial value takes no room in the object file any more (it goes to `.bss`); the table for
  arrays and structures has 950 entries (WEGA 3.1: 1000).
- **csh**: `setenv` refuses more than 4000 bytes of environment ("Would exceed string limit"); control characters are written as they are (WEGA 3.1: `^X`); a special character in a
  variable of the environment does not end the shell at its start.
- **cu**: a telephone number is ended with a carriage return (WEGA 3.1: `<`).
- **df**: is faster: the free blocks and i-nodes come from the super block, only `-f` counts the free list; it no longer needs `/dev/kmem` ([#324]).
- **dqueuer**: when it dies by a signal it writes this to the log; `xq -s` also removes the copy of a cancelled file.
- **file**: writes ", not stripped" with a blank behind the comma.
- **fsck**: when the super block does not name the spacing of the free list, 7 and 102 are taken (WEGA 3.1: 9 and 72); up to 256 blocks in a cylinder.
- (ZEUS only) **fsdb**, **kdb**, **quot**, **timex**, **ps**, **pstat**, **fsck**, **init**, **xq**, **plzcg**, **LOAD**: name ZEUS, `/zeus` and Z8000 in messages and as default.
- **getty**: with the speeds 0 and 1 the line stays at 300 or 1200 baud for the whole login (WEGA 3.1 changed the speed after the name).
- **init**: gives no message when a file or program cannot be opened.
- **lint**: calls its description of the standard library `unix` (WEGA 3.1: `wega`).
- **local**: runs only from the login shell ("Not login shell"); `local CMD` of WEGA 3.1, which no manual described and `remote` did not understand, is gone.
- **lp_nf**, **text_nf**: no longer count pages.
- **man**: without `/usr/man` it takes the first directory named in `/usr/lib/man.paths` that exists.
- **mkfs**: without an argument for it, consecutive blocks of a file are laid 9 blocks apart (WEGA 3.1: 1).
- **mm**, **mmt**, `/usr/lib/macros/vmca`: the versions of System V; the strings `*-` and `An` are gone, `Tm` (trademark) is new in vmca; the company name is Bell Laboratories unless
  `.AF` sets another.
- (ZEUS only) **more**: the help is in English.
- **more**, **page**: an unknown option prints how to call the program.
- **putfile**: refuses a directory with a message.
- **remote**: waits for the line without a limit (WEGA 3.1 gave up a read after one second without a character).
- **sh**: a script that does not begin with `#`, or begins with `#!sh`, runs in the shell itself, not in a new `/bin/sh`; whether a file is a text is decided by its first 80 bytes.
- (ZEUS only) **spell**: has the American word lists.
- **str**: the editor shows only the description; `-l` prints with nq (WEGA 3.1: lpr); the documentation report (`dtr`) is gone.
- **strprint**: waits 5 seconds before it removes the file it gave to lpr.
- **stty** `raw`: a read waits for a character without a limit (VTIME 0; WEGA 3.1: 1).
- (ZEUS only) **su**: without a name the user is zeus.
- **tmac.an** (`man`): the line length can be set by the register `LL`; the bottom line names the system.
- **tmac.s**, **tmac.e**, **help** (SCCS): have the texts of ZEUS; tmac.s names Bell Laboratories with its addresses.
- **uimage**: its messages say "not unix compatible" (WEGA 3.1: "not wega compatible").
- (ZEUS only) **units**: knows the disk zd.
- **uucp**, **uux**, **uuxqt**, **uucico**, **uulog**, **uuname**, **uuclean**: are those of System III with the changes of Zilog, in place of those of BSD; the public directory is `/usr/spool/uucppublic` (WEGA 3.1:
  `/usr/spool/uucp/uucppublic`).
- **uucp**: `/usr/lib/uucp/L.sys` (telephone numbers, login names and passwords of other systems) and `USERFILE` can be read by every user, as in ZEUS (WEGA 3.1: by their
  owner only). Who does not want this sets them back with `chmod 400`.
- **uuxqt**: the commands another system may run stand in `/usr/lib/uucp/L-cmds` (WEGA 3.1: L-cmd; [#43]); `Any` allows all; without the file none is allowed (WEGA 3.1: every one).
- **whodo**: shows the columns of `ps -af` (WEGA 3.1: `ps -a`).
- **whois**: gives up after 2 seconds when another user has the data base open.

##### Fixed Bugs

- **acctdusg**: the disk usage of a user with a login name of 8 characters is charged to his user id (WEGA 3.1: to 0).
- **accton**: an error gives one message, not a second one "accton error::" behind it ([#32]).
- **adb**: `F` shows a double number right.
- **adduser**: an empty answer, or one of several words, no longer ends in a syntax error.
- **admin**, **get**, **prs**, **rmchg**: the messages about included and excluded deltas appear again ([#449]; see Known Limitations).
- **cas**: r0 as index or base register and rr0 as base or indirect register are refused, the processor cannot do this; a comment without an end gives an error (WEGA 3.1 ran for ever);
  an operator with operands of the wrong type no longer crashes the assembler behind its message ([#513]); `^O` of a constant gives the constant ([#554]); a long name of certain lengths
  took one entry too many in the symbol table.
- **codgen**, **scodgen**: two values were missing when the end of a function was generated ([#190]); a test that could never be true is gone, without a visible effect ([#189]).
- **cparse**, **scparse**: `typedef void NAME;` and `->` behind an array of structures are accepted; an octal constant too large for 16 bits is always a long; a structure that is used
  but never defined no longer gets members in the symbol table ([#178]); `!` no longer looks at a second operand it does not have ([#153]).
- **cpp**: the hexadecimal digits a to f in `#if` have the values 10 to 15 (WEGA 3.1: 0 to 5).
- **cu**: the number of characters it reports after `~%put` and after a diversion is right ([#398]; see Known Limitations).
- **df**: notices when it gets no memory ([#353]).
- **dqueuer**: its handling of the signals SEGV to PIPE takes effect ([#305]).
- **ed**: no longer reads the beginning of a file once more for nothing ([#4]).
- **ex**, **edit**, **vi**, **view**: clearing a line outside the screen no longer ends in "Internal error: vclreol".
- **fsck**: also checks and corrects the counts of free blocks and free i-nodes in the super block ([#285]); recognizes a mounted file system reliably ([#284]).
- **getfile**: the answer of the local system is stored where it belongs, after a refused file and at the end of a file ([#355]).
- **gets**: an empty line gives the default from the argument (WEGA 3.1 never wrote it).
- **init**: a terminal type of up to eight characters fits into TERM.
- **killall**: ends all processes but the first two (swapper and init) and those of its own group, whatever they are called. The script of WEGA 3.1 mostly ended only cron,
  update and dqueuer, and with a signal as argument often nothing ([#326]).
- **ld**: loading an archive member and dropping it again no longer damages the search for symbols with long names.
- **lp_nf**, **text_nf**: spaces at the end of a line are printed, and overstrikes stay on their line.
- **mkfs**: the count of free blocks no longer includes the block of the root directory ([#244]).
- **mm**, **mmt** and the macros `-me` and `-ms`: the current date has the year 19126 instead of 2026 (`-mv`: 126); in mm `.ND` sets the date by hand ([#683]).
- **more**, **page**: run without a terminal behind the standard error (WEGA 3.1: "Can't reopen stderr for reading").
- **nq**, **lpr**: each request gets a temporary file with a name of its own.
- **popt**, **spopt**: a shift by 8 in front of a jump is left as it is; a register that only a call through it uses counts as used; a name of more than 19 characters no longer
  overwrites the statistics of `-d` ([#78]).
- **prs**: the keywords of two letters (`:Dt:`, `:DL:`, `:FL:` ...) are replaced by their values, so the default output is right as well ([#446]).
- **ranlib**: long names are entered in the table of an archive ([#64]).
- **rm** `-i` without a file: the question for a directory names it ([#65], [#223]).
- **rmchg**, **rmdel**, **cdc**: the owner of the file or of the directory may change the delta of another user (WEGA 3.1: only who owns both).
- **sld**: long symbol names are counted as in the object file; the list of archive members has 512 entries (WEGA 3.1: 256), and one too many is an error.
- **uucp**, **uux**, **uucico**: a copy into a directory no longer takes away the right to enter the directory ([#403]).
- **whois**: the message about a wrong field name shows the name ([#562]).

##### Known Limitations
- **adventure**: a game kept with `suspend` can be resumed only by root and the owner of lib/adventure, every other user gets "No adventure just now!"; it does not
  end with ^D, leave it with `quit` or DEL ([#704]).
- **arithmetic**, **wump**, **backgammon**: do not end with ^D: they run on for ever or end with a memory fault; leave them with DEL ([#685], [#686], [#688]).
- **backgammon**: the dice fall the same way in every game ([#687]).
- **vhm**: does not end when its input ends (it guesses on for ever); a letter in a number it asks for counts as a number; a word with an apostrophe cannot be won ([#703]).
- **wump**: about one time in 40 a room number is one too high: the game can begin in room 21, which does not exist ([#684]).

- **admin**: `-a` together with `-n` (a user named while the file is made) ends with a segmentation violation, as in ZEUS 3.21 ([#640]; WEGA 3.1 could do it). Make the file first, then `admin -aNAME s.FILE`.
- **cc -O**, **scc -O**: a condition that is always 0 because of a constant (`x & 0 ? a : b`) can be taken as true; without `-O` it is right ([#668]).
- **cc**, **scc**: `-B` without `-a` always ends with "Bad option '-tO'" ([#596]); `-W` for another pass than ld ends with "ld: : cannot open" unless `-c` is given ([#597]).
- **comb**, **delta**, **unget**: still give no message about included and excluded deltas ([#449]).
- **cu**: the number of characters reported for an interrupted `~%put` is wrong ([#398]).
- **ff**: ends with a memory fault when more than 8000 files are selected ([#654]); the usage message does not name the options and the message about a full table does not name the table ([#655]);
  sizes above 32767 are shown negative ([#656]); with `l`, the size and owner of a further name are wrong ([#657]).
- **greek**: the terminals hp, 2621, 2640, 2645, 4014 and tek do not work, the programs for them are missing ([#639]).
- **learn**: only root can take a lesson, until the administrator lets everybody write in /usr/lib/learn/play (`chmod 777`); in WEGA INSTALL of the floppy does it ([#691]).
- **learn**: never ends when its input ends (^D) at a question ([#680]). Only ZEUS: ten lessons of the course C hand out object files that the linker cannot read ([#681]); four
  lessons of files and morefiles never take the right answer, because the program `lcount` is missing ([#692]).
- **isrio**: prints n when the terminal gives no answer in 3 seconds; the manual says y ([#700]).
- **nroff**, **troff**: `.nx` without a file name prints the current directory instead of the next file ([#678]); `.nx` after five nested `.so` ends with a memory fault, and file names of more than 63 letters
  can do so too ([#679]).
- **prom**: the last answer must be `q`: at the end of its input it reads for ever; when the device of `-d` cannot be opened it ends with a memory fault without a message ([#701]).
- **slink**: a module with a name of more than 8 characters ends it with a memory fault; its exit status is 2 also when all went well, so `make` stops behind it ([#702]).
- **SYS**: DEL does not end it; bytes above 7f are sent with wrong digits ([#699]).
- **/usr/lib/tmac/tmac.org** (new): has no effect, the file with its macros is missing ([#638]).
- **/usr/lib/tmac/tmac.z** (new): `nroff -mz` and `troff -mz`, the macros of Zilog's manuals, stop with "can't open file": the files they load were never delivered ([#708]).

#### common/lib

##### New Features

- **include** `dial.h`, `sys/signal.h` (new): the declarations for `dial`; the signals, `SIGSEG` and `SIGTRM` are second names of two of them.
- **libacu** (new; `/usr/acu/acutype`, `/usr/acu/acucap`): the dialers `dial` can use; a program that calls `dial` is linked with `-lacu`.
- **libc** `calloc` (non-segmented): an element may have up to 65535 bytes (WEGA 3.1: 32767).
- **libc** `dial`, `undial` (new): open and close a line to another system, by a telephone number or a direct line from `L-devices`.
- **libc** `syscon` (new): tells what the machine has: memory, terminals, switches.
- **libc** `sys_errlist`: three more messages: "Deadlock imminent", "No such segment", "Profiling failed".
- **libc**, **include** `stdio.h`: a program can have 40 files open with stdio (WEGA 3.1: 20).
- **libdm** (new): for programs that run on a development module, see dm(3) and Known Limitations.

##### Changed Behaviour

- **doprnt.o**, **sdoprnt.o** (`/lib`, linked in front of libc for `%X` in upper case): `_doprnt` takes the same arguments as in libc; WEGA 3.1 wanted a buffer as the third one.
- **include** `termio.h`: `EXTA` has the value 016 (WEGA 3.1: 017), and 017 is `EXTB`. Both are 19200 baud on the P8000.
- **libc** `crypt`: `setkey` is gone; `encrypt` has one argument and only encrypts.
- **libc** `mpx`, and `chkseg` of the segmented library, are gone.
- **libc** `tzset`: when TZ is not set, the time zone comes from the kernel (WEGA 3.1: always EST, 5 hours west of Greenwich).
- **libcurses**, `curses.h`: are those of ZEUS 3.21, which are older (4.1cBSD) than those of WEGA 3.1 (4.2BSD). Finished programs are not affected; object files compiled with the old
  `curses.h` must be compiled again before they are linked with the new library.
- **libz8000**, **slibz8000**: the disassembler library has this name now (WEGA 3.1: libu8000, slibu8000), so it is linked with `-lz8000`. It shows system calls by their
  names in ZEUS. On WEGA the old names stay as hard links to the new files: Makefiles and scripts with `-lu8000` work unchanged.

##### Fixed Bugs

- **include** `segio.h`: is complete; that of WEGA 3.1 ended in the middle of a comment.
- **libc** `ulimit`: works; that of WEGA 3.1 called the wrong system calls ([#203]). What it can do on WEGA: see wega/uts.
- **libcurses**: `printw` takes any number of arguments and prints them right ([#24], [#25]); `subwin` writes no messages of its own ([#26]).
- **libPW** `repl`: replaces only the character given (WEGA 3.1 replaced others too; [#560]).

##### Known Limitations

- (ZEUS only) **libc** `tzset` when TZ is not set: a zone east of Greenwich, or one without a name in its table, reads beside the table and can crash the program ([#586]); with a zone
  more than 9 hours west of Greenwich the local time is wrong by 65536 seconds ([#632]).
- **libcurses**: `scanw` stores only the first item ([#602]); a program with `mvscanw` cannot be linked ([#603]); after `delch` the rest of the line may not be drawn ([#601]).
- **libdm**: a program that uses its input or output (`printf`, `read`, `write` ...) cannot be linked ([#605]); further faults: [#606], [#607], [#608].

#### common/etc

##### New Features

- **/etc/termcap.others** (new): descriptions of some 170 terminals, to be copied into `/etc/termcap` when needed.
- **/usr/adm/wtmp**, **/etc/utmp**, **/usr/lib/cronlog** (new, empty): from now on every login is recorded in `wtmp`, which `last` and the accounting read; it grows until somebody empties it.
- **/usr/pub/termlist**: names some twenty terminals more.

##### Changed Behaviour

- **/.cshrc**: the one of ZEUS 3.21, with WEGA's alias `ll`; the alias `gb` no longer prints the directory it goes to.
- **/etc/passwd**: there is a user `guest`, and neither `guest` nor `local` has a password (WEGA 3.1: `local` was locked); the home directory of `uucp` is `/usr/lib/uucp`, and its
  password is another one.
- (ZEUS only) The time zone is PST8PDT; `/etc/inittab` has `tty3`; there is a user zeus; the times in `crontab`, the holidays (of 1984), `L-devices` and the news item `zeus` are those of ZEUS.

### zeus: src/zeus, the sources only ZEUS has

#### zeus/cmd

##### New Features

- **crash** (new): looks at the tables of the running system or of a crash dump (`crash dump namelist`): processes, open files, i-nodes, buffers, terminals, mounted file systems, record locks, the stack and
  the registers of a process, any address in many formats. `?` lists the commands.
- **dump**: the dump of ZEUS 3.21, for tapes (`/dev/dumpdev`, else `/dev/rct0`; reels of 1/2 inch and cartridges are told apart). New keys: `b` blocks of a record (20), `n` and `h` a name and a comment
  for the label of the tape, `a` ends when one tape is not enough, `w` waits until the tape is rewound. At the end of a tape it goes on with the next one or with another device. The dump of WEGA, for
  floppy disks, stays in WEGA.
- **frec** (new): takes single files, by their i-numbers, from a tape written by `volcopy`, without copying the whole file system back. `-f` reads the list of the files from a file, `-p` names the
  directory they go to, `-l` takes the listing of `ff` that `volcopy -i` has noted in the label of the tape.
- **icpcntrl** (new, `/etc`): starts (`-start`) and stops (`-stop`) protocols on ports of an intelligent serial processor ICP 8/02; with the number alone it shows what runs on each port.
- **icpload** (new, `/etc`): loads an intelligent serial processor ICP 8/02: `-k` its kernel, `-c 0,2-5:type` the use of its ports, then the protocols; with the number
  alone it shows what is loaded.
- **makenewfs**, **mkmt**, **package**, **reservrc**, **taperrc** (new, `/etc`): scripts for the administrator of a System 8000: makenewfs sets up `/z` and `/tmp` on a new disk
  (it destroys what is on them), mkmt makes the devices of the 9-track tapes, package installs an optional package from the release tape, reservrc (taperrc is the same) prepares
  the reservation of the tape drives.
- **mktape** (new, `/etc`): makes the devices of the cartridge tape units (`mktape 0 1`; without a number unit 0): `ct`, `rct`, `nct` and `nrct`, for all tracks and for each of the four.
- **model** (new, `/etc`): prints the model of the System 8000 (11, 11P, 21, 21P, 22, 31, 31P, 32), found by the switches of the CPU board and the type of the disk drive.
- **reserv**, **taper** (new, one program): reserves a tape drive for a user: its devices belong to him until he frees it (`-f`) or has not used it for 5 minutes (`i N`: N minutes);
  `-q` tells who has it, `-r` waits in a queue. The administrator turns it on with `/etc/reservrc -i`.
- **restor**: the restor of ZEUS 3.21. New keys: `l` lists the names of the files of a dump (with `v` like `ls -l`), `w` asks before each file, `d` takes one of several dumps of a tape. `x` makes the files
  under their names, with the directories, owners and modes; `t` prints the label too. The restor of WEGA stays in WEGA.
- **tar**: the tar of ZEUS 3.21, for streamer and cartridge tapes (`/dev/tardev`, else `/dev/rct0`; blocks of 8 are the default). With `x`, a new name for the file can stand behind the `y` that answers `w`, and
  `q` stops when the named files are found; names that are not in the archive are reported, with exit status 8. The tar of WEGA, for floppy disks, stays in WEGA.
- **samkfs**, **sarestor**, **sawbz** (new, on the installation tape only): the programs that set up an empty disk of a System 8000 from the tape, without a running system: sawbz writes the layout of the
  disk to its block 0, samkfs makes the file systems, sarestor fills the root and `/usr` from the tape.
- **sysgen**: the program of ZEUS 3.21 in place of the script: asks for the drives, tapes, printers and ICP protocols and for own drivers, then links the kernel;
  `-d TYPE` (11, 11P, 21, 21P, 22, 31, 31P, 32) takes the usual set without a question, `-f NAME` names the kernel. The script stays in WEGA.
- **voldump** (new, `/usr/pub`): script that saves the file systems `/z` and `/usr`, or one that is named, to tape with `volcopy`.
- **volcopy** (new): copies a file system between disk and tape, with labels: name of the file system, name of the volume, number of the reel are checked against those of the source and the target, and
  each copy is recorded in `/etc/log/filesave.log`. `-feet`, `-bpi`, `-reel`, `-buf`, `-a` as in the manual; `-l` makes the label of a new tape without a question. Streaming tapes (`/dev/f...`) are written by two processes.

##### Changed Behaviour

- **dumpdir**: only says that `/etc/restor -l` has taken its place.
- **troff**, **mmt** (only ZEUS): `troff -cm` never ends, and `mmt` calls it so; use `mmt -y` or `troff -mm` ([#682]).
- **wbz** (new, `/etc`): asks for the layout of a disk drive and writes it to its block 0: where root, swap, pipes and the bootstrapper lie, and the virtual disks with offset, size and name.

##### Known Limitations

- **crash**: `od` and `pd` with a long format print wrong addresses from the second line on ([#671]); `proc`, `inode`, `u` and `stack` accept the number behind the last slot ([#670]); `buf` shows `write` for the
  wrong buffers ([#676]); `callout` cuts the first letter of some names ([#673]); the last command needs a newline ([#675]); a wrong hexadecimal number gives no message ([#677]).
- **dump**: `d` (density) has no effect ([#648]); `b` takes any number, but only 1 to 20 work ([#649]). A second dump of the same file system and level gets a second line in `/etc/ddate` ([#275]).
- **frec**: a file with a hole comes back too long ([#663]), a device file with a wrong device number ([#664]); a missing directory whose name begins with a dot is not made ([#665]); a file that
  exists already keeps its end when it was longer ([#666]).
- **icpload**: does not notice a protocol that lies over the data of the ICP or over the end of a segment; the message about two neighbouring ports of different types
  names the wrong ones ([#719]).
- **mkmt**: a wrong argument ends it with `No args on labels.` instead of the usage; the arguments behind it are not done ([#694]).
- **reserv** `-f`: do not use it for a drive that was never reserved before: it ends all processes of the system ([#696]). On a free drive its exit status is 0, not 1 ([#697]).
- **restor**: the questions of `r` and of `w` never end when the input ends ([#651]); `v` without `l` is ignored ([#652]). After `r` the number of free blocks in the super block is too small when the dump
  holds files with holes ([#653]).
- **dump**, **restor**: a name typed at the change of the tape must not be longer than the one before ([#650]).
- **samkfs**: of the two interleaving factors the second must have at least as many digits as the first, else it is read wrong (`16 9` as 16 and 96) ([#736]).
- **sarestor**: the name of a tape that is not from Zilog must not be longer than about 16 characters, the types and offsets of the disks not longer than the given ones ([#742]).
- **sawbz**: only the standard configuration is safe: in an own one the answers for unit and minor number go to a wrong place in the memory; 16 virtual disks are refused, 15 are the most ([#740]).
- **sysgen**: never ends when its input ends before the last answer; after an empty answer the next line is lost; a name of the kernel must have at most 27 characters,
  the one of an own driver at most 9 ([#720]).
- **tar** `r` and `u`: add nothing to an archive that lies in a file: no error, but the new files cannot be read back ([#642]). `x` with `q` stops before all named files are read when they
  are named in the order of the archive ([#643]).
- **voldump**: ends with exit status 0 also after an error, and does not rewind the tape then ([#695]).
- **volcopy**: a copy from disk to disk copies nothing, though it ends without an error ([#658]); a copy to or from a streaming tape can lack the last blocks of the file system ([#659]);
  a restart with `-reel` reads from the wrong place ([#660]).
- **wbz**: a name of a virtual disk must have at most 8 characters: one that is much longer ends the program before it has written anything ([#698]).

#### zeus/uts

##### New Features

- **boot** (`/usr/boot`, `/usr/stand/boot`): the boot program of ZEUS 3.21. An empty line starts `zeus` from the disk that the switches of the CPU board name (SMD, MD or ZD) and that its block 0 (`wbz`)
  describes; it loads the microcode of a floating point board (`fpp.u.code`) and tries the board. `NAME|FILE` names the program and another microcode. It reads from cartridge and magnetic tapes too (`ct`, `mt`).

##### Known Limitations

- **boot**: after 8 devices that could not be opened it stops with "No more file slots"; when an SMD controller does not answer it waits for ever; a program too large for the memory is announced, but loaded
  all the same ([#721](https://github.com/OlliL/ZEUS-WEGA/issues/721)).

### wega: src/wega, the sources only WEGA has

#### wega/man

##### New Features

- German manual pages for the programs that are new in WEGA (clear, last, leave, learn, which, uustat, uuto, the games in section 6, ff, killall ...) and for some that never had one
  (echo, time, greek, dial, checklist, hier ...); `whatis` and `apropos` find them. 300 and 450 are shown with `man '~300'` and `man '~450'`.

##### Changed Behaviour

- The German pages of the programs that changed (uucp, cc, ed, cpio, df, xq, crypt(3) ...) describe them as they are now.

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
[#178]: https://github.com/OlliL/ZEUS-WEGA/issues/178
[#189]: https://github.com/OlliL/ZEUS-WEGA/issues/189
[#190]: https://github.com/OlliL/ZEUS-WEGA/issues/190
[#203]: https://github.com/OlliL/ZEUS-WEGA/issues/203
[#223]: https://github.com/OlliL/ZEUS-WEGA/issues/223
[#244]: https://github.com/OlliL/ZEUS-WEGA/issues/244
[#275]: https://github.com/OlliL/ZEUS-WEGA/issues/275
[#284]: https://github.com/OlliL/ZEUS-WEGA/issues/284
[#285]: https://github.com/OlliL/ZEUS-WEGA/issues/285
[#305]: https://github.com/OlliL/ZEUS-WEGA/issues/305
[#324]: https://github.com/OlliL/ZEUS-WEGA/issues/324
[#326]: https://github.com/OlliL/ZEUS-WEGA/issues/326
[#353]: https://github.com/OlliL/ZEUS-WEGA/issues/353
[#355]: https://github.com/OlliL/ZEUS-WEGA/issues/355
[#398]: https://github.com/OlliL/ZEUS-WEGA/issues/398
[#403]: https://github.com/OlliL/ZEUS-WEGA/issues/403
[#439]: https://github.com/OlliL/ZEUS-WEGA/issues/439
[#446]: https://github.com/OlliL/ZEUS-WEGA/issues/446
[#449]: https://github.com/OlliL/ZEUS-WEGA/issues/449
[#513]: https://github.com/OlliL/ZEUS-WEGA/issues/513
[#554]: https://github.com/OlliL/ZEUS-WEGA/issues/554
[#560]: https://github.com/OlliL/ZEUS-WEGA/issues/560
[#562]: https://github.com/OlliL/ZEUS-WEGA/issues/562
[#563]: https://github.com/OlliL/ZEUS-WEGA/issues/563
[#564]: https://github.com/OlliL/ZEUS-WEGA/issues/564
[#586]: https://github.com/OlliL/ZEUS-WEGA/issues/586
[#596]: https://github.com/OlliL/ZEUS-WEGA/issues/596
[#597]: https://github.com/OlliL/ZEUS-WEGA/issues/597
[#601]: https://github.com/OlliL/ZEUS-WEGA/issues/601
[#602]: https://github.com/OlliL/ZEUS-WEGA/issues/602
[#603]: https://github.com/OlliL/ZEUS-WEGA/issues/603
[#605]: https://github.com/OlliL/ZEUS-WEGA/issues/605
[#606]: https://github.com/OlliL/ZEUS-WEGA/issues/606
[#607]: https://github.com/OlliL/ZEUS-WEGA/issues/607
[#608]: https://github.com/OlliL/ZEUS-WEGA/issues/608
[#632]: https://github.com/OlliL/ZEUS-WEGA/issues/632
[#637]: https://github.com/OlliL/ZEUS-WEGA/issues/637
[#638]: https://github.com/OlliL/ZEUS-WEGA/issues/638
[#639]: https://github.com/OlliL/ZEUS-WEGA/issues/639
[#640]: https://github.com/OlliL/ZEUS-WEGA/issues/640
[#642]: https://github.com/OlliL/ZEUS-WEGA/issues/642
[#643]: https://github.com/OlliL/ZEUS-WEGA/issues/643
[#648]: https://github.com/OlliL/ZEUS-WEGA/issues/648
[#649]: https://github.com/OlliL/ZEUS-WEGA/issues/649
[#650]: https://github.com/OlliL/ZEUS-WEGA/issues/650
[#651]: https://github.com/OlliL/ZEUS-WEGA/issues/651
[#652]: https://github.com/OlliL/ZEUS-WEGA/issues/652
[#653]: https://github.com/OlliL/ZEUS-WEGA/issues/653
[#654]: https://github.com/OlliL/ZEUS-WEGA/issues/654
[#655]: https://github.com/OlliL/ZEUS-WEGA/issues/655
[#656]: https://github.com/OlliL/ZEUS-WEGA/issues/656
[#657]: https://github.com/OlliL/ZEUS-WEGA/issues/657
[#658]: https://github.com/OlliL/ZEUS-WEGA/issues/658
[#659]: https://github.com/OlliL/ZEUS-WEGA/issues/659
[#660]: https://github.com/OlliL/ZEUS-WEGA/issues/660
[#663]: https://github.com/OlliL/ZEUS-WEGA/issues/663
[#664]: https://github.com/OlliL/ZEUS-WEGA/issues/664
[#665]: https://github.com/OlliL/ZEUS-WEGA/issues/665
[#666]: https://github.com/OlliL/ZEUS-WEGA/issues/666
[#668]: https://github.com/OlliL/ZEUS-WEGA/issues/668
[#670]: https://github.com/OlliL/ZEUS-WEGA/issues/670
[#671]: https://github.com/OlliL/ZEUS-WEGA/issues/671
[#673]: https://github.com/OlliL/ZEUS-WEGA/issues/673
[#675]: https://github.com/OlliL/ZEUS-WEGA/issues/675
[#676]: https://github.com/OlliL/ZEUS-WEGA/issues/676
[#677]: https://github.com/OlliL/ZEUS-WEGA/issues/677
[#678]: https://github.com/OlliL/ZEUS-WEGA/issues/678
[#679]: https://github.com/OlliL/ZEUS-WEGA/issues/679
[#680]: https://github.com/OlliL/ZEUS-WEGA/issues/680
[#681]: https://github.com/OlliL/ZEUS-WEGA/issues/681
[#682]: https://github.com/OlliL/ZEUS-WEGA/issues/682
[#683]: https://github.com/OlliL/ZEUS-WEGA/issues/683
[#684]: https://github.com/OlliL/ZEUS-WEGA/issues/684
[#685]: https://github.com/OlliL/ZEUS-WEGA/issues/685
[#686]: https://github.com/OlliL/ZEUS-WEGA/issues/686
[#687]: https://github.com/OlliL/ZEUS-WEGA/issues/687
[#688]: https://github.com/OlliL/ZEUS-WEGA/issues/688
[#691]: https://github.com/OlliL/ZEUS-WEGA/issues/691
[#692]: https://github.com/OlliL/ZEUS-WEGA/issues/692
[#694]: https://github.com/OlliL/ZEUS-WEGA/issues/694
[#695]: https://github.com/OlliL/ZEUS-WEGA/issues/695
[#696]: https://github.com/OlliL/ZEUS-WEGA/issues/696
[#697]: https://github.com/OlliL/ZEUS-WEGA/issues/697
[#698]: https://github.com/OlliL/ZEUS-WEGA/issues/698
[#699]: https://github.com/OlliL/ZEUS-WEGA/issues/699
[#700]: https://github.com/OlliL/ZEUS-WEGA/issues/700
[#701]: https://github.com/OlliL/ZEUS-WEGA/issues/701
[#702]: https://github.com/OlliL/ZEUS-WEGA/issues/702
[#703]: https://github.com/OlliL/ZEUS-WEGA/issues/703
[#704]: https://github.com/OlliL/ZEUS-WEGA/issues/704
[#708]: https://github.com/OlliL/ZEUS-WEGA/issues/708
[#719]: https://github.com/OlliL/ZEUS-WEGA/issues/719
[#720]: https://github.com/OlliL/ZEUS-WEGA/issues/720
[#721]: https://github.com/OlliL/ZEUS-WEGA/issues/721
[#736]: https://github.com/OlliL/ZEUS-WEGA/issues/736
[#740]: https://github.com/OlliL/ZEUS-WEGA/issues/740
[#742]: https://github.com/OlliL/ZEUS-WEGA/issues/742
