# Changelog

What has changed from one release to the next, nothing else. The entries stand by the place of their source: common, wega or zeus, there cmd (programs), lib (libraries, headers), uts (kernel), etc (files).

- New Features: what a user can do now. Changed Behaviour: what works differently. Fixed Bugs: what went wrong in the release before.
- Known Limitations: only what worked in the release before and does not work now. A fault that was there already, or one of a new program, is not listed:
  all known faults are in the [issues](https://github.com/OlliL/ZEUS-WEGA/issues).
- "(ZEUS only)" or "(WEGA only)": concerns the build for this system.

## 4.0

Against 3.3. In work: written and checked up to commit `78010ee1b` (branch `zeus40`, 2026-12-29).

The network is a package of its own: ZEUS has it on the tape (`/etc/package`, net), WEGA on the floppies net1 and net2. Without it nothing of the network is on the disk. Tried over a serial line in MAME with ZEUS and WEGA, and with WEGA on a real P8000.

### common: src/common, the sources of both systems

#### common/cmd

##### New Features

- **adb**: reads the core files and the registers of a program also under a kernel with the network, and those of a kernel without it as before ([#758](https://github.com/OlliL/ZEUS-WEGA/issues/758)).
- **arp**, **ifconfig**, **netstat**, **ping**, **route** (new): set up the network and look at it. All programs of the network are in /z/bin.
- **ftp** (new): copies files from and to other machines.
- **inetd**, **ftpd**, **telnetd** (new): other machines can log in and copy files; inetd starts the servers named in /etc/inetd.conf. The super-user cannot use ftp (/etc/ftpusers).
- **killall**, **ps**, **pstat**: also read the processes of a kernel with the network.
- **login**: in a session over the network TERM is the type the other side names.
- **slattach** (new): makes a serial line an interface of the network, by SLIP or with `-c` by CSLIP (compressed heads).
- **telnet** (new): a session on another machine.

##### Changed Behaviour

- **su**: the path of the new user also has /z/bin, as that of login.

#### common/lib

##### New Features

- **libnet.a**, **slibnet.a** (new): sockets and the other calls of 2.11BSD for programs of one's own; the headers are in /usr/include/bsd.

#### common/etc

##### New Features

- **netstart** (new): starts the network when the system comes up; the serial line, its speed and the addresses are set at its head. **hosts**, **networks**, **protocols**, **services**, **inetd.conf**, **ftpusers** (new): its tables. It starts nothing, and says so, when /z is not mounted.

##### Changed Behaviour

- **/.cshrc**, **inittab**: the path of the super-user has /z/bin too. Where the files of an installed system are kept, it is to be added by hand.

#### common/uts

##### New Features

- A kernel can be made with TCP/IP (IP, ICMP, UDP, TCP of 2.11BSD), SLIP and CSLIP, 8 pseudo terminals, `select` and the signals of BSD. It needs a machine with 1 MB. A line for SLIP can run at 19200 baud; on WEGA take tty4 to tty7 for it: on tty0 to tty3 characters are lost at this speed and packets are sent again, 9600 baud is right there.
- (WEGA only) The kernel counts characters that were lost or came damaged on tty4 to tty7 and tells them together on the console, three minutes after the first one (`tty4: 47 more silo overflows (total 47)`; tty(4)).

##### Fixed Bugs

- **kernel**: receiving at 19200 baud loses no characters any more while the disk is not written, and far fewer while it is: the clock, `sync` and the queue of the disk no longer keep the interrupts off for long ([#759](https://github.com/OlliL/ZEUS-WEGA/issues/759), [#906](https://github.com/OlliL/ZEUS-WEGA/issues/906)).
- **kernel**: the source `uipc_syscall.c` of the network has a name that fits on a disk (14 characters); nothing changes in use ([#909](https://github.com/OlliL/ZEUS-WEGA/issues/909)).
- **kernel**: variables and driver functions have the same name in all modules (`numterms`, `fdstrategy`, `usr1strategy` and others); nothing changes in use ([#834](https://github.com/OlliL/ZEUS-WEGA/issues/834)).

### zeus: src/zeus, the sources only ZEUS has

#### zeus/cmd

##### New Features

- **crash**: also reads a kernel with the network.
- **package**: has the package net, the network; it looks at the free blocks of /z too.
- **sysgen**: asks whether the kernel is to have the network, when the package net is installed; `-n` answers yes. Such a kernel is made in /z/net and is called /z/net/zeus unless `-f` names it. The terminals of an ICP are not available in such a kernel.

##### Changed Behaviour

- **sawbz**, **sarestor** (on the tape), **makenewfs**: a new installation on a disk of 26 MB or more gets a root of 8000 blocks (before: 6000), room for the kernel with the network; /tmp has 4000 (before: 6000). /usr, /z and the start of the root (`smd(0,15200)zeus`) are as before.

### wega: src/wega, the sources only WEGA has

#### wega/cmd

##### New Features

- **sysgen**: asks whether the kernel is to have the network, when the floppy net2 is installed. Such a kernel is made in /z/net and is called /z/net/wega. The names of a driver of one's own must be written in full there (`usr1strategy`, not `usr1str`).

#### wega/uts

##### New Features

- **boot**: loads a kernel of more than 192 KB, such as the one with the network; the machine needs 512 KB of memory for it.

## 3.3 (2027-01-01)

Against the 3.21 update.

### common: src/common, the sources of both systems

#### common/cmd

##### New Features

- **getNAME**, **man**, **whereis**: manual pages packed by `pack` (`ls.1.z`) are read as they are, `makewhatis` takes them in as well. Pages others take in by `.so` must stay unpacked.
- **hp**, **4014**: filters for the output of `nroff` on terminals 2640 and 2621 of Hewlett-Packard and on the Tektronix 4014; `greek` calls them for these terminals ([#639](https://github.com/OlliL/ZEUS-WEGA/issues/639)).
- **U8SEND**: takes a memory image from a monitor that gives the length less 1 in place of the end address, as those of the 8-bit emulators do; the file is of type X_MAGIC1. It does what `SEND` did before ([#434](https://github.com/OlliL/ZEUS-WEGA/issues/434)).

##### Changed Behaviour

- **csh**: `echo` puts a blank between all words, also behind one with an escape such as `\t`. `set path` no longer ends `PATH` with a colon, which had added the current directory ([#9](https://github.com/OlliL/ZEUS-WEGA/issues/9)).
- **cu**: the number goes to the dialer named third in `L-devices`, and `-a` takes that name; for a modem that dials on its own line the line is named twice ([#394](https://github.com/OlliL/ZEUS-WEGA/issues/394)).
- (WEGA only) **datem**: does not ask for date and time at the start of the system when the kernel took them from a clock module, it only shows them. Without a clock module, or with one that has no valid time, it asks as ever ([#899](https://github.com/OlliL/ZEUS-WEGA/issues/899)).
- **dc**: `x` leaves a number as it is, and `Z` of a string gives the number of its characters ([#210](https://github.com/OlliL/ZEUS-WEGA/issues/210)). An error at `s`, `S`, `:` or `;` no longer runs the name of the register as a command, and `Q` reports too few levels once ([#209](https://github.com/OlliL/ZEUS-WEGA/issues/209)).
- **lp_nf** (ZEUS only): it prints the title page in large letters; the update of 3.21 had `text_nf` under this name ([#762](https://github.com/OlliL/ZEUS-WEGA/issues/762)).
- **make**: a comment behind a tab, and commands only the shell has (`exit`, `cd`, `umask` ...), go to the shell also when they stand alone ([#317](https://github.com/OlliL/ZEUS-WEGA/issues/317), [#318](https://github.com/OlliL/ZEUS-WEGA/issues/318)).
- **nq**, **xq**: the exit status is 0, and not 0 when something was refused ([#431](https://github.com/OlliL/ZEUS-WEGA/issues/431), [#432](https://github.com/OlliL/ZEUS-WEGA/issues/432)).
- **nroff**, **troff**: the macro packages `-morg` and `-mz` are gone. They never worked: each reads a file that no system had ([#638](https://github.com/OlliL/ZEUS-WEGA/issues/638), [#708](https://github.com/OlliL/ZEUS-WEGA/issues/708)).
- **objdu**, **objhdr**, **zmprint**: the exit status is 0 after a file that was all right ([#419](https://github.com/OlliL/ZEUS-WEGA/issues/419), [#420](https://github.com/OlliL/ZEUS-WEGA/issues/420), [#428](https://github.com/OlliL/ZEUS-WEGA/issues/428)).
- (WEGA only) **plz**: after the link it removes the object file of the only source file, as `cc` does; before, it stayed. `plz -c` keeps it, and an object file named in the command line is never removed ([#831](https://github.com/OlliL/ZEUS-WEGA/issues/831)).
- **rmuser**: the exit status is 1 for a user who is not in `/etc/passwd` ([#325](https://github.com/OlliL/ZEUS-WEGA/issues/325)).
- **SEND**: the third argument is the end address, as send(1) says; before, it was added to the start, and the text size in the header came out too large. The file is of type N_MAGIC1 ([#434](https://github.com/OlliL/ZEUS-WEGA/issues/434)).
- **sh**: the exit status of a pipeline is that of its last command, also for `if` and with `-e`; before, it could be that of another command, depending on which ended first ([#768](https://github.com/OlliL/ZEUS-WEGA/issues/768)).
- **vls**: the exit status is 0 when it ends in the normal way ([#430](https://github.com/OlliL/ZEUS-WEGA/issues/430)).
- **xstr**: an unknown option ends it ([#372](https://github.com/OlliL/ZEUS-WEGA/issues/372)).

##### Fixed Bugs

- **acctcms**, **acctcon2**, **acctdisk**, **acctmerg**, **acctprc1**, **acctprc2**, **acctwtmp**, **bc**, **cb**, **checkcw**, **csplit**, **error**, **getfile**, **putfile**, **local**, **id**, **ls**, **prom**, **ptx**, **script**, **spellout**, **uustat**, **uusub**, **uux**, **vtzset**, **whereis**, **who**: the exit status is 0 when nothing went wrong; before, it was by chance (`getfile` 50, `uusub` 255), with `ptx` always 1 ([#874](https://github.com/OlliL/ZEUS-WEGA/issues/874)).
- **acctcom**: a pattern with `( )$n` prints nothing of its own and finds what it should ([#405](https://github.com/OlliL/ZEUS-WEGA/issues/405)).
- **acctcon1**: more than 10 different names in reboot records no longer make the report read foreign memory ([#880](https://github.com/OlliL/ZEUS-WEGA/issues/880)).
- **acctmerg**: `-v` prints the number of processes and the last four columns right ([#44](https://github.com/OlliL/ZEUS-WEGA/issues/44)).
- **acctmerg**: the report prints all seven amounts right, also when the program is compiled anew on the system ([#539](https://github.com/OlliL/ZEUS-WEGA/issues/539)).
- **adb**: `$e` lists every external name once; before it ended early or never with more than 100 names ([#520](https://github.com/OlliL/ZEUS-WEGA/issues/520)). It shows `?` for a name without a value, and works for segmented programs. A name of more than 127 characters no longer hangs it ([#11](https://github.com/OlliL/ZEUS-WEGA/issues/11)). The frame size is right behind a long jump ([#1](https://github.com/OlliL/ZEUS-WEGA/issues/1)).
- **adb**, **cas**, **cpp**, **cref**, **csh**, **error**, **gopt**, **lp_nf**, **make**, **text_nf**, **uimage**: dead code out. Nothing changes in use ([#879](https://github.com/OlliL/ZEUS-WEGA/issues/879)).
- **adduser**: it ends when the input ends before all is asked, and removes the home directory it has made ([#327](https://github.com/OlliL/ZEUS-WEGA/issues/327)).
- **admin**: `-a` with several names and several files no longer writes over other data, and `-a` together with `-n` no longer crashes ([#622](https://github.com/OlliL/ZEUS-WEGA/issues/622), [#640](https://github.com/OlliL/ZEUS-WEGA/issues/640)).
- **arithmetic**, **backgammon**, **wump**: they end when their input ends ([#685](https://github.com/OlliL/ZEUS-WEGA/issues/685), [#686](https://github.com/OlliL/ZEUS-WEGA/issues/686), [#688](https://github.com/OlliL/ZEUS-WEGA/issues/688)). `arithmetic` prints its score also when no second has passed ([#748](https://github.com/OlliL/ZEUS-WEGA/issues/748)).
- **as**: `IF` with CASE nested deeply, many parentheses, characters with the eighth bit set and an unfinished `'%` at the end of a line no longer end in a crash or a loop; a shift by 0 keeps the value ([#460](https://github.com/OlliL/ZEUS-WEGA/issues/460)).
- **as**: errors in a source no longer end in a loop or a crash: a name declared twice in one LOCAL block ([#522](https://github.com/OlliL/ZEUS-WEGA/issues/522)), a string with a wrong escape at the end of its line ([#537](https://github.com/OlliL/ZEUS-WEGA/issues/537)), a character with the eighth bit ([#535](https://github.com/OlliL/ZEUS-WEGA/issues/535)), `$SECTION` with
  a number ([#529](https://github.com/OlliL/ZEUS-WEGA/issues/529)), IF, DO or CASE nested deeply ([#524](https://github.com/OlliL/ZEUS-WEGA/issues/524)). A line that is too long for one instruction gets its error 236 ([#536](https://github.com/OlliL/ZEUS-WEGA/issues/536)).
- **as**: constant expressions: the division by numbers of 2^31 and more ([#459](https://github.com/OlliL/ZEUS-WEGA/issues/459)), shifts by 0 and by more than 31 ([#526](https://github.com/OlliL/ZEUS-WEGA/issues/526)). `IF` with a register and no CASE jumps to its end ([#525](https://github.com/OlliL/ZEUS-WEGA/issues/525)). SIZEOF of a label and an unknown field of a record give
  0 with their error ([#533](https://github.com/OlliL/ZEUS-WEGA/issues/533), [#534](https://github.com/OlliL/ZEUS-WEGA/issues/534)). Short segmented addresses of words ([#531](https://github.com/OlliL/ZEUS-WEGA/issues/531)) and records of more than 256 bytes ([#528](https://github.com/OlliL/ZEUS-WEGA/issues/528)) are written right.
- **as**: the message about a missing or damaged overlay names the right file ([#523](https://github.com/OlliL/ZEUS-WEGA/issues/523)), a read error of the source has its code ([#530](https://github.com/OlliL/ZEUS-WEGA/issues/530)), an option or a file name of more than 68 characters is cut in its message ([#527](https://github.com/OlliL/ZEUS-WEGA/issues/527)). Nothing changes in use: [#458](https://github.com/OlliL/ZEUS-WEGA/issues/458).
- **as**: a listing with more than 9999 statements no longer writes outside the field of the number ([#532](https://github.com/OlliL/ZEUS-WEGA/issues/532)).
- **at**: a day the month does not have is refused, March 1 of a leap year is taken rightly, and a `'` in an environment variable no longer spoils the job ([#417](https://github.com/OlliL/ZEUS-WEGA/issues/417)).
- **atrun**: it closes the file of each job. Nothing changes in use ([#38](https://github.com/OlliL/ZEUS-WEGA/issues/38)).
- **awk**: a comment line can have any length; a word of 200 characters and more gives a message, before awk could end with "Memory fault" ([#877](https://github.com/OlliL/ZEUS-WEGA/issues/877)).
- **awk**: `printf` makes texts of any length, takes `%c` and `%u`, and prints a `%` inside a string as it is. A field below 0, `-f` without a name and a variable alone as a statement give clear messages ([#517](https://github.com/OlliL/ZEUS-WEGA/issues/517)). `substr` and `split` take pieces of any length; a line, a record or a `$0` that is too long is refused before it does harm ([#860](https://github.com/OlliL/ZEUS-WEGA/issues/860)).
- **awk**: a regular expression of 256 characters and more gives "regular expression too long" ([#591](https://github.com/OlliL/ZEUS-WEGA/issues/591)); the usage message has no senseless record number any more ([#440](https://github.com/OlliL/ZEUS-WEGA/issues/440)).
- **backgammon**: the dice differ from game to game ([#687](https://github.com/OlliL/ZEUS-WEGA/issues/687)). A long line does no harm ([#688](https://github.com/OlliL/ZEUS-WEGA/issues/688)).
- **backgammon**: the exit status behind a game is 0 ([#833](https://github.com/OlliL/ZEUS-WEGA/issues/833)).
- **banner**: a character with the eighth bit set leaves a gap ([#367](https://github.com/OlliL/ZEUS-WEGA/issues/367)).
- **basename**: the suffix is taken as it is written, a dot no longer stands for any character. `basename /` gives `/` ([#330](https://github.com/OlliL/ZEUS-WEGA/issues/330)).
- **bc**: a file that cannot be opened ends the program ([#552](https://github.com/OlliL/ZEUS-WEGA/issues/552)).
- **bc**, **dc**: a function can have an array as its argument (`define f(a[])`), as the manual says; before, dc ended with "out of space" or went on for ever as soon as the array had more than one element ([#881](https://github.com/OlliL/ZEUS-WEGA/issues/881)).
- **bcheck**: a damaged index file no longer ends it with "Memory fault"; a wrong number of records is mended, a wrong block of the audit trail reported ([#884](https://github.com/OlliL/ZEUS-WEGA/issues/884)).
- **bcheck**: the exit status is 0, or 1 when a file could not be checked ([#426](https://github.com/OlliL/ZEUS-WEGA/issues/426)).
- **cal**, **code**, **od**, **head**, **paste**, **cut**, **look**, **checkeq**: the exit status says whether all went well; before, it was by chance ([#364](https://github.com/OlliL/ZEUS-WEGA/issues/364), [#365](https://github.com/OlliL/ZEUS-WEGA/issues/365), [#392](https://github.com/OlliL/ZEUS-WEGA/issues/392), [#599](https://github.com/OlliL/ZEUS-WEGA/issues/599), [#360](https://github.com/OlliL/ZEUS-WEGA/issues/360), [#359](https://github.com/OlliL/ZEUS-WEGA/issues/359), [#413](https://github.com/OlliL/ZEUS-WEGA/issues/413), [#444](https://github.com/OlliL/ZEUS-WEGA/issues/444)).
- **cas**: a big source with several sections no longer crashes it ([#54](https://github.com/OlliL/ZEUS-WEGA/issues/54)).
- **cas**: `jpr` and `callr` to a label in another section or subsection take the long form, `djnz` and `ldr` to one are an error: they jumped to a wrong place ([#826](https://github.com/OlliL/ZEUS-WEGA/issues/826)). Any number of `jpr` and `callr` can jump to one label ([#53](https://github.com/OlliL/ZEUS-WEGA/issues/53)), the short form is
  taken where it reaches ([#52](https://github.com/OlliL/ZEUS-WEGA/issues/52)), and a difference of labels has its value behind the jumps between them ([#55](https://github.com/OlliL/ZEUS-WEGA/issues/55)). `x := lab - 2` is no longer lab + 2.
- **cas**: it ends on an unclosed string or comment, on an error in a last line without newline and on an empty source, and goes on behind such an error with the next statement ([#58](https://github.com/OlliL/ZEUS-WEGA/issues/58), [#59](https://github.com/OlliL/ZEUS-WEGA/issues/59), [#61](https://github.com/OlliL/ZEUS-WEGA/issues/61), [#62](https://github.com/OlliL/ZEUS-WEGA/issues/62), [#498](https://github.com/OlliL/ZEUS-WEGA/issues/498)). `.stabl` with one value, a `}` too many, `jpr cc`
  without an address and `.addr` with three and more expressions are handled rightly ([#60](https://github.com/OlliL/ZEUS-WEGA/issues/60), [#63](https://github.com/OlliL/ZEUS-WEGA/issues/63), [#498](https://github.com/OlliL/ZEUS-WEGA/issues/498), [#600](https://github.com/OlliL/ZEUS-WEGA/issues/600)). When an error is found or the disk is full, no damaged object is left ([#496](https://github.com/OlliL/ZEUS-WEGA/issues/496)). Nothing changes in use: [#197](https://github.com/OlliL/ZEUS-WEGA/issues/197), [#198](https://github.com/OlliL/ZEUS-WEGA/issues/198), [#199](https://github.com/OlliL/ZEUS-WEGA/issues/199), [#200](https://github.com/OlliL/ZEUS-WEGA/issues/200), [#201](https://github.com/OlliL/ZEUS-WEGA/issues/201),
  [#202](https://github.com/OlliL/ZEUS-WEGA/issues/202).
- **cat**, **grep**, **mv**, **sort**: a file that cannot be read to its end, or a full file system, gives a message and an exit status other than 0; `mv` to another file system then keeps the source ([#495](https://github.com/OlliL/ZEUS-WEGA/issues/495)).
- **cb**: statements of more than 200 characters and deeper levels of `{` and `if` are formatted; before, cb could end with "Memory fault". A file that ends in a string or a comment gives a message, a last line without a newline is no longer lost ([#882](https://github.com/OlliL/ZEUS-WEGA/issues/882)).
- **cc**: behind `p = p->next` a char member is read through the new pointer, no longer through the old one ([#824](https://github.com/OlliL/ZEUS-WEGA/issues/824)).
- **cc**: `x & p`, `x | p` and `x ^ p` leave the parameter `p` as it is: `p + (x & p)` was computed with the result of the `&` in place of `p`, and `(x & p) == p` was always true ([#891](https://github.com/OlliL/ZEUS-WEGA/issues/891)).
- **cc**: "register jam" and "reclaim dest reg not free" no longer stop the compiler on expressions with two indexed `long` operands, or with a function call in the index on the left and a `long` remainder on the right ([#812](https://github.com/OlliL/ZEUS-WEGA/issues/812)). The same for `&`, `|` and `^` of `long` operands in memory ([#897](https://github.com/OlliL/ZEUS-WEGA/issues/897)). A few very large ones still need to be split ([#898](https://github.com/OlliL/ZEUS-WEGA/issues/898)).
- **cc**: a structure of up to 4 bytes passed as an argument arrives when another structure follows it: with `-O3` its first member could be overwritten ([#896](https://github.com/OlliL/ZEUS-WEGA/issues/896)).
- **cc**, **scc**: the compiler passes are written more plainly and are a little smaller; nothing changes in use ([#128](https://github.com/OlliL/ZEUS-WEGA/issues/128), [#132](https://github.com/OlliL/ZEUS-WEGA/issues/132), [#138](https://github.com/OlliL/ZEUS-WEGA/issues/138), [#142](https://github.com/OlliL/ZEUS-WEGA/issues/142), [#143](https://github.com/OlliL/ZEUS-WEGA/issues/143), [#157](https://github.com/OlliL/ZEUS-WEGA/issues/157), [#180](https://github.com/OlliL/ZEUS-WEGA/issues/180), [#339](https://github.com/OlliL/ZEUS-WEGA/issues/339)).
- **cc**, **scc**: "void function NAME cannot return value" names the function ([#501](https://github.com/OlliL/ZEUS-WEGA/issues/501)); a pointer to a structure that is never defined no longer damages other data of the compiler ([#154](https://github.com/OlliL/ZEUS-WEGA/issues/154)).
- **cc**, **scc**: `t[i][(j = k)]`, an assignment inside the second index of an array, takes the right element ([#150](https://github.com/OlliL/ZEUS-WEGA/issues/150)). The difference of an unsigned and an int constant is unsigned ([#187](https://github.com/OlliL/ZEUS-WEGA/issues/187)); with `-O1` and more the constant 0x80000000L is no longer 0 ([#351](https://github.com/OlliL/ZEUS-WEGA/issues/351)).
- **cc**, **scc**: a structure can be assigned from a register pointer everywhere, as in `t[n] = *p`: no "rbusy: register to be made busy not found on rslist" any more ([#760](https://github.com/OlliL/ZEUS-WEGA/issues/760)). `m = *m.p`, a structure assigned through its
  own member, copies to the right place ([#785](https://github.com/OlliL/ZEUS-WEGA/issues/785)).
- **cc**, **scc**: assignment operators work on bit fields and on elements with a computed index (`c.f *= i`, `b[i-2].f = i`, `l[i-2] /= i`), at every level ([#786](https://github.com/OlliL/ZEUS-WEGA/issues/786), [#787](https://github.com/OlliL/ZEUS-WEGA/issues/787), [#788](https://github.com/OlliL/ZEUS-WEGA/issues/788), [#790](https://github.com/OlliL/ZEUS-WEGA/issues/790), [#707](https://github.com/OlliL/ZEUS-WEGA/issues/707)). **scc** takes any number of
  structure assignments in a function ([#789](https://github.com/OlliL/ZEUS-WEGA/issues/789)) and no longer mixes up two values it keeps in the frame ([#791](https://github.com/OlliL/ZEUS-WEGA/issues/791)).
- **cc**, **scc**: a conversion no longer changes the operation in it: `(unsigned) (i / 2)` with a negative i, `(long) (ul % 16)` and `(int) (u >> 1)` are divided and shifted with the sign of their operands ([#816](https://github.com/OlliL/ZEUS-WEGA/issues/816)).
- **cc**, **scc**: constant expressions have the right type: `g(4312L + 3)` passes a long, `2L > 1L` is an int, unsigned constants are compared, divided and shifted as unsigned ones, pointer constants are subtracted rightly
  ([#119](https://github.com/OlliL/ZEUS-WEGA/issues/119), [#706](https://github.com/OlliL/ZEUS-WEGA/issues/706), [#814](https://github.com/OlliL/ZEUS-WEGA/issues/814)). `%=` with a floating operand is an error ([#813](https://github.com/OlliL/ZEUS-WEGA/issues/813)).
- **cc**, **scc**: `*p /= d`, `*p *= i`, `*p = structure` can be used as a value; a long remainder, quotient or product works next to other values of the same expression ([#806](https://github.com/OlliL/ZEUS-WEGA/issues/806), [#809](https://github.com/OlliL/ZEUS-WEGA/issues/809)); expressions that stopped with "reclaim dest reg
  not free", "cannot find register free", "register to be made busy not found" or "compiler loop" compile ([#504](https://github.com/OlliL/ZEUS-WEGA/issues/504), [#808](https://github.com/OlliL/ZEUS-WEGA/issues/808), [#810](https://github.com/OlliL/ZEUS-WEGA/issues/810), [#811](https://github.com/OlliL/ZEUS-WEGA/issues/811)).
- **cc**, **scc**: a parameter changed through a pointer has its new value everywhere: behind `p = &i; *p = 9;`, `i * 5` could still be computed with the old one ([#890](https://github.com/OlliL/ZEUS-WEGA/issues/890)).
- **cc**, **scc**: a parameter assigned to a bit field keeps its value for the rest of the function, with `scc` also one added to a pointer in memory (`gp += i`) ([#892](https://github.com/OlliL/ZEUS-WEGA/issues/892)).
- **cc**, **scc** with `-O1` and `-O2`: programs do what they do without it. Mended: a structure assigned to a variable ([#795](https://github.com/OlliL/ZEUS-WEGA/issues/795)); `*(*p)++`, `*++q->p = v`, `*(x ? p : q) = v` ([#796](https://github.com/OlliL/ZEUS-WEGA/issues/796)); `return *p++` ([#797](https://github.com/OlliL/ZEUS-WEGA/issues/797)); `x >= y` with
  equal floating values ([#798](https://github.com/OlliL/ZEUS-WEGA/issues/798)); a function that begins with a `goto` ([#799](https://github.com/OlliL/ZEUS-WEGA/issues/799)); a loop entered by a `goto` ([#800](https://github.com/OlliL/ZEUS-WEGA/issues/800)); constants computed at compile time, with unsigned, long, char and floating values ([#792](https://github.com/OlliL/ZEUS-WEGA/issues/792), [#793](https://github.com/OlliL/ZEUS-WEGA/issues/793), [#340](https://github.com/OlliL/ZEUS-WEGA/issues/340), [#506](https://github.com/OlliL/ZEUS-WEGA/issues/506)).
- **cc**, **scc** with `-O1` to `-O5`: the compiler ends on `x: goto x;` ([#505](https://github.com/OlliL/ZEUS-WEGA/issues/505)) and on code that is never reached ([#514](https://github.com/OlliL/ZEUS-WEGA/issues/514), [#801](https://github.com/OlliL/ZEUS-WEGA/issues/801)), on some loops with `-O3` to `-O5` ([#872](https://github.com/OlliL/ZEUS-WEGA/issues/872)), compiles long functions it refused with "out of tree space" ([#802](https://github.com/OlliL/ZEUS-WEGA/issues/802)) or "islive: variable not
  found" ([#803](https://github.com/OlliL/ZEUS-WEGA/issues/803)), and reports a function with too many blocks instead of writing outside its table ([#581](https://github.com/OlliL/ZEUS-WEGA/issues/581)).
- **cc**, **scc** with `-O1` to `-O5`: large functions. A value used more than 127 times in a function keeps its value: programs printed wrong results ([#887](https://github.com/OlliL/ZEUS-WEGA/issues/887)). More than 163 variables whose address is taken no longer end the compiler with "Termination code : 13 in /lib/gopt" ([#886](https://github.com/OlliL/ZEUS-WEGA/issues/886)). A function may have 3000 intermediate results, no longer 1000; one that is
  too large for this or another table of the optimizer is compiled without it, as before ([#867](https://github.com/OlliL/ZEUS-WEGA/issues/867)).
- **cc**, **scc** with `-O3` to `-O5`: some faults of loops and of variables in registers are mended: `for (...) a[i] = i + 1` and bit fields ([#794](https://github.com/OlliL/ZEUS-WEGA/issues/794)), two global variables taken for one ([#804](https://github.com/OlliL/ZEUS-WEGA/issues/804)), `a[i*2][n]` ([#805](https://github.com/OlliL/ZEUS-WEGA/issues/805)), loops that stopped the
  compiler ([#807](https://github.com/OlliL/ZEUS-WEGA/issues/807)), `register` pointers as parameters ([#57](https://github.com/OlliL/ZEUS-WEGA/issues/57)), variables of type char ([#503](https://github.com/OlliL/ZEUS-WEGA/issues/503)) and unsigned long ([#817](https://github.com/OlliL/ZEUS-WEGA/issues/817)).
- **cc**, **scc** with `-O3` to `-O5`: programs with nested loops, `switch` and pointers no longer compute wrong results because of a value moved out of its loop or lost in a register, and the compiler no longer runs without end on some of them ([#818](https://github.com/OlliL/ZEUS-WEGA/issues/818)).
- **cc**, **scc** with `-O1` to `-O5`: `a <= u` and the other comparisons of a signed left side with an unsigned right side (`int` with `unsigned`, `long` with `unsigned long`) no longer go with the sign ([#893](https://github.com/OlliL/ZEUS-WEGA/issues/893)).
- **cc**, **scc**: `x ? u : i` with an `unsigned` and an `int` is unsigned, whichever of them is taken: `long l = x ? u : i;` gave a negative number for large values of `u` ([#894](https://github.com/OlliL/ZEUS-WEGA/issues/894)).
- **cc**, **scc**: a member can have the name of a structure declared later (`struct a { int node; } v; struct node { ... };`), a pointer to that structure too (`struct a { struct node *node; };`): `v.node`, or what the pointer leads to, was refused ([#821](https://github.com/OlliL/ZEUS-WEGA/issues/821)), or the compiler did not end ([#761](https://github.com/OlliL/ZEUS-WEGA/issues/761)).
- **cc**, **scc**: a pointer to a structure that is never declared is always accepted, no longer depending on the number of names before it ([#754](https://github.com/OlliL/ZEUS-WEGA/issues/754)). `*(int *) 0x4002`, a fixed address, compiles ([#705](https://github.com/OlliL/ZEUS-WEGA/issues/705)). `fortran` is a name like any other ([#184](https://github.com/OlliL/ZEUS-WEGA/issues/184)).
- **cc**, **scc**: an int, long, pointer or structure behind a static char of odd size stands at an even address ([#755](https://github.com/OlliL/ZEUS-WEGA/issues/755)).
- **cc**, **scc**: a `case` constant that does not fit an int gives a warning ([#156](https://github.com/OlliL/ZEUS-WEGA/issues/156)). Messages instead of overwritten memory: a string constant longer than 799 characters ([#594](https://github.com/OlliL/ZEUS-WEGA/issues/594)), more than 551 external names used in a source ([#820](https://github.com/OlliL/ZEUS-WEGA/issues/820)), a file name of 100
  characters or more, an initializer behind a syntax error ([#502](https://github.com/OlliL/ZEUS-WEGA/issues/502)), a parameter declared `extern` ([#584](https://github.com/OlliL/ZEUS-WEGA/issues/584)).
- **cc**, **scc**: the symbol file shows a name declared and used in a block as it was declared ([#155](https://github.com/OlliL/ZEUS-WEGA/issues/155), [#819](https://github.com/OlliL/ZEUS-WEGA/issues/819)). Other faults inside the compiler that nobody met in use are gone ([#154](https://github.com/OlliL/ZEUS-WEGA/issues/154), [#181](https://github.com/OlliL/ZEUS-WEGA/issues/181), [#182](https://github.com/OlliL/ZEUS-WEGA/issues/182), [#185](https://github.com/OlliL/ZEUS-WEGA/issues/185), [#593](https://github.com/OlliL/ZEUS-WEGA/issues/593), [#595](https://github.com/OlliL/ZEUS-WEGA/issues/595)).
- **cc**, **scc** without `-O`: `x ? a : b` could give a wrong value when the two branches or the code behind them used the same pointer or array index ([#557](https://github.com/OlliL/ZEUS-WEGA/issues/557), [#693](https://github.com/OlliL/ZEUS-WEGA/issues/693)).
- **cc**, **scc**: long command lines work: many `-D`, `-I`, long file names and up to 99 arguments no longer damage other data of the compiler ([#590](https://github.com/OlliL/ZEUS-WEGA/issues/590)); more than that is refused with a message. `-Wl,` passes several options, and an option for another pass no longer
  gives **ld** an empty argument ([#597](https://github.com/OlliL/ZEUS-WEGA/issues/597)). `-o` without a file name behind it ([#75](https://github.com/OlliL/ZEUS-WEGA/issues/75)), a name with a missing letter in `-B`/`-W` ([#598](https://github.com/OlliL/ZEUS-WEGA/issues/598)) and a process that cannot be started ([#744](https://github.com/OlliL/ZEUS-WEGA/issues/744)) give a message; `-B` takes the other compiler passes without `-a` ([#596](https://github.com/OlliL/ZEUS-WEGA/issues/596)). Nothing changes in use: [#69](https://github.com/OlliL/ZEUS-WEGA/issues/69).
- **cc**, **scc** with `-O`: names of more than 31 characters no longer stop the optimizer, and variables called `r8` to `r14` are no longer taken for registers ([#825](https://github.com/OlliL/ZEUS-WEGA/issues/825)); `x & 0 ? a : b` takes the right branch ([#668](https://github.com/OlliL/ZEUS-WEGA/issues/668)); long constants, conditions known at compile time and
  jumps behind them are treated rightly ([#71](https://github.com/OlliL/ZEUS-WEGA/issues/71), [#76](https://github.com/OlliL/ZEUS-WEGA/issues/76), [#160](https://github.com/OlliL/ZEUS-WEGA/issues/160), [#161](https://github.com/OlliL/ZEUS-WEGA/issues/161), [#162](https://github.com/OlliL/ZEUS-WEGA/issues/162), [#163](https://github.com/OlliL/ZEUS-WEGA/issues/163), [#164](https://github.com/OlliL/ZEUS-WEGA/issues/164), [#165](https://github.com/OlliL/ZEUS-WEGA/issues/165), [#166](https://github.com/OlliL/ZEUS-WEGA/issues/166), [#167](https://github.com/OlliL/ZEUS-WEGA/issues/167), [#168](https://github.com/OlliL/ZEUS-WEGA/issues/168), [#169](https://github.com/OlliL/ZEUS-WEGA/issues/169), [#175](https://github.com/OlliL/ZEUS-WEGA/issues/175)). Nothing changes in use: [#77](https://github.com/OlliL/ZEUS-WEGA/issues/77), [#120](https://github.com/OlliL/ZEUS-WEGA/issues/120), [#176](https://github.com/OlliL/ZEUS-WEGA/issues/176), [#177](https://github.com/OlliL/ZEUS-WEGA/issues/177).
- **cc**, **scc**: the quotient of two ints keeps its sign: `(long) (n / 8)` and `n / m < 0` were wrong for a negative quotient ([#74](https://github.com/OlliL/ZEUS-WEGA/issues/74)). The difference of two global arrays, `sp + (a - b)`, is no longer 0 ([#556](https://github.com/OlliL/ZEUS-WEGA/issues/556)).
- **cc**, **scc** with `-O1` and more: the optimizer takes functions with as many names as the compiler without it.
- **cc**, **scc** with `-O1` and more: the result no longer depends on values the optimizer had never set ([#341](https://github.com/OlliL/ZEUS-WEGA/issues/341), [#558](https://github.com/OlliL/ZEUS-WEGA/issues/558), [#559](https://github.com/OlliL/ZEUS-WEGA/issues/559)).
- **checkcw**: without `-l` and `-r` it no longer compares two null pointers. Nothing changes in use ([#373](https://github.com/OlliL/ZEUS-WEGA/issues/373)).
- **checkeq**: its message about a file goes to the standard error, and lines of any length are counted right ([#444](https://github.com/OlliL/ZEUS-WEGA/issues/444)).
- **chkdiff**: `chkdiff d/f` compares the file `d/f`, not a file `f` of the current directory; a missing control file or version gives an exit status other than 0 ([#308](https://github.com/OlliL/ZEUS-WEGA/issues/308)).
- **chkin**: when `diff` is missing or fails, nothing is entered and the file and its lock stay; before, a version without its changes was entered ([#387](https://github.com/OlliL/ZEUS-WEGA/issues/387)). It works in a directory you cannot write, as long as the control file's directory can be written ([#321](https://github.com/OlliL/ZEUS-WEGA/issues/321)). A file that cannot be accessed gives exit status 1.
- **chkin**, **chkout**, **who -g**: a user or a group that is not in /etc/passwd or /etc/group no longer crashes them ([#510](https://github.com/OlliL/ZEUS-WEGA/issues/510), [#547](https://github.com/OlliL/ZEUS-WEGA/issues/547), [#548](https://github.com/OlliL/ZEUS-WEGA/issues/548)).
- **chkout**: `$D$` shows the year with two digits after 1999 too ([#191](https://github.com/OlliL/ZEUS-WEGA/issues/191)). A damaged control file gives the message "corrupt chkfile" ([#316](https://github.com/OlliL/ZEUS-WEGA/issues/316)). When the version asked for does not exist, the file you have is no longer replaced by an empty one.
- **chkwhat**: a string that ends with the file no longer makes it run for ever, and `@@[$]` is found ([#315](https://github.com/OlliL/ZEUS-WEGA/issues/315)). An unknown option is refused.
- **clist**: a line number without a file name no longer reads past its line ([#2](https://github.com/OlliL/ZEUS-WEGA/issues/2)).
- **cmp**: code for a skip of bytes, which could never run, is gone. Nothing changes in use ([#269](https://github.com/OlliL/ZEUS-WEGA/issues/269)).
- **codgen**, **gopt**, **ld**, **sld**: unused code and variables are gone, codgen has the `errno` of its own library; nothing changes in use ([#101](https://github.com/OlliL/ZEUS-WEGA/issues/101), [#105](https://github.com/OlliL/ZEUS-WEGA/issues/105), [#117](https://github.com/OlliL/ZEUS-WEGA/issues/117), [#123](https://github.com/OlliL/ZEUS-WEGA/issues/123), [#124](https://github.com/OlliL/ZEUS-WEGA/issues/124), [#179](https://github.com/OlliL/ZEUS-WEGA/issues/179), [#345](https://github.com/OlliL/ZEUS-WEGA/issues/345)).
- **codgen**, **scodgen**: file names of 16 characters and more in `#line` ([#146](https://github.com/OlliL/ZEUS-WEGA/issues/146)), `-l` without a file name ([#582](https://github.com/OlliL/ZEUS-WEGA/issues/582)), `-F` with entry points that have parameters ([#589](https://github.com/OlliL/ZEUS-WEGA/issues/589)) no longer overwrite or read other data. Faults
  inside the compiler that nobody met in use are gone ([#118](https://github.com/OlliL/ZEUS-WEGA/issues/118), [#121](https://github.com/OlliL/ZEUS-WEGA/issues/121), [#122](https://github.com/OlliL/ZEUS-WEGA/issues/122), [#136](https://github.com/OlliL/ZEUS-WEGA/issues/136), [#137](https://github.com/OlliL/ZEUS-WEGA/issues/137), [#139](https://github.com/OlliL/ZEUS-WEGA/issues/139), [#140](https://github.com/OlliL/ZEUS-WEGA/issues/140), [#144](https://github.com/OlliL/ZEUS-WEGA/issues/144), [#147](https://github.com/OlliL/ZEUS-WEGA/issues/147), [#148](https://github.com/OlliL/ZEUS-WEGA/issues/148), [#149](https://github.com/OlliL/ZEUS-WEGA/issues/149), [#158](https://github.com/OlliL/ZEUS-WEGA/issues/158), [#188](https://github.com/OlliL/ZEUS-WEGA/issues/188), [#583](https://github.com/OlliL/ZEUS-WEGA/issues/583)), and unused code; nothing changes in use ([#116](https://github.com/OlliL/ZEUS-WEGA/issues/116), [#125](https://github.com/OlliL/ZEUS-WEGA/issues/125), [#126](https://github.com/OlliL/ZEUS-WEGA/issues/126),
  [#127](https://github.com/OlliL/ZEUS-WEGA/issues/127), [#129](https://github.com/OlliL/ZEUS-WEGA/issues/129), [#131](https://github.com/OlliL/ZEUS-WEGA/issues/131), [#133](https://github.com/OlliL/ZEUS-WEGA/issues/133), [#134](https://github.com/OlliL/ZEUS-WEGA/issues/134), [#135](https://github.com/OlliL/ZEUS-WEGA/issues/135), [#141](https://github.com/OlliL/ZEUS-WEGA/issues/141), [#145](https://github.com/OlliL/ZEUS-WEGA/issues/145)).
- **cpio**: `-s` swaps the bytes of the data only, so the files come out under their right names; with `-h` the names too ([#219](https://github.com/OlliL/ZEUS-WEGA/issues/219)). An archive that ends within a block of 512 bytes, as other systems write it, is read to its end ([#220](https://github.com/OlliL/ZEUS-WEGA/issues/220)). The numbers in the headers of `-c` have leading zeros, as on other systems ([#218](https://github.com/OlliL/ZEUS-WEGA/issues/218)). A file that cannot be read in full no longer makes the rest of the archive unreadable ([#845](https://github.com/OlliL/ZEUS-WEGA/issues/845)). Without arguments the usage is printed for certain ([#221](https://github.com/OlliL/ZEUS-WEGA/issues/221)). Reading the headers of `-c` no longer writes to a random address ([#217](https://github.com/OlliL/ZEUS-WEGA/issues/217)).
- **cpp**: `#if` calculates with 32 bits (`#if 70000 > 65535`, [#68](https://github.com/OlliL/ZEUS-WEGA/issues/68)); a division by 0 there gives 0. Up to 32 directories with `-I` ([#578](https://github.com/OlliL/ZEUS-WEGA/issues/578)) and 100 names with `-D` and `-U`. Macro calls with too many or too long arguments, long names and long file names give a message
  instead of damaging other data ([#515](https://github.com/OlliL/ZEUS-WEGA/issues/515)).
- **cref**: the usage names only the options there are, and the exit status is 0 or 1 ([#443](https://github.com/OlliL/ZEUS-WEGA/issues/443)). A file that cannot be opened is named with `-u`, and its last line is not lost ([#28](https://github.com/OlliL/ZEUS-WEGA/issues/28)).
- **csh**: a script with `#!/path` no longer changes the shell of later scripts ([#9](https://github.com/OlliL/ZEUS-WEGA/issues/9)). An `unsetenv` before the first `setenv` no longer spoils the limit of the environment ([#623](https://github.com/OlliL/ZEUS-WEGA/issues/623)).
- **csplit**: `-` as the file reads the standard input ([#389](https://github.com/OlliL/ZEUS-WEGA/issues/389)). An expression with a `\(` but no `\)` is refused ([#376](https://github.com/OlliL/ZEUS-WEGA/issues/376)).
- **ct**: `/usr/adm/ctlog` has the time of the zone of the system ([#620](https://github.com/OlliL/ZEUS-WEGA/issues/620)) and no rubbish behind the speed ([#400](https://github.com/OlliL/ZEUS-WEGA/issues/400)).
- **ctags**: in a C source only a newline behind a backslash counts as a blank, no longer every character ([#883](https://github.com/OlliL/ZEUS-WEGA/issues/883)).
- **ctags**: Fortran keywords in mixed case are found, a keyword without a name puts nothing on the screen, and long lines stay whole ([#436](https://github.com/OlliL/ZEUS-WEGA/issues/436)).
- **cu**: a dialer without a carrier does not hold it up ([#396](https://github.com/OlliL/ZEUS-WEGA/issues/396)). It ends at the end of its input ([#397](https://github.com/OlliL/ZEUS-WEGA/issues/397)). Messages show the right numbers and characters ([#395](https://github.com/OlliL/ZEUS-WEGA/issues/395), [#398](https://github.com/OlliL/ZEUS-WEGA/issues/398)).
- **cut**: a last line without a newline is no longer dropped, and a field too long gives a message ([#359](https://github.com/OlliL/ZEUS-WEGA/issues/359)).
- **cw**: a file that ends inside a request no longer makes it crash ([#509](https://github.com/OlliL/ZEUS-WEGA/issues/509)). Branches that could never be taken are gone; nothing changes in use ([#480](https://github.com/OlliL/ZEUS-WEGA/issues/480)).
- **cxref**: functions are no longer missing because a word like `line` or `int` stands somewhere on the line or in the name of the file ([#333](https://github.com/OlliL/ZEUS-WEGA/issues/333)).
- **date**: the years 2000 to 2037 can be set (`00` to `37`), and `%y` and `%D` show them right ([#841](https://github.com/OlliL/ZEUS-WEGA/issues/841)). `date -u` takes a format or a time ([#354](https://github.com/OlliL/ZEUS-WEGA/issues/354)).
- **datem**: an empty date keeps the year of the clock, and the end of the input no longer makes it ask for ever ([#289](https://github.com/OlliL/ZEUS-WEGA/issues/289)). The years 2000 to 2037 can be entered (00 to 37), and an empty date works in them too ([#901](https://github.com/OlliL/ZEUS-WEGA/issues/901)).
- **daytime**: a negative time is refused ([#407](https://github.com/OlliL/ZEUS-WEGA/issues/407)).
- **dc**: a number with two points no longer hangs; the second point begins the next number ([#205](https://github.com/OlliL/ZEUS-WEGA/issues/205)). `p` prints every string as a string ([#210](https://github.com/OlliL/ZEUS-WEGA/issues/210)). `0o` sets the output base 0, not 1 ([#211](https://github.com/OlliL/ZEUS-WEGA/issues/211)). Too many values, register entries or levels give a message and overwrite nothing ([#10](https://github.com/OlliL/ZEUS-WEGA/issues/10), [#206](https://github.com/OlliL/ZEUS-WEGA/issues/206), [#207](https://github.com/OlliL/ZEUS-WEGA/issues/207)). `Y` on an empty stack says so ([#213](https://github.com/OlliL/ZEUS-WEGA/issues/213)). Code that could never run is gone; nothing changes in use ([#212](https://github.com/OlliL/ZEUS-WEGA/issues/212)).
- **dc**: one number more than the stack holds no longer overwrites other data.
- **dcheck**: `-i` with ten numbers reports every inode once ([#549](https://github.com/OlliL/ZEUS-WEGA/issues/549)).
- **delta**: the changes included or excluded with `get -i`, `get -x` and `delta -g` are recorded in the new delta; before, `delta` often stopped with "delta list syntax" or left the list empty ([#447](https://github.com/OlliL/ZEUS-WEGA/issues/447), [#450](https://github.com/OlliL/ZEUS-WEGA/issues/450), [#859](https://github.com/OlliL/ZEUS-WEGA/issues/859)). A full file system stops it before the s-file is changed ([#452](https://github.com/OlliL/ZEUS-WEGA/issues/452)).
- **delta**: null deltas (flag `n`, releases left out) no longer damage the s-file when the program is compiled anew on the system ([#538](https://github.com/OlliL/ZEUS-WEGA/issues/538)).
- **deroff**: lines may have any length ([#477](https://github.com/OlliL/ZEUS-WEGA/issues/477)), and `\s` at the begin of a line overwrites nothing ([#478](https://github.com/OlliL/ZEUS-WEGA/issues/478)).
- **df**: `df -f` names the right error number when a block of the disk cannot be read ([#616](https://github.com/OlliL/ZEUS-WEGA/issues/616)).
- **diff3**: with fewer than three files it prints its usage ([#332](https://github.com/OlliL/ZEUS-WEGA/issues/332)).
- **diff3prog**: called without files it gives a message, and errors have the exit status 1 ([#29](https://github.com/OlliL/ZEUS-WEGA/issues/29)).
- **diffh**: the first file may be `-`, the standard input ([#30](https://github.com/OlliL/ZEUS-WEGA/issues/30)).
- **dirname**: a name without a slash gives `.`, and `/` gives `/` ([#331](https://github.com/OlliL/ZEUS-WEGA/issues/331)).
- **down**: when `shut` refuses the times, the message of the day is put back ([#309](https://github.com/OlliL/ZEUS-WEGA/issues/309)).
- **dqueuer**: dead code out. Nothing changes in use ([#307](https://github.com/OlliL/ZEUS-WEGA/issues/307)).
- **dqueuer**: after `-r` a new device starts with no failed tries ([#304](https://github.com/OlliL/ZEUS-WEGA/issues/304)), the status files hold no rubbish ([#494](https://github.com/OlliL/ZEUS-WEGA/issues/494)), and it no longer runs out of open files ([#298](https://github.com/OlliL/ZEUS-WEGA/issues/298)).
- **dqueuer**: `R` as the priority of a queue is "rush" ([#300](https://github.com/OlliL/ZEUS-WEGA/issues/300)). The messages about the configuration file name the right fault, queue or device ([#299](https://github.com/OlliL/ZEUS-WEGA/issues/299), [#301](https://github.com/OlliL/ZEUS-WEGA/issues/301), [#302](https://github.com/OlliL/ZEUS-WEGA/issues/302), [#306](https://github.com/OlliL/ZEUS-WEGA/issues/306)).
- **dqueuer**: a request no longer waits for the next one when its signal comes at a bad moment ([#842](https://github.com/OlliL/ZEUS-WEGA/issues/842), [#493](https://github.com/OlliL/ZEUS-WEGA/issues/493)). A backend that cannot be run is in the log, and the request stays ([#303](https://github.com/OlliL/ZEUS-WEGA/issues/303)).
- **dqueuer**: a request printed while the daemon looks through the requests is no longer reported in the log as a bad file ([#641](https://github.com/OlliL/ZEUS-WEGA/issues/641)).
- **error**: messages of the form `"x.c", line 3:` are found ([#404](https://github.com/OlliL/ZEUS-WEGA/issues/404)), without `(null)` behind them ([#861](https://github.com/OlliL/ZEUS-WEGA/issues/861)). Errors of a file that have no line are listed under their file ([#384](https://github.com/OlliL/ZEUS-WEGA/issues/384)).
- **error**: the marks `e ---^---` and `E - ...` of the Pascal compiler are recognized ([#383](https://github.com/OlliL/ZEUS-WEGA/issues/383)).
- **error**: an empty line in the input no longer makes it read outside its data; compiled anew on the system it crashed there ([#592](https://github.com/OlliL/ZEUS-WEGA/issues/592)).
- **ex**, **vi**: the mail about a saved buffer without a name gives the right command, `ex -r LOST` ([#485](https://github.com/OlliL/ZEUS-WEGA/issues/485)). `ex -r` counts each saved buffer once ([#486](https://github.com/OlliL/ZEUS-WEGA/issues/486)).
- **ex**, **vi**: the interrupt key in command mode is never taken for the start of a count ([#633](https://github.com/OlliL/ZEUS-WEGA/issues/633)).
- **expand**: a list of tab stops that does not ascend is refused ([#453](https://github.com/OlliL/ZEUS-WEGA/issues/453)).
- **expr**: numbers may have a minus sign (`expr -1 + 2`), and large numbers compare rightly ([#374](https://github.com/OlliL/ZEUS-WEGA/issues/374)). A division by zero gives a message, and a `\(` without its `\)` is an error ([#375](https://github.com/OlliL/ZEUS-WEGA/issues/375)).
- **ff**: works for file systems with more than 8000 files ([#654](https://github.com/OlliL/ZEUS-WEGA/issues/654)). Sizes above 32767, names with a `%` and the numbers of `-d` and of the messages are printed right ([#655](https://github.com/OlliL/ZEUS-WEGA/issues/655), [#656](https://github.com/OlliL/ZEUS-WEGA/issues/656)). With `-l`, the options `-s` and `-u` show the size and the owner of the file for its further names too ([#657](https://github.com/OlliL/ZEUS-WEGA/issues/657)). Without a file system it prints its usage.
- **file**: English text is called so ([#229](https://github.com/OlliL/ZEUS-WEGA/issues/229)). The search for the end of a PLZ comment is written plainly; nothing changes in use ([#230](https://github.com/OlliL/ZEUS-WEGA/issues/230)).
- **find**: the exit status is 1 when a path cannot be looked at ([#271](https://github.com/OlliL/ZEUS-WEGA/issues/271)). `-ncpio` writes archives that `cpio -c` can read ([#381](https://github.com/OlliL/ZEUS-WEGA/issues/381)), and names that are too long are refused before they do harm ([#382](https://github.com/OlliL/ZEUS-WEGA/issues/382)). A directory is read to its end without a message; nothing changes in use ([#329](https://github.com/OlliL/ZEUS-WEGA/issues/329)).
- **find**: no "cannot read NAME" at the end of every directory ([#322](https://github.com/OlliL/ZEUS-WEGA/issues/322)).
- **flow**: options may stand in several arguments. RESIDES names the source file. "creating trace files" is printed once ([#424](https://github.com/OlliL/ZEUS-WEGA/issues/424)).
- **fsck**: "Size check" shows the right numbers ([#487](https://github.com/OlliL/ZEUS-WEGA/issues/487)). `-f` ends in order when its file in `/tmp` cannot be made ([#511](https://github.com/OlliL/ZEUS-WEGA/issues/511)).
- **fsck**: a variable that was set and never read is gone. Nothing changes in use ([#286](https://github.com/OlliL/ZEUS-WEGA/issues/286)).
- **fsdb**: `p1o` and `p1e` of a word that is 0 print one line and no longer run on until fsdb is killed ([#611](https://github.com/OlliL/ZEUS-WEGA/issues/611)). `=` with a long value was right already ([#283](https://github.com/OlliL/ZEUS-WEGA/issues/283)).
- **fsdb**: the assignment of a byte (`1025B=65`) writes its value, a byte that is read shows it ([#610](https://github.com/OlliL/ZEUS-WEGA/issues/610)).
- (ZEUS only) **get**, **delta**, **prs**: without TZ they no longer reckon with summer time when the kernel is set to have none ([#763](https://github.com/OlliL/ZEUS-WEGA/issues/763)).
- **getNAME**: only a section with the name NAME is taken for it ([#408](https://github.com/OlliL/ZEUS-WEGA/issues/408)).
- **getopt**: arguments of any length are taken ([#363](https://github.com/OlliL/ZEUS-WEGA/issues/363)).
- **gets**: at the end of the input the default is printed for certain ([#614](https://github.com/OlliL/ZEUS-WEGA/issues/614)).
- **getty**: a new `/usr/adm/wtmp` gets the mode 644 ([#281](https://github.com/OlliL/ZEUS-WEGA/issues/281)), and the wait for a key is set in the right place on both systems ([#615](https://github.com/OlliL/ZEUS-WEGA/issues/615)).
- **gopt**: the source has names for its operators and members in place of numbers and address arithmetic; nothing changes in use ([#865](https://github.com/OlliL/ZEUS-WEGA/issues/865)).
- **gopt**: its debug output prints what it says, and missing arguments and values never set are gone; nothing changes in use ([#342](https://github.com/OlliL/ZEUS-WEGA/issues/342), [#343](https://github.com/OlliL/ZEUS-WEGA/issues/343), [#347](https://github.com/OlliL/ZEUS-WEGA/issues/347), [#348](https://github.com/OlliL/ZEUS-WEGA/issues/348), [#349](https://github.com/OlliL/ZEUS-WEGA/issues/349), [#350](https://github.com/OlliL/ZEUS-WEGA/issues/350), [#344](https://github.com/OlliL/ZEUS-WEGA/issues/344), [#346](https://github.com/OlliL/ZEUS-WEGA/issues/346)).
- **gopt**, **codgen**, **scodgen**: a file that cannot be opened gives a message with its name; before, `gopt` ended in a memory fault, and the message of `codgen` stood in the assembler output ([#866](https://github.com/OlliL/ZEUS-WEGA/issues/866), [#871](https://github.com/OlliL/ZEUS-WEGA/issues/871)).
- **gpasswd**: exit status 0 after a successful change ([#358](https://github.com/OlliL/ZEUS-WEGA/issues/358)).
- **gpasswd**, **passwd**: when the new file cannot be written in full, the old one stays ([#483](https://github.com/OlliL/ZEUS-WEGA/issues/483)).
- **grep**, **sed**, **ed**, **nl**: an expression with a `\(` but no `\)` is refused everywhere; before, it matched nothing ([#376](https://github.com/OlliL/ZEUS-WEGA/issues/376)).
- **grpck**: a group without members is no longer an error; it ends with status 1 when it has found one ([#454](https://github.com/OlliL/ZEUS-WEGA/issues/454)).
- **hangman**: the start of the random numbers is the time alone; nothing changes in use ([#689](https://github.com/OlliL/ZEUS-WEGA/issues/689)).
- **head**: a line of any length counts as one line, and `-` without a number is refused ([#411](https://github.com/OlliL/ZEUS-WEGA/issues/411)).
- **help**: it knows the codes `co25` and `co26` of the message "Inex conflict" of `get`, `delta` and `prs` ([#764](https://github.com/OlliL/ZEUS-WEGA/issues/764)).
- **hyphen**: a file that cannot be opened is reported, and the next ones are read ([#369](https://github.com/OlliL/ZEUS-WEGA/issues/369)).
- **icheck**: FIFOs are counted, shown as `p=` behind the other kinds ([#288](https://github.com/OlliL/ZEUS-WEGA/issues/288)). Triple indirect blocks count in the sum of the used blocks, `-b` may be the last argument, and an unknown option is no longer opened as a file system ([#858](https://github.com/OlliL/ZEUS-WEGA/issues/858)).
- **init**: `init N` changes the state at once, also while the shell runs that init starts when there are no processes ([#488](https://github.com/OlliL/ZEUS-WEGA/issues/488)). From state 1 to 2 init no longer sends signals to itself ([#489](https://github.com/OlliL/ZEUS-WEGA/issues/489)).
- **kdb**: `on` and `off` are compared in full ([#287](https://github.com/OlliL/ZEUS-WEGA/issues/287)).
- **killall**: it ends with a message when it cannot read the process table ([#647](https://github.com/OlliL/ZEUS-WEGA/issues/647)).
- **labelit**: works also when it is started without a standard input ([#278](https://github.com/OlliL/ZEUS-WEGA/issues/278)).
- **last**: names behind `-f file` are looked for ([#634](https://github.com/OlliL/ZEUS-WEGA/issues/634)).
- **ld**: a program whose text, data or bss is larger than 64 KB is an error, before a wrong file was written ([#109](https://github.com/OlliL/ZEUS-WEGA/issues/109)); the exit status is the one of the worst message ([#80](https://github.com/OlliL/ZEUS-WEGA/issues/80)); a last block of one byte is copied ([#108](https://github.com/OlliL/ZEUS-WEGA/issues/108)). The option `-v`, which was in no manual page
  and never worked, is gone ([#102](https://github.com/OlliL/ZEUS-WEGA/issues/102)). Nothing changes in use: [#79](https://github.com/OlliL/ZEUS-WEGA/issues/79), [#103](https://github.com/OlliL/ZEUS-WEGA/issues/103), [#106](https://github.com/OlliL/ZEUS-WEGA/issues/106), [#151](https://github.com/OlliL/ZEUS-WEGA/issues/151).
- **ld**, **sld**: `-u` and `-e` find names of more than 8 characters ([#828](https://github.com/OlliL/ZEUS-WEGA/issues/828)). The file of `-o l.out` stays ([#829](https://github.com/OlliL/ZEUS-WEGA/issues/829)). A library name of ten and more characters behind `-l` no longer damages other data ([#784](https://github.com/OlliL/ZEUS-WEGA/issues/784)). A wrong number behind `-t` or `-b` is an
  error, no crash ([#107](https://github.com/OlliL/ZEUS-WEGA/issues/107), [#508](https://github.com/OlliL/ZEUS-WEGA/issues/508)).
- **learn**: it ends when its input ends ([#680](https://github.com/OlliL/ZEUS-WEGA/issues/680)). Every user can work with it: `play` may be written by all ([#691](https://github.com/OlliL/ZEUS-WEGA/issues/691)). What a lesson prints is kept as it is, not as zeros ([#725](https://github.com/OlliL/ZEUS-WEGA/issues/725)).
- **leave**: `leave +N` calls you after N minutes ([#635](https://github.com/OlliL/ZEUS-WEGA/issues/635)).
- **leave**: ends when nobody is logged in on the terminal, instead of possibly going on for ever ([#636](https://github.com/OlliL/ZEUS-WEGA/issues/636)).
- **lex**: the programs it makes end with "Input string too long, limit 200" when a pattern matches more; before, they wrote behind their buffer ([#877](https://github.com/OlliL/ZEUS-WEGA/issues/877)).
- **lex**: several input files are read one behind the other; before, a second one gave an error ([#412](https://github.com/OlliL/ZEUS-WEGA/issues/412), [#577](https://github.com/OlliL/ZEUS-WEGA/issues/577)). A file without `%%` ends with a message, no crash ([#570](https://github.com/OlliL/ZEUS-WEGA/issues/570)).
- **lint**: `char s[] = "abc"` gives no message ([#497](https://github.com/OlliL/ZEUS-WEGA/issues/497)).
- **lint**: an initializer behind a syntax error gives its own message and the check goes on ([#573](https://github.com/OlliL/ZEUS-WEGA/issues/573)). A union handed to a function that expects another one is reported ([#745](https://github.com/OlliL/ZEUS-WEGA/issues/745)).
- **lint**: a BCD constant of 100 characters (an error here) no longer writes behind its buffer ([#572](https://github.com/OlliL/ZEUS-WEGA/issues/572)).
- **LOAD**: the check sum of a record is computed as meant, and without a file it prints its usage ([#433](https://github.com/OlliL/ZEUS-WEGA/issues/433)).
- **login**: the message of the day is shown for certain unless it was refused ([#6](https://github.com/OlliL/ZEUS-WEGA/issues/6)).
- **look**: with a file of your own, upper and lower case count as `-f` says ([#413](https://github.com/OlliL/ZEUS-WEGA/issues/413)).
- **lp**, **lp_ban**, **lp_nf**, **text**, **text_nf**: a form feed counts as one page ([#34](https://github.com/OlliL/ZEUS-WEGA/issues/34)). The title page is right without `/etc/sitefile` ([#35](https://github.com/OlliL/ZEUS-WEGA/issues/35)), with a `%` in a name or title, and with a long `-t` or `-T` ([#36](https://github.com/OlliL/ZEUS-WEGA/issues/36), [#37](https://github.com/OlliL/ZEUS-WEGA/issues/37)).
- **ls**: the usage goes to the standard error, and `ls -l` no longer opens a file it does not read ([#5](https://github.com/OlliL/ZEUS-WEGA/issues/5)).
- **m4**: the built-in `shift` works: it returns all arguments but the first ([#391](https://github.com/OlliL/ZEUS-WEGA/issues/391)).
- **mail**: a letter names the user who sent it also when `LOGNAME` is not set ([#484](https://github.com/OlliL/ZEUS-WEGA/issues/484)).
- **make**: the exit status 255 of a command is reported as 255, not -1 ([#317](https://github.com/OlliL/ZEUS-WEGA/issues/317)). A last line without a newline counts ([#519](https://github.com/OlliL/ZEUS-WEGA/issues/519)). A line that is too long, also by its macros, is refused before it does harm ([#518](https://github.com/OlliL/ZEUS-WEGA/issues/518)). Makefiles with files in many directories no longer stop with "Cannot open" ([#319](https://github.com/OlliL/ZEUS-WEGA/issues/319)). A lack of memory for the environment gives a message ([#571](https://github.com/OlliL/ZEUS-WEGA/issues/571)).
- **make**: a command ended by a signal is reported as "Termination code", not as "Error code 0" ([#756](https://github.com/OlliL/ZEUS-WEGA/issues/756)).
- **man**: `man -w` prints the right path ([#617](https://github.com/OlliL/ZEUS-WEGA/issues/617)). Eight options for the formatter work ([#618](https://github.com/OlliL/ZEUS-WEGA/issues/618)). The exit status is 1 when an entry was not found.
- **man.dbmgr**: directories below `/tmp/man` no longer keep it running for ever ([#323](https://github.com/OlliL/ZEUS-WEGA/issues/323)).
- **mkdir**: `mkdir dir/` works ([#270](https://github.com/OlliL/ZEUS-WEGA/issues/270)).
- **mkfs**: ends with a message when the prototype file ends too early or has a name that is too long; it ran on for ever ([#282](https://github.com/OlliL/ZEUS-WEGA/issues/282)).
- **mm** and the macro packages ms, me and mv: the date is right after 1999 ([#683](https://github.com/OlliL/ZEUS-WEGA/issues/683)).
- **mm**: with the terminals 300, 300s and 450 the output comes; the filter `greek` it needs is there ([#335](https://github.com/OlliL/ZEUS-WEGA/issues/335)).
- **mmchek**: a `.BE` is recognised, a file that is not there is reported, also behind a directory, and the exit status is then 1 ([#423](https://github.com/OlliL/ZEUS-WEGA/issues/423)).
- **monacct**: the monthly report is written and the command summary is kept for the period; before, everything behind the first file was left out ([#723](https://github.com/OlliL/ZEUS-WEGA/issues/723)).
- **more**: programs and archives are recognised as no text files ([#13](https://github.com/OlliL/ZEUS-WEGA/issues/13)). A tab at the start of a line is no longer lost on terminals without the function to clear a line ([#14](https://github.com/OlliL/ZEUS-WEGA/issues/14)).
- **mount**: says so and ends with status 2 when `/etc/mnttab` is full ([#280](https://github.com/OlliL/ZEUS-WEGA/issues/280)).
- **mount**: without an argument the exit status is 0 ([#545](https://github.com/OlliL/ZEUS-WEGA/issues/545)).
- **mv**: a test that could never be true is gone. Nothing changes in use ([#231](https://github.com/OlliL/ZEUS-WEGA/issues/231)).
- **mvdir**: the message for `.` is printed as meant ([#338](https://github.com/OlliL/ZEUS-WEGA/issues/338)).
- **ncheck**: `-i` may be the last argument ([#279](https://github.com/OlliL/ZEUS-WEGA/issues/279)). With several file systems, `-s` lists only the special files of each ([#856](https://github.com/OlliL/ZEUS-WEGA/issues/856)).
- **newgrp**: a user with an empty shell field in `/etc/passwd` gets `/bin/csh`, as from `login`, and is no longer logged out ([#869](https://github.com/OlliL/ZEUS-WEGA/issues/869)).
- **news**: it no longer hangs at the pause when the input has ended ([#442](https://github.com/OlliL/ZEUS-WEGA/issues/442)).
- **nl**: a pattern with `$` at its end finds the end of the line ([#479](https://github.com/OlliL/ZEUS-WEGA/issues/479)).
- **nm**: files with the other byte order are read ([#226](https://github.com/OlliL/ZEUS-WEGA/issues/226)); `-s` gives the right sizes for separate I&D programs, the last symbol, members of an archive and with `-r` ([#228](https://github.com/OlliL/ZEUS-WEGA/issues/228)); `-l` shows the line table of each member of an archive;
  a symbol of an unknown type is marked `?` ([#227](https://github.com/OlliL/ZEUS-WEGA/issues/227)). Many long names give a message instead of a crash.
- **nq**: an option without its value is named instead of copying a file nobody asked for. Block devices are refused, and `-r` finds the directory of the file ([#431](https://github.com/OlliL/ZEUS-WEGA/issues/431)).
- **nq**, **xq**: a damaged request file is no longer counted as a request ([#743](https://github.com/OlliL/ZEUS-WEGA/issues/743)).
- **nroff**: the programs that make its tables for the build no longer read or write beside their buffers; nothing changes in use ([#574](https://github.com/OlliL/ZEUS-WEGA/issues/574), [#575](https://github.com/OlliL/ZEUS-WEGA/issues/575)).
- **nroff**, **troff**: `.nx` without a name goes on with the next file of the command line ([#678](https://github.com/OlliL/ZEUS-WEGA/issues/678)). `.so` may be nested five deep, and long file names overwrite nothing ([#679](https://github.com/OlliL/ZEUS-WEGA/issues/679)).
- **nroff**, **troff**, **nroffv7**, **troffv7**: the messages about the options ("Unknown option", "Too many page numbers", "Busy." of `troffv7 -b`) are shown also when the standard input is not the terminal; before, they were lost ([#875](https://github.com/OlliL/ZEUS-WEGA/issues/875)).
- **nroff**, **troff**, **nroffv7**, **troffv7**: strings or macros that call each other without end stop with "Core limit reached", and no rubbish is printed any more ([#500](https://github.com/OlliL/ZEUS-WEGA/issues/500)). `.pi` with a program that cannot be run gives a message, and the text goes to the standard output ([#521](https://github.com/OlliL/ZEUS-WEGA/issues/521)).
- **nroffv7**, **troffv7**: an early end no longer takes all permissions from the current directory ([#437](https://github.com/OlliL/ZEUS-WEGA/issues/437)). `.pm` ends also when there are macros ([#752](https://github.com/OlliL/ZEUS-WEGA/issues/752)).
- **nroffv7**, **troffv7**: words are hyphenated by the right table ([#441](https://github.com/OlliL/ZEUS-WEGA/issues/441)).
- **objdu**: files with swapped bytes show the right header, and `-r` shows each segment at its own address ([#419](https://github.com/OlliL/ZEUS-WEGA/issues/419)).
- **objhdr**: a file that is too short is refused ([#420](https://github.com/OlliL/ZEUS-WEGA/issues/420)).
- **objsu**: it no longer runs out of open files after files it cannot use ([#864](https://github.com/OlliL/ZEUS-WEGA/issues/864)).
- **objsu**: when a file cannot be written back, its new contents stay in `/tmp` and are named. The exit status tells of an error in any of the files, and long names no longer overwrite the program ([#421](https://github.com/OlliL/ZEUS-WEGA/issues/421)).
- **passwd**: the password file is closed properly. Nothing changes in use ([#356](https://github.com/OlliL/ZEUS-WEGA/issues/356)). A user on the first terminal line is found ([#482](https://github.com/OlliL/ZEUS-WEGA/issues/482)).
- **paste**: `-s` starts each file on a new line, a last line without a newline is kept, and without a file the usage is printed ([#360](https://github.com/OlliL/ZEUS-WEGA/issues/360)).
- (WEGA only) **plz**: takes up to 99 options, libraries and files of a kind; before, more than nine options wrote over other data. An error of `as` or `uimage` ends the run before the link. `-E` keeps the `#` lines, `-P` leaves them out. Messages about files that cannot be removed are printed ([#456](https://github.com/OlliL/ZEUS-WEGA/issues/456)).
- (WEGA only) **plzcg**: after an error the object file is empty, not half written ([#467](https://github.com/OlliL/ZEUS-WEGA/issues/467)). `-t` shows the names of the operators `sll` and `srl` ([#468](https://github.com/OlliL/ZEUS-WEGA/issues/468)). A command line of up to 256 characters is taken, a longer one gives error 4; `-o` without a
  name gives error 3; the files written are no longer executable ([#832](https://github.com/OlliL/ZEUS-WEGA/issues/832)). Nothing changes in use: [#466](https://github.com/OlliL/ZEUS-WEGA/issues/466), [#470](https://github.com/OlliL/ZEUS-WEGA/issues/470), [#472](https://github.com/OlliL/ZEUS-WEGA/issues/472).
- **plzsys**: code behind a `RETURN` or `EXIT` that is never reached no longer spoils the jump in front of it; before, the compiler could end with "Memory fault" or write wrong code ([#876](https://github.com/OlliL/ZEUS-WEGA/issues/876)).
- (WEGA only) **plzsys**: the `^` under a line stands where the error is, and all errors of a line are shown, not only one ([#461](https://github.com/OlliL/ZEUS-WEGA/issues/461)). A module with more than 1024 names gives error 228, a CASE with too many values error 232, where the compiler ran
  without end or wrote over the code ([#462](https://github.com/OlliL/ZEUS-WEGA/issues/462), [#463](https://github.com/OlliL/ZEUS-WEGA/issues/463)). After an error the compiler goes on with defined values, so it no longer hangs, crashes or reports errors that are none ([#469](https://github.com/OlliL/ZEUS-WEGA/issues/469), [#507](https://github.com/OlliL/ZEUS-WEGA/issues/507)), and the Z code file is empty ([#467](https://github.com/OlliL/ZEUS-WEGA/issues/467)).
- (WEGA only) **plzsys**: a name of the source of more than 255 characters gives "file name too long"; before, it was "file not found" or "i/o error zcode file", and a name of about 1000 characters was written over other data of the program ([#889](https://github.com/OlliL/ZEUS-WEGA/issues/889)).
- (WEGA only) **plzsys**: `+` before a variable or a call works ([#464](https://github.com/OlliL/ZEUS-WEGA/issues/464)); IF with CASE and an array or a record gives error 113 ([#465](https://github.com/OlliL/ZEUS-WEGA/issues/465)); both ended in an internal error of `plzcg`. Without a source it says "no file name"; long command lines and file
  names are taken whole, the files written are no longer executable ([#832](https://github.com/OlliL/ZEUS-WEGA/issues/832)).
- **pr**: the message about an empty standard input names it ([#216](https://github.com/OlliL/ZEUS-WEGA/issues/216)).
- **prof**: code for a plot that was never part of the program is gone; nothing changes in use ([#481](https://github.com/OlliL/ZEUS-WEGA/issues/481)).
- **prof**, **sprof**: names of more than 8 characters are printed right ([#862](https://github.com/OlliL/ZEUS-WEGA/issues/862)). `sprof` shares the time of a tick among all functions it covers ([#422](https://github.com/OlliL/ZEUS-WEGA/issues/422)).
- **prom**: ends at the end of its input, and says when the device cannot be opened ([#701](https://github.com/OlliL/ZEUS-WEGA/issues/701)). A function that was never called is gone ([#751](https://github.com/OlliL/ZEUS-WEGA/issues/751)).
- **prs**: `:GB:` finds `get` by the search path ([#619](https://github.com/OlliL/ZEUS-WEGA/issues/619)). A damaged s-file gives a message, not a crash ([#448](https://github.com/OlliL/ZEUS-WEGA/issues/448), [#449](https://github.com/OlliL/ZEUS-WEGA/issues/449)).
- **prs**, **admin**, **rmchg**, **get**, **delta**: with `-` an empty line in the list of the files no longer ends it ([#621](https://github.com/OlliL/ZEUS-WEGA/issues/621)).
- **ps**: `-k` finds the limits of a segment as the hardware does ([#8](https://github.com/OlliL/ZEUS-WEGA/issues/8)). `-s` and `-c` are refused instead of ignored, and a damaged dump does no harm ([#7](https://github.com/OlliL/ZEUS-WEGA/issues/7)).
- **pstat**: the addresses of `-p` and the user block of a dump (`-u`) are right, and the usage names all options ([#15](https://github.com/OlliL/ZEUS-WEGA/issues/15)).
- **putfile**: the message of a transfer that was given up is printed in full ([#357](https://github.com/OlliL/ZEUS-WEGA/issues/357)).
- **quiz**: the last line of a file may be without a newline ([#690](https://github.com/OlliL/ZEUS-WEGA/issues/690)).
- **quot**: its messages have its own name ([#416](https://github.com/OlliL/ZEUS-WEGA/issues/416)). With several file systems the names of all users are shown ([#857](https://github.com/OlliL/ZEUS-WEGA/issues/857)).
- **remote**: when the line of a system is in use, the next line of that system in `remotelines` is taken ([#401](https://github.com/OlliL/ZEUS-WEGA/issues/401)). The answer `n` to "replace?" lets the other system go on ([#402](https://github.com/OlliL/ZEUS-WEGA/issues/402)). A request to stop is no longer lost or taken for a fault of the line ([#401](https://github.com/OlliL/ZEUS-WEGA/issues/401)).
- **reset**, **uname**, **sleep**, **users**, **what**: the exit status is no longer by chance; **reset** says when it is not used at a terminal ([#371](https://github.com/OlliL/ZEUS-WEGA/issues/371), [#273](https://github.com/OlliL/ZEUS-WEGA/issues/273), [#406](https://github.com/OlliL/ZEUS-WEGA/issues/406), [#445](https://github.com/OlliL/ZEUS-WEGA/issues/445)).
- **rm**: `rm -r` counts a directory that cannot be removed as one error, so that the exit status is never 0 by mistake ([#222](https://github.com/OlliL/ZEUS-WEGA/issues/222)).
- **rmdir**: `dir/.` and `dir/..` are refused, `rmdir dir/` works ([#225](https://github.com/OlliL/ZEUS-WEGA/issues/225)).
- **runacct**, **ckpacct**: a second run started while one is active stops, as the manual says ([#724](https://github.com/OlliL/ZEUS-WEGA/issues/724)).
- **scc**: the parameters of a function with many intermediate results (with `-O1` to `-O5`), or one that passes a structure of more than 255 bytes, arrive: "Warning: Value too large" came from the assembler, and the program computed with wrong parameters ([#888](https://github.com/OlliL/ZEUS-WEGA/issues/888)).
- **SCCS** (admin, delta, get, prs and the others): the years 2000 to 2037 are written and read; before, `get` could not read a file with a delta made after 1999 ([#765](https://github.com/OlliL/ZEUS-WEGA/issues/765)).
- **sccsdiff**: when a file does not have one of the versions it ends with status 1 and no longer shows the differences of the file before ([#870](https://github.com/OlliL/ZEUS-WEGA/issues/870)).
- **script**: "Script started" comes once, and first, when the output goes to a file or a pipe ([#885](https://github.com/OlliL/ZEUS-WEGA/issues/885)).
- **script**: the shell of the user is started by its path of `/etc/passwd`. Without a terminal nothing is changed ([#415](https://github.com/OlliL/ZEUS-WEGA/issues/415)).
- **sdiff**: `-o` ends at the end of the input ([#379](https://github.com/OlliL/ZEUS-WEGA/issues/379)). The first file may be `-`, and very long lines no longer confuse it ([#380](https://github.com/OlliL/ZEUS-WEGA/issues/380)).
- **sed**: an empty expression as the first one, a `y` without its end and `-e` without a script give a message instead of a crash or an endless run; `l` writes bytes above 0177 in octal ([#516](https://github.com/OlliL/ZEUS-WEGA/issues/516)).
- **setmnt**: takes lines longer than 25 characters ([#277](https://github.com/OlliL/ZEUS-WEGA/issues/277)).
- **setmnt**: more lines than the table holds no longer write rubbish into /etc/mnttab ([#551](https://github.com/OlliL/ZEUS-WEGA/issues/551)).
- **sh**: a script with `#!/path` no longer overwrites memory, and `unset` neither ([#17](https://github.com/OlliL/ZEUS-WEGA/issues/17)). An unused function is gone; nothing changes in use ([#749](https://github.com/OlliL/ZEUS-WEGA/issues/749)).
- **sh**: a script without `#!` started by its name runs whatever the size of the environment; before, the shell could run the entries of the directory as commands instead ([#567](https://github.com/OlliL/ZEUS-WEGA/issues/567)).
- **shut**: a terminal that cannot be opened no longer ends the shutdown: the other users get their warning. The same without `/etc/utmp` or a console ([#290](https://github.com/OlliL/ZEUS-WEGA/issues/290)).
- **size**: a file without segments, or with more than 256, gives the right sums ([#66](https://github.com/OlliL/ZEUS-WEGA/issues/66)).
- **sld**: programs with several segments are laid out rightly: with `-i` and `-M` the bss no longer lies in a code segment without memory ([#823](https://github.com/OlliL/ZEUS-WEGA/issues/823)); large sections go on in the next segment without gaps or overlap, also when `-M` changes between
  the files or begins at an address ([#83](https://github.com/OlliL/ZEUS-WEGA/issues/83), [#85](https://github.com/OlliL/ZEUS-WEGA/issues/85), [#92](https://github.com/OlliL/ZEUS-WEGA/issues/92)); `_etext`, `_edata` and `_end` are the ends of the sections in memory ([#82](https://github.com/OlliL/ZEUS-WEGA/issues/82), [#84](https://github.com/OlliL/ZEUS-WEGA/issues/84)). `-td` and `-bd` with sections that overlap work instead of crashing ([#508](https://github.com/OlliL/ZEUS-WEGA/issues/508)).
- **sld**: `-b` rounds an address up to a multiple of 256, as `-M` does (its manual page); an address above 0xff00 is an error.
- **sld**: short segmented addresses of an external and of a fixed address reach the right place ([#86](https://github.com/OlliL/ZEUS-WEGA/issues/86), [#87](https://github.com/OlliL/ZEUS-WEGA/issues/87)).
- **sld**: messages go to the standard error output, no longer to the standard output. Without any object to load it says "nothing to load" and writes no file ([#91](https://github.com/OlliL/ZEUS-WEGA/issues/91), [#499](https://github.com/OlliL/ZEUS-WEGA/issues/499)); a damaged object gives "Bad format". `-Ms` without a stack in the program
  only warns ([#88](https://github.com/OlliL/ZEUS-WEGA/issues/88)). Command files of 2000 words no longer damage other data ([#580](https://github.com/OlliL/ZEUS-WEGA/issues/580)).
- **sld**: nothing changes in use: [#81](https://github.com/OlliL/ZEUS-WEGA/issues/81), [#89](https://github.com/OlliL/ZEUS-WEGA/issues/89), [#93](https://github.com/OlliL/ZEUS-WEGA/issues/93), [#94](https://github.com/OlliL/ZEUS-WEGA/issues/94), [#95](https://github.com/OlliL/ZEUS-WEGA/issues/95), [#96](https://github.com/OlliL/ZEUS-WEGA/issues/96), [#97](https://github.com/OlliL/ZEUS-WEGA/issues/97), [#98](https://github.com/OlliL/ZEUS-WEGA/issues/98), [#99](https://github.com/OlliL/ZEUS-WEGA/issues/99), [#100](https://github.com/OlliL/ZEUS-WEGA/issues/100), [#152](https://github.com/OlliL/ZEUS-WEGA/issues/152), [#579](https://github.com/OlliL/ZEUS-WEGA/issues/579).
- **spell**: more room for its stack, so that `-x` no longer runs into the word table ([#542](https://github.com/OlliL/ZEUS-WEGA/issues/542)).
- **split**: `-` reads the standard input, and of several numbers the last one counts ([#368](https://github.com/OlliL/ZEUS-WEGA/issues/368)).
- **str**: the end of the input ends the program instead of asking for ever, the name of another editor may be long, and the exit status is 0 after a report ([#427](https://github.com/OlliL/ZEUS-WEGA/issues/427)). Unused functions are gone; nothing changes in use ([#750](https://github.com/OlliL/ZEUS-WEGA/issues/750)).
- **strings**: in programs with separate instruction and data space the data are searched ([#414](https://github.com/OlliL/ZEUS-WEGA/issues/414)).
- **strip**: takes any number of files, before it was at most 16 ([#70](https://github.com/OlliL/ZEUS-WEGA/issues/70)); without an option it never takes the header off ([#73](https://github.com/OlliL/ZEUS-WEGA/issues/73)). 8 bit objects are stripped as a.out(5) describes it: the pad bytes go, the code stays ([#390](https://github.com/OlliL/ZEUS-WEGA/issues/390)). A damaged file is left
  as it is, and the exit status is that of the worst file.
- **su**: `su -` works for users with a long shell name, home directory or `TERM` ([#613](https://github.com/OlliL/ZEUS-WEGA/issues/613)).
- **su**: `su -` without TERM in the environment leaves TERM empty ([#546](https://github.com/OlliL/ZEUS-WEGA/issues/546)).
- **sum**: `sum -r` on the standard input no longer prints `(null)`, and `sum` without arguments no longer relies on chance ([#215](https://github.com/OlliL/ZEUS-WEGA/issues/215), [#214](https://github.com/OlliL/ZEUS-WEGA/issues/214)).
- **SYS**: DEL ends it and sets the terminal back. Bytes above 7F are sent right ([#699](https://github.com/OlliL/ZEUS-WEGA/issues/699)).
- **tabs**: it no longer relies on chance when `TERM` is not set ([#370](https://github.com/OlliL/ZEUS-WEGA/issues/370)).
- **talk**: the usage names `talk` ([#409](https://github.com/OlliL/ZEUS-WEGA/issues/409)). A terminal on the command line helps without `/etc/utmp` too.
- **tbl**: an option without its `)`, as `delim(;`, gives a message; before, tbl ended with "Memory fault" ([#878](https://github.com/OlliL/ZEUS-WEGA/issues/878)).
- **tbl**: a table whose format has a line of rules only no longer reads foreign memory ([#512](https://github.com/OlliL/ZEUS-WEGA/issues/512)).
- **timex**: `disk0 I/O` to `disk3 I/O` show the commands given to each disk; before, they were always 0. New lines show the blocks transferred (`disk0 blocks`) and the share of the time the disk was at work (`disk0 busy`), raw devices and swapping included ([#393](https://github.com/OlliL/ZEUS-WEGA/issues/393)).
- (ZEUS only) **troff**: `-cm` works, also through `mmt` ([#682](https://github.com/OlliL/ZEUS-WEGA/issues/682)).
- **troffv7**: a font mounted by `.fp` has its right widths ([#438](https://github.com/OlliL/ZEUS-WEGA/issues/438)).
- **uimage**: an address behind repeated longs is relocated at its place ([#830](https://github.com/OlliL/ZEUS-WEGA/issues/830)). A linkage section in a segmented module is addressed rightly ([#568](https://github.com/OlliL/ZEUS-WEGA/issues/568)). The symbol `_stkseg` holds no leftover byte, a long module name is printed without garbage, and messages end with one empty line less ([#455](https://github.com/OlliL/ZEUS-WEGA/issues/455)); "no input file specified" names the program ([#388](https://github.com/OlliL/ZEUS-WEGA/issues/388)). Nothing changes in use: [#576](https://github.com/OlliL/ZEUS-WEGA/issues/576).
- **upkeep**: a `.contents` file that is too large is refused ([#293](https://github.com/OlliL/ZEUS-WEGA/issues/293)). The message of a failed `chown` names the file ([#295](https://github.com/OlliL/ZEUS-WEGA/issues/295)). The end of a line is found as it should be ([#296](https://github.com/OlliL/ZEUS-WEGA/issues/296)).
- **upkeep**: several flags work together, in one argument or in several ([#291](https://github.com/OlliL/ZEUS-WEGA/issues/291)). `-l` lists all files in order ([#292](https://github.com/OlliL/ZEUS-WEGA/issues/292)). `-m` works with any directory ([#297](https://github.com/OlliL/ZEUS-WEGA/issues/297)). At the end of the input `-s` takes no for an answer ([#294](https://github.com/OlliL/ZEUS-WEGA/issues/294)).
- **upkeep**: `-m` with `correct` no longer damages entries or sets the mode of the directory to 0 when the program is compiled anew on the system ([#541](https://github.com/OlliL/ZEUS-WEGA/issues/541)).
- **uucico**: files after the first one received are no longer slowed down by waits of 10 or 20 seconds ([#747](https://github.com/OlliL/ZEUS-WEGA/issues/747)). `-x` names the device that cannot be opened ([#630](https://github.com/OlliL/ZEUS-WEGA/issues/630)).
- **uuclean**: `-n` with a large number no longer deletes everything, and `-d` takes a directory below the current one ([#31](https://github.com/OlliL/ZEUS-WEGA/issues/31)). `-m` tells the right user, and all ten `-p` count ([#377](https://github.com/OlliL/ZEUS-WEGA/issues/377)).
- **uucp**: the log and `uustat` name the right system when files of several systems are asked for ([#42](https://github.com/OlliL/ZEUS-WEGA/issues/42)).
- **uucp**, **uux**, **uuxqt**, **uucico**, **uustat**, **uusub**: they no longer write into foreign memory when `TZ` is not set ([#625](https://github.com/OlliL/ZEUS-WEGA/issues/625)).
- **uupick**: `p` prints a file, and the names in a directory ([#722](https://github.com/OlliL/ZEUS-WEGA/issues/722)).
- **uustat**: `-c` removes all old entries, wherever they stand, and prints nothing ([#629](https://github.com/OlliL/ZEUS-WEGA/issues/629)). Job numbers and names of full length are handled right ([#628](https://github.com/OlliL/ZEUS-WEGA/issues/628)).
- **uuto**: without a file or a user it prints its usage, and the exit status is 2 ([#631](https://github.com/OlliL/ZEUS-WEGA/issues/631)).
- **uux**: nothing of a request that failed stays in the spool directory ([#41](https://github.com/OlliL/ZEUS-WEGA/issues/41)).
- **uuxqt**: another system can no longer run commands that are not in `L-cmds` by hiding them behind backquotes or `^`, nor redirect output ([#626](https://github.com/OlliL/ZEUS-WEGA/issues/626)). An empty request no longer runs the command of the one before ([#40](https://github.com/OlliL/ZEUS-WEGA/issues/40)). The output of a command may go to `~/name` on another system ([#627](https://github.com/OlliL/ZEUS-WEGA/issues/627)).
- **val**: no longer writes to the address 0 ([#451](https://github.com/OlliL/ZEUS-WEGA/issues/451)).
- **vls**, **vnews**: they end at the end of the input ([#429](https://github.com/OlliL/ZEUS-WEGA/issues/429)). `vls` no longer reads foreign memory without an argument, and frees the right entries when a page is left ([#430](https://github.com/OlliL/ZEUS-WEGA/issues/430)).
- **vls**, **vnews**: `h` moves as before with the libscreen of the update too, whose `getkey` gives it back as itself ([#767](https://github.com/OlliL/ZEUS-WEGA/issues/767)).
- **wc**: a file that cannot be opened gives the exit status 1, and an unknown option prints the usage ([#366](https://github.com/OlliL/ZEUS-WEGA/issues/366)).
- **whoami**: a user id without a name is reported as that, not as a damaged password file ([#410](https://github.com/OlliL/ZEUS-WEGA/issues/410)).
- **whois**: `whois -m` names the wrong field in its messages, ends with its input and changes nothing then, puts a new entry into an empty data base once, and can work with an entry that has too few fields. A caller without a line in `/etc/passwd` is refused ([#435](https://github.com/OlliL/ZEUS-WEGA/issues/435)).
- **write**: a line that begins with `!` is a command also when the input is a file. A terminal on the command line helps without `/etc/utmp` ([#274](https://github.com/OlliL/ZEUS-WEGA/issues/274)).
- **wtmpfix**: the offset in its messages is written by a function made for it; nothing changes in use ([#33](https://github.com/OlliL/ZEUS-WEGA/issues/33)).
- **wtmpfix**: its messages show the right place in the file ([#540](https://github.com/OlliL/ZEUS-WEGA/issues/540)).
- **wump**: no longer writes behind the table of the rooms ([#684](https://github.com/OlliL/ZEUS-WEGA/issues/684)); ends at the end of its input (^D) instead of running for ever, with exit status 0 ([#685](https://github.com/OlliL/ZEUS-WEGA/issues/685)).
- **xargs**: it runs all commands, not only the first one ([#362](https://github.com/OlliL/ZEUS-WEGA/issues/362)).
- **xq**: `-cp` and `-cs` without a value say so ([#624](https://github.com/OlliL/ZEUS-WEGA/issues/624)).
- **yacc**: negative numbers in the tables of y.tab.c have their sign in front of the digits ([#609](https://github.com/OlliL/ZEUS-WEGA/issues/609)).
- **yacc**: a wrong option ends with its message and status 1, no crash ([#569](https://github.com/OlliL/ZEUS-WEGA/issues/569)). A parser made by yacc no longer writes behind its stack when it is full ([#827](https://github.com/OlliL/ZEUS-WEGA/issues/827)): it says "yacc stack overflow" one step earlier; programs with a grammar of
  their own need to be made again.
- **zmenu**: it ends at the end of the input. Variables that are not set, a `%` in a menu and a menu file that is not whole do no harm ([#425](https://github.com/OlliL/ZEUS-WEGA/issues/425)).
- **zmenu**, **zmprint**: the hour with ZMTIME=AMPM ([#565](https://github.com/OlliL/ZEUS-WEGA/issues/565)).

#### common/lib

##### Changed Behaviour

- (ZEUS only) `/lib/malloc.o` is no longer installed: `malloc` comes from `/lib/slibc.a`. Leave the file out of the command line of your own links.
- **libc** `printf`: `%e` prints the exponent with its sign and at least two digits (`1.23e+04`, before `1.23e4`), as `printf(3)` says; the output of `units`, `acctmerg` and `adb` changes with it ([#773](https://github.com/OlliL/ZEUS-WEGA/issues/773)).
- **libc** `printf`, `gcvt`: the precision of `%g` is the number of significant digits, as `printf(3)` says: 100/3 is `33.3333`, before `33.333333`, also in the output of `awk`; `%G` no longer always prints an exponent ([#835](https://github.com/OlliL/ZEUS-WEGA/issues/835)).
- **libdm** `atoi`: a minus sign counts among the characters read ([#783](https://github.com/OlliL/ZEUS-WEGA/issues/783)).

##### Fixed Bugs

- **libacu** `getconfig`, `agetent`: only an entry with the whole name is taken: `tty4` no longer finds `tty40` ([#604](https://github.com/OlliL/ZEUS-WEGA/issues/604)).
- **libc** `dial`: `call.attr` = NULL works, the line keeps its settings ([#774](https://github.com/OlliL/ZEUS-WEGA/issues/774)); an unknown line is reported as unknown after a successful call too ([#775](https://github.com/OlliL/ZEUS-WEGA/issues/775)); an interrupted call sends the abort string to the dialer ([#587](https://github.com/OlliL/ZEUS-WEGA/issues/587)); the debug output shows the answer of the dialer ([#588](https://github.com/OlliL/ZEUS-WEGA/issues/588)); segmented programs with `dial` link ([#776](https://github.com/OlliL/ZEUS-WEGA/issues/776)).
- **libc** `fclose`: the next stream no longer uses the buffer given to `setbuf` for the closed one, and no longer writes old bytes in front of its own ([#771](https://github.com/OlliL/ZEUS-WEGA/issues/771)).
- **libc** `lsearch`: keys with a byte 0 in them, such as small numbers, no longer make it run past the table ([#770](https://github.com/OlliL/ZEUS-WEGA/issues/770)).
- **libc** `malloc`: a block that fills new memory to its end no longer destroys the list of the blocks; before, a later call could end with a memory fault or never ([#815](https://github.com/OlliL/ZEUS-WEGA/issues/815)).
- **libc** `mdmctl`: after a failure `errno` is the error ([#473](https://github.com/OlliL/ZEUS-WEGA/issues/473)).
- **libc** `perror`: the error 38 has its text, "Text segment number too big", and its name `ETSN2BIG` in `errno.h` ([#731](https://github.com/OlliL/ZEUS-WEGA/issues/731)).
- **libc** `printf`: `%l` with a letter it does not know prints the two characters and no longer repeats old text behind them ([#838](https://github.com/OlliL/ZEUS-WEGA/issues/838)).
- **libc** `printf`: with `%05d` the sign of a negative number stands in front of the zeros: `-0042`, before `00-42` ([#772](https://github.com/OlliL/ZEUS-WEGA/issues/772)). Nothing changes in use: [#174](https://github.com/OlliL/ZEUS-WEGA/issues/174).
- **libc** `putc`: writing to a stream opened for reading is reported as an error ([#836](https://github.com/OlliL/ZEUS-WEGA/issues/836)).
- **libc** `setpgrp`: in segmented programs it makes a process group; before, it only returned the old one ([#475](https://github.com/OlliL/ZEUS-WEGA/issues/475)).
- **libc** `signal`: returns SIG_DFL when the action has run and the signal is back at its default; an illegal signal gives `EINVAL` ([#240](https://github.com/OlliL/ZEUS-WEGA/issues/240)).
- **libc** `ssignal`: the signals 1 to 3 no longer overwrite other variables ([#769](https://github.com/OlliL/ZEUS-WEGA/issues/769)).
- **libc** `symscan`: a name of more than 8 characters is compared, not only its length ([#170](https://github.com/OlliL/ZEUS-WEGA/issues/170), [#204](https://github.com/OlliL/ZEUS-WEGA/issues/204)).
- **libc** `tzset`: without `TZ` zones east of Greenwich no longer end the program with a memory fault ([#586](https://github.com/OlliL/ZEUS-WEGA/issues/586)), zones 10 hours and more west of it are right ([#632](https://github.com/OlliL/ZEUS-WEGA/issues/632)).
- **libc** `wait`: in segmented programs the status is stored in a global variable too ([#474](https://github.com/OlliL/ZEUS-WEGA/issues/474)).
- **libc**: `printf` prints the sign of a negative number only where one is printed; before, a `-` could appear in front of `%s` or `%c` ([#543](https://github.com/OlliL/ZEUS-WEGA/issues/543)).
- **libc**: `malloc` keeps off memory another part of the program has taken with `sbrk` ([#561](https://github.com/OlliL/ZEUS-WEGA/issues/561)).
- **libc**: `libc.a` is an ordinary archive of `ar`, also in its fill byte ([#171](https://github.com/OlliL/ZEUS-WEGA/issues/171)).
- **libcisam**: `isperror` has the texts of `EFNAME` and `ENOLOK` ([#20](https://github.com/OlliL/ZEUS-WEGA/issues/20)); no byte 0 in the message of a fatal error ([#18](https://github.com/OlliL/ZEUS-WEGA/issues/18)). Nothing changes in use: [#19](https://github.com/OlliL/ZEUS-WEGA/issues/19).
- **libcurses**: `scanw`, `wscanw` store all items, not only the first ([#602](https://github.com/OlliL/ZEUS-WEGA/issues/602)); programs with `mvscanw`, `mvwscanw` link ([#603](https://github.com/OlliL/ZEUS-WEGA/issues/603)); `delch` draws the rest of the line at the next refresh ([#601](https://github.com/OlliL/ZEUS-WEGA/issues/601)); `unctrl` of `curses(3)` is in `curses.h` ([#781](https://github.com/OlliL/ZEUS-WEGA/issues/781)).
- **libdm**: programs link again ([#605](https://github.com/OlliL/ZEUS-WEGA/issues/605)); `read` from the terminal stores bytes, not words ([#607](https://github.com/OlliL/ZEUS-WEGA/issues/607)), and works segmented ([#606](https://github.com/OlliL/ZEUS-WEGA/issues/606)); `symscan` compares long names, not only their length ([#608](https://github.com/OlliL/ZEUS-WEGA/issues/608)).
- **libm** `exp`: works up to 709.78, before to 709 ([#51](https://github.com/OlliL/ZEUS-WEGA/issues/51)).
- **libmp**: `mout`, `omout` and `fmout` no longer end segmented programs with a memory fault ([#777](https://github.com/OlliL/ZEUS-WEGA/issues/777)); `fmin` leaves the character behind a number in its file ([#837](https://github.com/OlliL/ZEUS-WEGA/issues/837)); a dividend of 0 no longer reads foreign memory ([#46](https://github.com/OlliL/ZEUS-WEGA/issues/46)).
- **libp**: PLZ programs can use the logical units 16 to 19; before, they wrote over other data ([#457](https://github.com/OlliL/ZEUS-WEGA/issues/457)).
- **libp**: PLZ programs that call `BGETSEQ` or `BPUTSEQ` no longer run on into other code ([#782](https://github.com/OlliL/ZEUS-WEGA/issues/782)).
- **libPW**: `regcmp` takes more than six parts (segmented: three) ([#50](https://github.com/OlliL/ZEUS-WEGA/issues/50)); `regex` stores more values than fit into the registers ([#49](https://github.com/OlliL/ZEUS-WEGA/issues/49)); `xfree` joins free blocks properly ([#47](https://github.com/OlliL/ZEUS-WEGA/issues/47)), and `xalloc` knows the end of its memory in segmented programs ([#48](https://github.com/OlliL/ZEUS-WEGA/issues/48)).
- **libPW**: `userdir` returns the login directory, not the comment field ([#778](https://github.com/OlliL/ZEUS-WEGA/issues/778)); `xlink`, `xunlink`, `logname`, `lockit` and `xcreat` work in segmented programs ([#779](https://github.com/OlliL/ZEUS-WEGA/issues/779)). `regex(3)` names the variable `__loc1` as the library does ([#780](https://github.com/OlliL/ZEUS-WEGA/issues/780)).
- **libscreen**: `pagefor` shows every line at the change of a page ([#21](https://github.com/OlliL/ZEUS-WEGA/issues/21)); `help` puts the cursor back also when the screen could not be saved ([#23](https://github.com/OlliL/ZEUS-WEGA/issues/23)).
- **libtermlib**: any number of `tgetent` calls with `tc=` in the entry ([#45](https://github.com/OlliL/ZEUS-WEGA/issues/45)); a `tc=` without a colon behind it no longer reads foreign memory ([#27](https://github.com/OlliL/ZEUS-WEGA/issues/27)); an entry that names itself ends with the message "Infinite tc= loop", not with a memory fault.

#### common/uts

##### Changed Behaviour

- **kernel**: names itself Release 3.3 at the start and in `uname`, on both systems, with the date of the release behind "Generated" (before: 1989 or 1984). A kernel made with sysgen still shows the time at which it was made ([#905](https://github.com/OlliL/ZEUS-WEGA/issues/905)).
- **kernel**: a user or group number of 60000 and more is refused by `setuid` and `setgid`; before, numbers from 32768 on were compared with their sign and let through ([#492](https://github.com/OlliL/ZEUS-WEGA/issues/492)).

##### Fixed Bugs

- **kernel**: the system calls behind `sread` and `swrite` no longer write two words behind the room for their arguments ([#753](https://github.com/OlliL/ZEUS-WEGA/issues/753)).
- **kernel**: a product of two `double` numbers is rounded right also when only the last guard bits decide ([#56](https://github.com/OlliL/ZEUS-WEGA/issues/56)).
- **kernel**: record locks (`lkdata`): when the table of locks is full, the call ends with its error and the locks stay as they were; before, locks of others could get lost or the table be damaged ([#194](https://github.com/OlliL/ZEUS-WEGA/issues/194)).
- **kernel**: `mkseg` refuses the number of the stack segment and a segment more than the table holds; before, the stack could be given away ([#728](https://github.com/OlliL/ZEUS-WEGA/issues/728)).
- **kernel**: a segmented program linked with `sld -Ms63` runs; before, it ended at its start with "Memory fault" ([#873](https://github.com/OlliL/ZEUS-WEGA/issues/873)). The stack can only be in segment 63 or, with `-z`, in 127: a program with it elsewhere does not run.
- **kernel**: a program can profile its segment 0, where `scc` puts the code ([#476](https://github.com/OlliL/ZEUS-WEGA/issues/476)).
- **kernel**: `ulimit(3)` of a segmented program gives an address that can be used ([#637](https://github.com/OlliL/ZEUS-WEGA/issues/637)).
- **kernel**: a trap of the floating point processor gives the signal that fits its cause; before, always SIGFPE ([#710](https://github.com/OlliL/ZEUS-WEGA/issues/710)). Its configuration is set right at the start ([#839](https://github.com/OlliL/ZEUS-WEGA/issues/839)). Only machines with this processor.
- **kernel**: a panic shows segment 0 of the process too ([#741](https://github.com/OlliL/ZEUS-WEGA/issues/741)).
- **kernel**: the start of the buffers is written once instead of five times. Nothing changes in use ([#733](https://github.com/OlliL/ZEUS-WEGA/issues/733)).

### zeus: src/zeus, the sources only ZEUS has

#### zeus/cmd

##### Changed Behaviour

- **isrio**: the exit status is 0 ([#700](https://github.com/OlliL/ZEUS-WEGA/issues/700)).
- **reserv**, **taper**: `-f` ends with 1 when the drive is free already, as the manual says. A reservation that fails gives its exit status ([#697](https://github.com/OlliL/ZEUS-WEGA/issues/697)).
- **restor**: ends with status 1 when a question gets no answer because the input is at its end; `r` then writes nothing ([#651](https://github.com/OlliL/ZEUS-WEGA/issues/651)).
- **slink**: the exit status is that of `ld`, 0 when all went well ([#702](https://github.com/OlliL/ZEUS-WEGA/issues/702)).
- **tar**: ends with status 8 when a file could not be archived ([#645](https://github.com/OlliL/ZEUS-WEGA/issues/645)).

##### Fixed Bugs

- **adventure**: every user can go on with a suspended game. It ends when its input ends, and `hours` says that the cave is always open, as it is ([#704](https://github.com/OlliL/ZEUS-WEGA/issues/704)).
- **crash**: a last line without a newline ([#675](https://github.com/OlliL/ZEUS-WEGA/issues/675)) and a word in place of an address ([#677](https://github.com/OlliL/ZEUS-WEGA/issues/677)) do no harm. `file` shows `ndelay` for that flag ([#673](https://github.com/OlliL/ZEUS-WEGA/issues/673)). The limits of a segment are those of the hardware ([#674](https://github.com/OlliL/ZEUS-WEGA/issues/674)).
- **crash**: long names are shown whole, and their ends are no longer taken for symbols ([#669](https://github.com/OlliL/ZEUS-WEGA/issues/669), [#673](https://github.com/OlliL/ZEUS-WEGA/issues/673)). Slots behind the end of a table are out of range ([#670](https://github.com/OlliL/ZEUS-WEGA/issues/670)). `od` and `pd` show the right addresses before long values ([#671](https://github.com/OlliL/ZEUS-WEGA/issues/671)). A name list with relocation is read ([#672](https://github.com/OlliL/ZEUS-WEGA/issues/672)).
- **crash**: `buf` no longer shows "write" for buffers marked "delwri" ([#676](https://github.com/OlliL/ZEUS-WEGA/issues/676)).
- **crash**, **frec**: dead code out. Nothing changes in use ([#879](https://github.com/OlliL/ZEUS-WEGA/issues/879)).
- **dump**: the entry in `/etc/ddate` is replaced, the one of another file system behind it is no longer lost, which made the next incremental dump begin at a wrong date ([#852](https://github.com/OlliL/ZEUS-WEGA/issues/852)). The density given with `d` counts in the estimate ([#648](https://github.com/OlliL/ZEUS-WEGA/issues/648)); a blocking factor that is not 1 to 20 is refused ([#649](https://github.com/OlliL/ZEUS-WEGA/issues/649)). The name of another drive for the next tape may be longer than the first ([#650](https://github.com/OlliL/ZEUS-WEGA/issues/650)). A full file system is noticed when the dump goes into a file, and the estimate for a new file no longer speaks of tapes ([#852](https://github.com/OlliL/ZEUS-WEGA/issues/852)).
- **dump**: the entries of /etc/ddate hold no leftover bytes behind the name ([#550](https://github.com/OlliL/ZEUS-WEGA/issues/550)).
- **frec**: a file with holes comes back in its right length ([#663](https://github.com/OlliL/ZEUS-WEGA/issues/663)), a device file with its device number ([#664](https://github.com/OlliL/ZEUS-WEGA/issues/664)). A directory whose name begins with a dot is made ([#665](https://github.com/OlliL/ZEUS-WEGA/issues/665)), and a file that is there already is replaced as a whole ([#666](https://github.com/OlliL/ZEUS-WEGA/issues/666)). From a copy on several tapes, and from a file system of more than 32767 blocks, the right blocks are taken ([#851](https://github.com/OlliL/ZEUS-WEGA/issues/851)). The numbers in the messages are right ([#667](https://github.com/OlliL/ZEUS-WEGA/issues/667)).
- **frec**: without `-f` it no longer depends on leftovers of the memory.
- **icpcntrl**, **icpload**: a number above 2 is refused, `01` is the ICP 1. `icpload` finds a protocol that crosses a segment or lies over the tables of the system ([#719](https://github.com/OlliL/ZEUS-WEGA/issues/719)).
- **icpcntrl**, **icpload**, **mktape**, **sysgen**: the exit status is 0 when nothing went wrong; before, it was by chance ([#874](https://github.com/OlliL/ZEUS-WEGA/issues/874)).
- **learn**: the lessons that need `getline.o`, `getnum.o` ([#681](https://github.com/OlliL/ZEUS-WEGA/issues/681)) or `lcount` ([#692](https://github.com/OlliL/ZEUS-WEGA/issues/692)) can be solved.
- **mkmt**: a wrong argument gives the usage and exit status 1 ([#694](https://github.com/OlliL/ZEUS-WEGA/issues/694)).
- **reserv**, **taper**: `-f` no longer ends all processes when nobody has reserved the drive before ([#696](https://github.com/OlliL/ZEUS-WEGA/issues/696)).
- **restor**: a "y" alone, after an answer with a new name, no longer writes the next file over the one before. A file that ends with a hole gets its full length, and a full file system is noticed ([#853](https://github.com/OlliL/ZEUS-WEGA/issues/853)). The number of free blocks is right after `r` for files with holes too ([#653](https://github.com/OlliL/ZEUS-WEGA/issues/653)). The answers can come from a file ([#651](https://github.com/OlliL/ZEUS-WEGA/issues/651)), the name of another drive may be longer than the first ([#650](https://github.com/OlliL/ZEUS-WEGA/issues/650)), and `v` without `l` is reported for `t` and `r` too ([#652](https://github.com/OlliL/ZEUS-WEGA/issues/652)).
- **samkfs**: the interleave is taken as it is typed: `16 9` was 16 and 96. An answer without a second number is asked for again ([#736](https://github.com/OlliL/ZEUS-WEGA/issues/736)).
- **sarestor**: the name of a tape may be longer than 7 characters. A type of a disk that does not exist, or a unit or an offset that is no number, is asked for again; a read error at the beginning of the tape no longer upsets the reading of the rest ([#742](https://github.com/OlliL/ZEUS-WEGA/issues/742)).
- **sawbz**: the questions for the unit and the minor device number work, and 16 virtual disks are taken ([#740](https://github.com/OlliL/ZEUS-WEGA/issues/740)).
- **slink**: modules with names of more than 8 characters work ([#702](https://github.com/OlliL/ZEUS-WEGA/issues/702)).
- **sysgen**: it ends when the input ends. An empty answer is asked again without losing the next line, names that are too long are refused, and `z.o` stays when it was there before ([#720](https://github.com/OlliL/ZEUS-WEGA/issues/720)).
- **tar**: `r` and `u` add to an archive in a file; before, the new files were lost ([#642](https://github.com/OlliL/ZEUS-WEGA/issues/642)). `x` with `q` stops only when every name was found, and reports the others ([#643](https://github.com/OlliL/ZEUS-WEGA/issues/643)). At the questions of `w` the end of the input counts as no, and a blank without a name is harmless ([#644](https://github.com/OlliL/ZEUS-WEGA/issues/644)). A long name of the working directory does no harm ([#233](https://github.com/OlliL/ZEUS-WEGA/issues/233)). SIGTERM leaves a complete archive ([#241](https://github.com/OlliL/ZEUS-WEGA/issues/241)). An archive that was cut off is reported, before tar never ended ([#849](https://github.com/OlliL/ZEUS-WEGA/issues/849)). Nothing changes in use: a write through an unset pointer is gone ([#646](https://github.com/OlliL/ZEUS-WEGA/issues/646)).
- **tar**: the end of the last block of a file is filled with zeros, not with leftovers of the memory ([#553](https://github.com/OlliL/ZEUS-WEGA/issues/553)).
- **vhm**: it ends with its input, asks again when an answer is no number, and takes no words with `'` or `&` ([#703](https://github.com/OlliL/ZEUS-WEGA/issues/703)).
- **volcopy**: a copy from disk to disk copies the file system; before, nothing was written and the status was 0 ([#658](https://github.com/OlliL/ZEUS-WEGA/issues/658)). A copy to a streaming tape holds the end of the file system too ([#659](https://github.com/OlliL/ZEUS-WEGA/issues/659)). `-reel` goes on at the right block ([#660](https://github.com/OlliL/ZEUS-WEGA/issues/660)). What cannot be read is zeros in the copy, not old data ([#661](https://github.com/OlliL/ZEUS-WEGA/issues/661)). A drive named at the change of the tape is kept for the next question ([#746](https://github.com/OlliL/ZEUS-WEGA/issues/746)). After a write error on the first tape a second try copies all again, and `frec` finds its files on every tape of a copy ([#850](https://github.com/OlliL/ZEUS-WEGA/issues/850)). The block number in a message is right ([#662](https://github.com/OlliL/ZEUS-WEGA/issues/662)).
- **voldump**: ends with a status other than 0 after an error, and rewinds the tape then ([#695](https://github.com/OlliL/ZEUS-WEGA/issues/695)). An answer other than `y` is asked for again ([#726](https://github.com/OlliL/ZEUS-WEGA/issues/726)).
- **wbz**: an answer that is too long is asked for again and no longer ends the program, and `wbz` ends at the end of its input. A number that is none is asked for again. The exit status is 0 when all went well ([#698](https://github.com/OlliL/ZEUS-WEGA/issues/698)).

#### zeus/man

##### Changed Behaviour

- The manual pages are packed on the installation tape (`ls.1.z`) and stay so on the disk, which leaves about 880 blocks more free in `/usr`. The first `man` of a page takes a little longer; `pcat` prints its source.

##### Fixed Bugs

- **isrio**(1): without an answer of the terminal it prints `n` ([#700](https://github.com/OlliL/ZEUS-WEGA/issues/700)).
- **ulimit(2)**: the page says what the system does: the limit is 0 until it is set, and a write beyond it is not refused ([#637](https://github.com/OlliL/ZEUS-WEGA/issues/637)).

#### zeus/uts

##### Changed Behaviour

- **installation tape**: the files are in the order of 3.21 and the installation goes the same way, but the first of the two dumps for `/` and for `/usr` has the whole system now, the second is empty. Every file on the tape and the disks has the date of the release.
- **kernel**: the second name of `/zeus` is `/zeus2_3.3` now; before, `/zeus2_3.21`.
- **kernel**: `/usr/sys/sys/sys1.o` is no longer installed: it is in the library `LIB1` of the same directory.

##### Fixed Bugs

- **boot**: a file name that cannot be opened may be typed any number of times; a nonsegmented program starts at the right address; "Not enough memory to boot" stops the loading; a line that is too long is cut ([#721](https://github.com/OlliL/ZEUS-WEGA/issues/721)).
- **boot**, disks `smd` and `md`, tape `mt`: a controller that does not answer gives a message instead of waiting for ever, an error is tried again with a restore of the drive, a unit above 3 is refused, the message of a fatal error shows the error ([#721](https://github.com/OlliL/ZEUS-WEGA/issues/721)).
- **kernel**: a disk whose block 0 cannot be read no longer blocks the next open of a disk ([#734](https://github.com/OlliL/ZEUS-WEGA/issues/734)).
- **kernel**: a system call interrupted by a segment trap is repeated by the right instruction ([#709](https://github.com/OlliL/ZEUS-WEGA/issues/709)).
- **kernel**: a panic shows the terminals with a pending interrupt ([#711](https://github.com/OlliL/ZEUS-WEGA/issues/711)).
- **kernel**, disk driver `md`: drives behind a gap in their numbers are served, an unexpected interrupt no longer disturbs the count of the running requests ([#766](https://github.com/OlliL/ZEUS-WEGA/issues/766)).
- **kernel**, tape driver `mt`: the call that skips files gives the number of the blocks it went over, the flag of a write error is cleared ([#715](https://github.com/OlliL/ZEUS-WEGA/issues/715)). Its table has the right size ([#718](https://github.com/OlliL/ZEUS-WEGA/issues/718)).
- **kernel**, ICP: a board that does not answer is reported with its number, and its users are told ([#716](https://github.com/OlliL/ZEUS-WEGA/issues/716)). A command for a port that does not exist leaves the interrupts on ([#717](https://github.com/OlliL/ZEUS-WEGA/issues/717)).
- **kernel**: the console driver gives the interrupts back as they were ([#712](https://github.com/OlliL/ZEUS-WEGA/issues/712)); the reset of the CIO waits as long as intended ([#713](https://github.com/OlliL/ZEUS-WEGA/issues/713)).

### wega: src/wega, the sources only WEGA has

#### wega/cmd

##### Changed Behaviour

- **doscat**: a disk without a file name (`doscat /dev/fd0:`) gives a message; before, the raw disk was written to the terminal ([#256](https://github.com/OlliL/ZEUS-WEGA/issues/256)). A directory gives a message and status 2 ([#844](https://github.com/OlliL/ZEUS-WEGA/issues/844)).
- **doscat**, **dosdir**, **dosls**, **dosmkdir**, **dosrmdir**, **doscp**: with a WEGA name (one without a colon) they end with the exit status of the `cat`, `ls`, `mkdir`, `rmdir` or `cp` that does the work; before always 0 ([#256](https://github.com/OlliL/ZEUS-WEGA/issues/256)).
- **dosformat**: an option that does not fit the device, or that is not exactly `-48ds9`, `-96ds9` or `-96ds15`, is refused; before, the option was ignored for a device and the disk written in another format ([#260](https://github.com/OlliL/ZEUS-WEGA/issues/260)).
- **format**, **verify**, **copydisk**: version 1.6 instead of 1.5. After you have answered the question, DEL, a hangup or `kill` no longer stops them in the middle of a disk.
- **new.install**: the manual pages stay packed on the disk, which leaves about 1000 blocks more free in `/usr`. The first `man` of a page takes a little longer; `pcat` prints its source. Nothing is unpacked into the mounted `/usr` any more ([#328](https://github.com/OlliL/ZEUS-WEGA/issues/328)).
- **pburn**: version 2.6 instead of 2.1. It checks the CRC after programming. With `-w` the offset of the EPROM chooses the bytes: an even one `even_prom`, an odd one `odd_prom`; `-l` is the length of both together.
- **restor**: `x` writes a file under its name and with its mode, its directories are made, as the manual says; before, the number of the i-node was meant to be the name ([#855](https://github.com/OlliL/ZEUS-WEGA/issues/855)).
- **tar**: ends with status 8 when a file could not be archived or extracted or a name is not in the archive, with 1 after a signal; before always 0 ([#848](https://github.com/OlliL/ZEUS-WEGA/issues/848)). "tar: blocksize = N" is no longer printed for an archive in a file ([#232](https://github.com/OlliL/ZEUS-WEGA/issues/232)).

##### Fixed Bugs

- **bcmp**: it reports when one file is only the beginning of the other. With one name it compares the standard input with that file ([#313](https://github.com/OlliL/ZEUS-WEGA/issues/313)).
- **bd**: unprintable bytes in the last line are shown as dots, and a file of full lines no longer ends with an empty one ([#314](https://github.com/OlliL/ZEUS-WEGA/issues/314)).
- **dfilter**: `-0` is taken as the manual says. Bold print at the very end is switched off, and nothing is printed twice ([#418](https://github.com/OlliL/ZEUS-WEGA/issues/418)).
- **doscat**, **doscp**: Control-Z ends a text file wherever it stands; before, the rest of a long file was copied from the next cluster on. A CR LF split between two clusters becomes one newline, without a blank in front ([#255](https://github.com/OlliL/ZEUS-WEGA/issues/255)).
- **doscp**: a file that does not fit on the DCP disk gives the message "kein Platz", and the old version stays on the disk; before, files on it could be damaged ([#386](https://github.com/OlliL/ZEUS-WEGA/issues/386)). No remains of the memory stand behind the end of a file, and a failed copy leaves no clusters in use ([#173](https://github.com/OlliL/ZEUS-WEGA/issues/173)). A file can be copied under a new name into a directory of the disk ([#385](https://github.com/OlliL/ZEUS-WEGA/issues/385)). A copy that cannot be made leaves the file it was to replace as it is, on both sides, and the name of the target directory keeps its upper case ([#843](https://github.com/OlliL/ZEUS-WEGA/issues/843)).
- **doscp**, **dosmkdir**: a directory of the disk that is full grows without damage to other files ([#172](https://github.com/OlliL/ZEUS-WEGA/issues/172)). The time of a new entry is right; before it was up to a minute early ([#251](https://github.com/OlliL/ZEUS-WEGA/issues/251)).
- **dosdir**: the free bytes of a full disk are 0, not `???` ([#254](https://github.com/OlliL/ZEUS-WEGA/issues/254)). Years from 2000 on and the dates of `.` and `..` are right ([#252](https://github.com/OlliL/ZEUS-WEGA/issues/252)).
- **dosdir**: the first letter of the first entry is right in every listing ([#544](https://github.com/OlliL/ZEUS-WEGA/issues/544)).
- **dosformat**: the disk of `-48ds9` carries the right format mark in its FAT; an image file may lie in a directory named `dev` ([#260](https://github.com/OlliL/ZEUS-WEGA/issues/260)). A directory is refused ([#261](https://github.com/OlliL/ZEUS-WEGA/issues/261)).
- **dosls**, **dosdir**, **doscat**, **doscp**, **dosrm**, **dosmkdir**, **dosrmdir**: `.` and `..` in a DCP path lead to the right directory ([#250](https://github.com/OlliL/ZEUS-WEGA/issues/250)). A path that is too long is refused with a message, not cut off ([#249](https://github.com/OlliL/ZEUS-WEGA/issues/249)). Hidden directories can be used, the label of the disk is not taken for a file, more than one `/` does no harm ([#844](https://github.com/OlliL/ZEUS-WEGA/issues/844)).
- **dosmkdir**: when the disk has no room, nothing on it is changed, and the message says so ([#253](https://github.com/OlliL/ZEUS-WEGA/issues/253)).
- **dosrm**: a file of length 0 written by another system can be removed without damage to the FAT ([#257](https://github.com/OlliL/ZEUS-WEGA/issues/257)).
- **dosrmdir**: a directory in a large directory is really removed; before, a file on the disk was damaged instead ([#258](https://github.com/OlliL/ZEUS-WEGA/issues/258)). A large directory whose files are all removed counts as empty ([#259](https://github.com/OlliL/ZEUS-WEGA/issues/259)). `.` and `..` are refused ([#844](https://github.com/OlliL/ZEUS-WEGA/issues/844)).
- **dump**: a write error ends the dump with a message; before, it went on to DONE. When nobody can answer the question for the next disk, dump ends and does not write over the first disk ([#854](https://github.com/OlliL/ZEUS-WEGA/issues/854)). The entry in `/etc/ddate` is replaced, that of another file system is not lost, and the status after a good dump is 0 ([#275](https://github.com/OlliL/ZEUS-WEGA/issues/275)).
- **dump**: the entries of /etc/ddate hold no leftover bytes behind the name ([#550](https://github.com/OlliL/ZEUS-WEGA/issues/550)).
- **dumpdir**: reads an archive in a file too ([#855](https://github.com/OlliL/ZEUS-WEGA/issues/855)). A medium with nothing on it is no dump-archiv, and no temporary file stays behind ([#276](https://github.com/OlliL/ZEUS-WEGA/issues/276)).
- **fc**, **fsc**: `fc` names itself in its usage. When the compiler or `fse` cannot be started, that is said ([#16](https://github.com/OlliL/ZEUS-WEGA/issues/16)).
- **format**, **verify**, **copydisk**: a directory is refused as what it is, no device ([#246](https://github.com/OlliL/ZEUS-WEGA/issues/246)).
- **fse**: `.fse` and the parameter block hold no rubbish behind the names ([#263](https://github.com/OlliL/ZEUS-WEGA/issues/263), [#264](https://github.com/OlliL/ZEUS-WEGA/issues/264)). `-M` without enough memory is noticed ([#863](https://github.com/OlliL/ZEUS-WEGA/issues/863)).
- **fse**: a small letter takes back the option its capital letter has set ([#267](https://github.com/OlliL/ZEUS-WEGA/issues/267)). It ends when the input ends at a question ([#265](https://github.com/OlliL/ZEUS-WEGA/issues/265)). Without `TERM` it gives its message ([#266](https://github.com/OlliL/ZEUS-WEGA/issues/266)).
- **getud**: a block that came with a fault is asked for again, up to three times ([#235](https://github.com/OlliL/ZEUS-WEGA/issues/235)). It no longer waits for ever when the file cannot be made ([#234](https://github.com/OlliL/ZEUS-WEGA/issues/234)).
- **gld**: dead code out. Nothing changes in use ([#879](https://github.com/OlliL/ZEUS-WEGA/issues/879)).
- **gld**: a directory behind `-L` may hold the letters `e`, `l` and `o`; before, `-L/usr/lib` failed ([#110](https://github.com/OlliL/ZEUS-WEGA/issues/110)). Functions with names of more than 8 characters are found in a library with a table of contents ([#111](https://github.com/OlliL/ZEUS-WEGA/issues/111)). A library may stand in front of the first object ([#112](https://github.com/OlliL/ZEUS-WEGA/issues/112)). Relative and short addresses to other modules and sections are resolved, without lines for debugging on the terminal ([#113](https://github.com/OlliL/ZEUS-WEGA/issues/113)). A section may have up to 65534 bytes; from 32 KB on `gld` could hang. With no object it says "nothing to load" ([#114](https://github.com/OlliL/ZEUS-WEGA/issues/114)). The size of a library member is rounded rightly ([#12](https://github.com/OlliL/ZEUS-WEGA/issues/12)). A run that fails leaves no half-written file of `-o`.
- **pburn**: DEL while the card works waits for the end of the request ([#245](https://github.com/OlliL/ZEUS-WEGA/issues/245)). A byte you type in is read into a variable of the right size ([#238](https://github.com/OlliL/ZEUS-WEGA/issues/238)).
- **putud**, **getud**: names longer than the 32 characters of UDOS are refused ([#236](https://github.com/OlliL/ZEUS-WEGA/issues/236)). `-f` changes no byte of a procedure file ([#237](https://github.com/OlliL/ZEUS-WEGA/issues/237)).
- **restor**: `x` finds the files; before, every name was "not on the archiv" ([#337](https://github.com/OlliL/ZEUS-WEGA/issues/337)). An archive in a file can be read, and the numbers of free blocks and i-nodes are right after `r` ([#855](https://github.com/OlliL/ZEUS-WEGA/issues/855)). `r` no longer leaves bytes of its memory in the super block ([#336](https://github.com/OlliL/ZEUS-WEGA/issues/336)).
- **sa.timer**: 31 December of a leap year is shown as such, no longer as 1 January ([#900](https://github.com/OlliL/ZEUS-WEGA/issues/900)). An incomplete date or time is no longer taken, with 0 for what is missing: it asks again ([#903](https://github.com/OlliL/ZEUS-WEGA/issues/903)).
- **tar**: a directory that is not there is reported; before, a file of the same name in the working directory was archived in its place ([#846](https://github.com/OlliL/ZEUS-WEGA/issues/846)). As a user who is not root, `x` puts the files into the directories it makes, also when they belong to somebody else in the archive ([#847](https://github.com/OlliL/ZEUS-WEGA/issues/847)), and sets their time ([#242](https://github.com/OlliL/ZEUS-WEGA/issues/242)). SIGTERM leaves a complete archive, as an interrupt does ([#241](https://github.com/OlliL/ZEUS-WEGA/issues/241)). A long name of the working directory does no harm ([#233](https://github.com/OlliL/ZEUS-WEGA/issues/233)). An archive that was cut off is reported, before tar never ended; a full medium is noticed at the last block too ([#849](https://github.com/OlliL/ZEUS-WEGA/issues/849)).
- **tar**: the end of the last block of a file is filled with zeros, not with leftovers of the memory ([#553](https://github.com/OlliL/ZEUS-WEGA/issues/553)).
- **uuclear**: nothing changes in use: it always removed the old files ([#311](https://github.com/OlliL/ZEUS-WEGA/issues/311)).
- **uusend**: `~user/file` works ([#378](https://github.com/OlliL/ZEUS-WEGA/issues/378)).
- **uusetty**: a speed of more than one digit no longer spoils `/etc/inittab` ([#490](https://github.com/OlliL/ZEUS-WEGA/issues/490)), and the terminal gets its mode ([#39](https://github.com/OlliL/ZEUS-WEGA/issues/39)).
- **verify**: for a device that is no floppy it prints its message; it ended with a memory fault ([#239](https://github.com/OlliL/ZEUS-WEGA/issues/239)).

#### wega/uts

##### New Features

- **kernel**, **sa.timer**: the clock module with the RTC-72421 of Epson is supported beside the original one with the U130, whose calendar ended in 2019. The same kernel and the same `sa.timer` work with either and find out which one is there; the new one is good until 2037. `sa.timer`, loaded in place of the kernel, sets the clock. Without a module the system starts as before. A clock without a battery is not taken for one that is set: a U130 at 1 January 2000, where it starts then, counts as not set. How it works: [#899](https://github.com/OlliL/ZEUS-WEGA/issues/899); the board with its circuit diagram: https://www.pofo.de/P8000/rtc.php

##### Changed Behaviour

- **floppies**, **disks**: every file has the date of the release; before, 5 January 1989. On the start disk the programs of UDOS and the firmware keep their own dates.

##### Fixed Bugs

- **kernel**: `u.o` is made by `cas` alone, without a script that changes bytes in it; nothing changes in use ([#196](https://github.com/OlliL/ZEUS-WEGA/issues/196)).
- **kernel**: the kernel installed has the same drivers as one made with `sysgen` ([#192](https://github.com/OlliL/ZEUS-WEGA/issues/192), [#193](https://github.com/OlliL/ZEUS-WEGA/issues/193)). `/dev/rlp` and `/dev/rlp2` are the raw printer that lp(4) describes ([#840](https://github.com/OlliL/ZEUS-WEGA/issues/840)).
- **kernel**: `wpar.o` belongs to the `wpar.c` and the kernel beside it ([#195](https://github.com/OlliL/ZEUS-WEGA/issues/195)).
- **kernel**, **sa.timer**: the clock module: a digit that cannot be read or a date that does not exist gives no wrong date any more, a clock that stands no longer stops the start, midnight between the date and the time is noticed ([#735](https://github.com/OlliL/ZEUS-WEGA/issues/735)).

## 3.21 update (2026-12-29)

The corrections Zilog delivered for ZEUS 3.21 on a tape of their own, and the same for WEGA. The entries say what is different from 3.21; everything not named here is as in 3.21. Whoever installs the tape on a running ZEUS 3.21
must make a new kernel with `sysgen` afterwards, the tape brings only its parts.

### common: src/common, the sources of both systems

#### common/cmd

##### New Features

- **cparse**, **scparse**: 5000 entries for arrays and structures (3.21: 950) and three times the room for the names of a source file (20000 bytes), so that larger sources compile; "dimension table overflow" comes much later.
- **cpp**: up to 3000 names can be defined (3.21: 1000), with 32000 bytes for their texts (3.21: 16000).
- (ZEUS only) **nroff**, **troff** `-me`: the package is complete. In 3.21 its parts in `/usr/lib/me` were missing, so section headings, footnotes, tables, formulas and the index did not work.
- **sld**: up to 1024 members can be taken from archives in one link (3.21: 512).

##### Changed Behaviour

- **get**: the warning "Inex conflict" names `co25` and `co26` (3.21: `co12` and `co13`, the help texts of other messages); `help` has no text for them yet ([#764](https://github.com/OlliL/ZEUS-WEGA/issues/764)).

##### Fixed Bugs

- **cc**, **scc**: a static `int`, `long` or pointer behind a static `char` no longer overlaps the variable in front of it ([#755](https://github.com/OlliL/ZEUS-WEGA/issues/755)).
- **cc**, **scc**: a string constant used as a condition is true (`if (p && "abc")`; 3.21: false; [#555](https://github.com/OlliL/ZEUS-WEGA/issues/555)).
- **cc**, **scc**: `f() >= 0` and `f() < 0` with an unsigned `f` call the function (3.21: the call was left out).
- **delta**: without TZ the date of a delta is in the time zone of the system (3.21: always EST, 5 hours west of Greenwich).
- **sld**: variables without a value that fill a segment to its last byte (two arrays of 32768 bytes) are spread over two segments; in 3.21 the program ended with a memory fault.

##### Known Limitations

- **cc**, **scc**: `t[n] = *p` with structures stops the compiler with "rbusy: register to be made busy not found on rslist" when `p` is a register variable; in rare cases `*q = *p++` does so too ([#760](https://github.com/OlliL/ZEUS-WEGA/issues/760)). Declare `p` without `register`.
- **cc**, **scc**: the compiler never ends when a structure has a union or enum member with the name of a structure declared behind it (`struct a { union { int q; } v; }; struct v { ... } v;`), as `v` in `<s.out.h>` ([#761](https://github.com/OlliL/ZEUS-WEGA/issues/761)).
  Give one of them another name.
- **delta**, **get**: when the names of the files come from the standard input (`-`), an empty line ends the list: the files behind it are left out without a message ([#621](https://github.com/OlliL/ZEUS-WEGA/issues/621)).
- (ZEUS only) **get**, **prs**: without TZ they reckon with summer time even when the kernel is set to have none ([#763](https://github.com/OlliL/ZEUS-WEGA/issues/763)). Set TZ.
- (ZEUS only) **lp_nf**: the title page has no large letters, the title stands in repeated lines, as with text_nf ([#762](https://github.com/OlliL/ZEUS-WEGA/issues/762)).

#### common/lib

##### New Features

- **libc** `setkey`, `encrypt`: `setkey` is back, and `encrypt` has a second argument again: 0 encrypts, any other value decrypts. A program written for the `encrypt` of 3.21, with one argument, must be changed.

##### Changed Behaviour

- **libscreen** `getkey`: the key `h` comes back as itself; cursor left is only the backspace key (3.21: `h` too). vls and vnews still move with `h`.

##### Fixed Bugs

- **libc** `malloc` (segmented): a block that just fills the memory fetched for it no longer damages the list of the blocks; in 3.21 the program could end with a memory fault at a later `malloc`. Non-segmented programs still have the fault ([#815](https://github.com/OlliL/ZEUS-WEGA/issues/815)).

#### common/uts

##### Fixed Bugs

- **kernel**: a segmented program with separate code and data (`sld -i`) can be started while it is already running: its data now goes into its own memory. In 3.21 the data of the second start was read while the memory management
  still had the segments of the program that started it.

### zeus: src/zeus, the sources only ZEUS has

#### zeus/uts

##### Changed Behaviour

- **kernel**, disk driver `md`: the drives are served in turn, one transfer at a time.

##### Fixed Bugs

- **kernel**, disk driver `md`: reading or writing on a drive that does not exist gives an error; in 3.21 it was reported as done ([#714](https://github.com/OlliL/ZEUS-WEGA/issues/714)).

##### Known Limitations

- **kernel**, disk driver `md`: when the numbers of the drives have a gap (0 and 2), or after the message "md: unexpected intrpt", a transfer can wait until the next one for the same drive comes ([#766](https://github.com/OlliL/ZEUS-WEGA/issues/766)).

### wega: src/wega, the sources only WEGA has

#### wega/man

##### Changed Behaviour

- **crypt**(3): describes `setkey` and the second argument of `encrypt` again.

## 3.21 (2026-12-29)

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
  counts in the next relative stop; vertical tabs (013) and other control codes in the text are no longer cut ([#563](https://github.com/OlliL/ZEUS-WEGA/issues/563), [#564](https://github.com/OlliL/ZEUS-WEGA/issues/564)). nroffv7 and troffv7 stay in WEGA.
- **prom** (new): sends an executable file to a PROM programmer, in the Tektronix format: part by part of the size of the PROM (`-l`), each after a question; `-b` splits it into low and high bytes, `-s` and
  `-o` choose segment and beginning, `-d` the device.
- **slink** (new): links modules to fixed addresses for downloading to other hardware (`-S ADDRESS FILE ...`); a gap in front of a module is filled.
- **str**: asks also for a copy by mail, the business name and the city; the report names the version of the system.
- **su**: `su -` also sets LOGNAME and SHELL in the environment.
- **/usr/lib/tabset** (four new files): the tab settings of the terminals beehive, diablo, teleray and xerox1720, for the entries of termcap that name them (`if=`).
- **SYS** (new): does system calls (open, creat, read, write, lseek, close) for a machine at the other end of the terminal line.
- **troff**: the troff of ZEUS 3.21, made from the same source as its nroff (that of WEGA 3.1 was the one of UNIX V7): the register `.F`, compacted macro packages (`-c`, `-k`, `.co`), right codes for the half point sizes
  ([#439](https://github.com/OlliL/ZEUS-WEGA/issues/439)). In WEGA the one of V7 is still there as troffv7, and the compacted form of mm is not delivered: `-cm` takes the normal one, as in WEGA 3.1.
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

- **File modes**: are those of ZEUS: every user can run `/etc/dumpdir` and read `/usr/lib/uucp/L-devices`; `/etc/mnttab`, `/bin`, `/lib`, `/usr/lib` and `/usr/bin` can be written by their owner only; the manual pages belong to
  the user `doc`.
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
- **df**: is faster: the free blocks and i-nodes come from the super block, only `-f` counts the free list; it no longer needs `/dev/kmem` ([#324](https://github.com/OlliL/ZEUS-WEGA/issues/324)).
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
- **uuxqt**: the commands another system may run stand in `/usr/lib/uucp/L-cmds` (WEGA 3.1: L-cmd; [#43](https://github.com/OlliL/ZEUS-WEGA/issues/43)); `Any` allows all; without the file none is allowed (WEGA 3.1: every one).
- **whodo**: shows the columns of `ps -af` (WEGA 3.1: `ps -a`).
- **whois**: gives up after 2 seconds when another user has the data base open.

##### Fixed Bugs

- **acctdusg**: the disk usage of a user with a login name of 8 characters is charged to his user id (WEGA 3.1: to 0).
- **accton**: an error gives one message, not a second one "accton error::" behind it ([#32](https://github.com/OlliL/ZEUS-WEGA/issues/32)).
- **adb**: `F` shows a double number right.
- **adduser**: an empty answer, or one of several words, no longer ends in a syntax error.
- **admin**, **get**, **prs**, **rmchg**: the messages about included and excluded deltas appear again ([#449](https://github.com/OlliL/ZEUS-WEGA/issues/449)).
- **as**: `CASE` statements nested too deeply give an error (WEGA 3.1: memory fault).
- **cas**: r0 as index or base register and rr0 as base or indirect register are refused, the processor cannot do this; a comment without an end gives an error (WEGA 3.1 ran for ever);
  an operator with operands of the wrong type no longer crashes the assembler behind its message ([#513](https://github.com/OlliL/ZEUS-WEGA/issues/513)); `^O` of a constant gives the constant ([#554](https://github.com/OlliL/ZEUS-WEGA/issues/554)); a long name of certain lengths
  took one entry too many in the symbol table.
- **codgen**, **scodgen**: two values were missing when the end of a function was generated ([#190](https://github.com/OlliL/ZEUS-WEGA/issues/190)); a test that could never be true is gone, without a visible effect ([#189](https://github.com/OlliL/ZEUS-WEGA/issues/189)).
- **cparse**, **scparse**: `typedef void NAME;` and `->` behind an array of structures are accepted; an octal constant too large for 16 bits is always a long; a structure that is used
  but never defined no longer gets members in the symbol table ([#178](https://github.com/OlliL/ZEUS-WEGA/issues/178)); `!` no longer looks at a second operand it does not have ([#153](https://github.com/OlliL/ZEUS-WEGA/issues/153)).
- **cpp**: the hexadecimal digits a to f in `#if` have the values 10 to 15 (WEGA 3.1: 0 to 5; [#67](https://github.com/OlliL/ZEUS-WEGA/issues/67)).
- **cu**: the number of characters it reports after `~%put` and after a diversion is right ([#398](https://github.com/OlliL/ZEUS-WEGA/issues/398)).
- **df**: notices when it gets no memory ([#353](https://github.com/OlliL/ZEUS-WEGA/issues/353)).
- **dqueuer**: its handling of the signals SEGV to PIPE takes effect ([#305](https://github.com/OlliL/ZEUS-WEGA/issues/305)).
- **ed**: no longer reads the beginning of a file once more for nothing ([#4](https://github.com/OlliL/ZEUS-WEGA/issues/4)).
- **ex**, **edit**, **vi**, **view**: clearing a line outside the screen no longer ends in "Internal error: vclreol".
- **fsck**: also checks and corrects the counts of free blocks and free i-nodes in the super block ([#285](https://github.com/OlliL/ZEUS-WEGA/issues/285)); recognizes a mounted file system reliably ([#284](https://github.com/OlliL/ZEUS-WEGA/issues/284)).
- **getfile**: the answer of the local system is stored where it belongs, after a refused file and at the end of a file ([#355](https://github.com/OlliL/ZEUS-WEGA/issues/355)).
- **gets**: an empty line gives the default from the argument (WEGA 3.1 never wrote it).
- **init**: a terminal type of up to eight characters fits into TERM.
- **killall**: ends all processes but the first two (swapper and init) and those of its own group, whatever they are called. The script of WEGA 3.1 mostly ended only cron,
  update and dqueuer, and with a signal as argument often nothing ([#326](https://github.com/OlliL/ZEUS-WEGA/issues/326)).
- **ld**: loading an archive member and dropping it again no longer damages the search for symbols with long names.
- **lp_nf**, **text_nf**: spaces at the end of a line are printed, and overstrikes stay on their line.
- **mkfs**: the count of free blocks no longer includes the block of the root directory ([#244](https://github.com/OlliL/ZEUS-WEGA/issues/244)).
- **more**, **page**: run without a terminal behind the standard error (WEGA 3.1: "Can't reopen stderr for reading").
- **nq**, **lpr**: each request gets a temporary file with a name of its own.
- **popt**, **spopt**: a shift by 8 in front of a jump is left as it is; a register that only a call through it uses counts as used; a name of more than 19 characters no longer
  overwrites the statistics of `-d` ([#78](https://github.com/OlliL/ZEUS-WEGA/issues/78)).
- **prs**: the keywords of two letters (`:Dt:`, `:DL:`, `:FL:` ...) are replaced by their values, so the default output is right as well ([#446](https://github.com/OlliL/ZEUS-WEGA/issues/446)).
- **ranlib**: long names are entered in the table of an archive ([#64](https://github.com/OlliL/ZEUS-WEGA/issues/64)).
- **rm** `-i` without a file: the question for a directory names it ([#65](https://github.com/OlliL/ZEUS-WEGA/issues/65), [#223](https://github.com/OlliL/ZEUS-WEGA/issues/223)).
- **rmchg**, **rmdel**, **cdc**: the owner of the file or of the directory may change the delta of another user (WEGA 3.1: only who owns both).
- **sld**: long symbol names are counted as in the object file; the list of archive members has 512 entries (WEGA 3.1: 256), and one too many is an error; a link that gives no segment at all no longer ends with a memory fault.
- **uucp**, **uux**, **uucico**: a copy into a directory no longer takes away the right to enter the directory ([#403](https://github.com/OlliL/ZEUS-WEGA/issues/403)).
- **uuname**: the usage message gives its right name (WEGA 3.1: uunames).
- **whois**: the message about a wrong field name shows the name ([#562](https://github.com/OlliL/ZEUS-WEGA/issues/562)).

##### Known Limitations

- **admin**: `-a` together with `-n` (a user named while the file is made) ends with a segmentation violation and makes no file ([#640](https://github.com/OlliL/ZEUS-WEGA/issues/640)). Make the file first, then `admin -aNAME s.FILE`.
- **admin**, **cdc**, **prs**, **rmchg**, **rmdel**: when the names of the files come from the standard input (`-`), an empty line ends the list: the files behind it are left out without a message ([#621](https://github.com/OlliL/ZEUS-WEGA/issues/621)).
- **cc**, **scc**: `-B` without `-a` always ends with "Bad option '-tO'" ([#596](https://github.com/OlliL/ZEUS-WEGA/issues/596)). With the passes named it works (`-Bdir/ -ap0` for cpp and cparse).
- **cc**, **scc**: a static `int`, `long` or pointer without a value, declared behind a static `char` (or an array of `char` with an odd number of elements), can overlap the variable in front of it: setting one changes the other ([#755](https://github.com/OlliL/ZEUS-WEGA/issues/755)). Declare the `char` variables last, or give them an even number of elements.
- **man** `-w`: the path is printed without the `/` behind the directory (`/usr/manman1/ls.1`; [#617](https://github.com/OlliL/ZEUS-WEGA/issues/617)).
- **nroff**, **troff**: `.nx` without a file name prints the current directory instead of the next file ([#678](https://github.com/OlliL/ZEUS-WEGA/issues/678)); `.nx` after five nested `.so` ends with a memory fault ([#679](https://github.com/OlliL/ZEUS-WEGA/issues/679)).
- **su** `-`: for a user whose shell has a path of 14 characters or more, the environment is damaged and the shell may not run ([#613](https://github.com/OlliL/ZEUS-WEGA/issues/613)).
- (ZEUS only) **troff** `-cm` never ends, and **mmt** calls it so; use `troff -mm` or `mmt -y` ([#682](https://github.com/OlliL/ZEUS-WEGA/issues/682)).
- **uucico**: after a file was received the line can stand still for minutes, above all when the two sides then change their roles ([#747](https://github.com/OlliL/ZEUS-WEGA/issues/747)).
- **uuxqt**: a job whose output is to go to `~/` on another system is refused, and with it all jobs that follow in the same run ([#627](https://github.com/OlliL/ZEUS-WEGA/issues/627)).

#### common/lib

##### New Features

- **include** `dial.h`, `sys/signal.h` (new): the declarations for `dial`; the signals, `SIGSEG` and `SIGTRM` are second names of two of them.
- **libacu** (new; `/usr/acu/acutype`, `/usr/acu/acucap`): the dialers `dial` can use; a program that calls `dial` is linked with `-lacu`.
- **libc** `calloc` (non-segmented): an element may have up to 65535 bytes (WEGA 3.1: 32767).
- **libc** `dial`, `undial` (new): open and close a line to another system, by a telephone number or a direct line from `L-devices`.
- **libc** `syscon` (new): tells what the machine has: memory, terminals, switches.
- **libc** `sys_errlist`: three more messages: "Deadlock imminent", "No such segment", "Profiling failed".
- **libc**, **include** `stdio.h`: a program can have 40 files open with stdio (WEGA 3.1: 20).
- **libdm** (new): for programs that run on a development module, see dm(3).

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
- **libc** `ulimit`: works; that of WEGA 3.1 called the wrong system calls ([#203](https://github.com/OlliL/ZEUS-WEGA/issues/203)). What it can do on WEGA: see wega/uts.
- **libcurses**: `printw` takes any number of arguments and prints them right ([#24](https://github.com/OlliL/ZEUS-WEGA/issues/24), [#25](https://github.com/OlliL/ZEUS-WEGA/issues/25)); `subwin` writes no messages of its own ([#26](https://github.com/OlliL/ZEUS-WEGA/issues/26)).
- **libPW** `repl`: replaces only the character given (WEGA 3.1 replaced others too; [#560](https://github.com/OlliL/ZEUS-WEGA/issues/560)).

##### Known Limitations

- (ZEUS only) **libc** `tzset` when TZ is not set: a zone east of Greenwich reads beside the table of the names and can crash the program ([#586](https://github.com/OlliL/ZEUS-WEGA/issues/586)); with a zone
  more than 9 hours west of Greenwich the local time is wrong by 65536 seconds ([#632](https://github.com/OlliL/ZEUS-WEGA/issues/632)).
- **libcurses**: `scanw` stores only the first item ([#602](https://github.com/OlliL/ZEUS-WEGA/issues/602)); a program with `mvscanw` cannot be linked ([#603](https://github.com/OlliL/ZEUS-WEGA/issues/603)); after `delch` the rest of the line may not be drawn ([#601](https://github.com/OlliL/ZEUS-WEGA/issues/601)).

#### common/etc

##### New Features

- **/etc/termcap.others** (new): descriptions of some 170 terminals, to be copied into `/etc/termcap` when needed.
- **/usr/adm/wtmp**, **/etc/utmp**, **/usr/lib/cronlog** (new, empty): from now on every login is recorded in `wtmp`, which `last` and the accounting read; it grows until somebody empties it. `who` and `users` no longer complain that `utmp` is missing.
- **/usr/pub/termlist**: names some twenty terminals more.

##### Changed Behaviour

- **/.cshrc**: the one of ZEUS 3.21, with WEGA's alias `ll`; the alias `gb` no longer prints the directory it goes to.
- **/etc/passwd**: there is a user `guest`, and neither `guest` nor `local` has a password (WEGA 3.1: `local` was locked); the home directory of `uucp` is `/usr/lib/uucp`, and its
  password is another one.
- (ZEUS only) The time zone is PST8PDT; `/etc/inittab` has `tty3`; there is a user zeus; the times in `crontab`, the holidays (of 1984), `L-devices` and the news item `zeus` are those of ZEUS.

#### common/uts

The kernel of WEGA is built from the sources of ZEUS 3.21 now; the devices of the P8000 (src/wega/uts) are as before.

##### New Features

- **kernel**: a process can have 40 files open (WEGA 3.1: 20).
- **kernel**: the system calls 65 and 66, `sread` and `swrite`: two processes copy from one file to another in turns, for fast copies to a tape.
- **kernel**: the computing time is shared between the process groups, which means between the terminals: a user who starts many programs no longer takes the time of the others. `nice` works mostly among the
  programs of one terminal.
- **kernel**: 100 timers of drivers can run at the same time (WEGA 3.1: 20).
- **kernel debugger**: `m p` and `m s` read and write an I/O address and a special I/O address.
- **kernel**: the system call 64, `ulimit`: a program can ask for its limit of the file size, set it (the kernel keeps the value, it does not refuse a longer file), and ask for the highest break. WEGA 3.1 had no such call.
- **kernel**: the system call 67, `syscon` of libc: gives the size of the kernel, the memory for programs and the number of terminals. Bit 0 of the field `c_spare1` says that the clock module is there, bit 1 the
  card of the second CPU. The fields for switches of the CPU board, FPP, cache and ECC memory are 0 (not on the P8000).

##### Changed Behaviour

- **kernel**: when a panic stops the system, the texts are those of ZEUS: "Kernel segmentation violation" (WEGA 3.1: "Kernel seg. violation"), "EPU instruction" ("EPU inst."), "Privileged instruction" ("Privileged
  inst."), "Kernel system call" ("Kernel syscall"), "Nonvectored interrupt" ("NVI"), "Unexpected interrupt" ("Unexpected VI"). The WEGA-Systemhandbuch, 6.2, names the old ones.
- **kernel**: the NMI key also tells whether a program or the kernel was interrupted.
- **kernel**: the line with the system name at the start has no space behind `System:`.
- **kernel**: a segmented program with code in a segment above 63 is not started: error 38 (WEGA 3.1 started it).
- **kernel**: the floating point registers of a new program hold 0 (WEGA 3.1: 1.0).
- **kernel**: when memory is short, the program is swapped out whose place gives the largest free block.
- **kernel**: the data of a process and of an open file have more fields. A program of your own that reads them from the memory of the kernel must be compiled again; ps, pstat, killall and adb are.
- **kernel**: a driver of your own gets the minor number of the device in its read and write routines (WEGA 3.1: major and minor number), and must be compiled again.

##### Fixed Bugs

- **kernel**: the accounting (`acctcom`) shows how long a command ran; in WEGA 3.1 it was always less than one second ([#727](https://github.com/OlliL/ZEUS-WEGA/issues/727)).
- **kernel**: idle time and the time of the kernel are no longer exchanged in the figures of `timex` ("cpu idle", "cpu sys") ([#739](https://github.com/OlliL/ZEUS-WEGA/issues/739)).
- **kernel**: a segmented program with several data segments gets all the memory it needs ([#730](https://github.com/OlliL/ZEUS-WEGA/issues/730)).
- **kernel**: a signal can no longer stop the system with "proc on q" ([#729](https://github.com/OlliL/ZEUS-WEGA/issues/729)).
- **kernel**: a full table of timers stops the system with a message; WEGA 3.1 could write behind it ([#738](https://github.com/OlliL/ZEUS-WEGA/issues/738)).
- **kernel**: a program whose stack grows by an access through a data segment goes on at the right place ([#737](https://github.com/OlliL/ZEUS-WEGA/issues/737)).
- **kernel**: in a program of the old format with 64 segments, the last one is no longer taken for the stack.
- **kernel debugger**: `m m` writes the word as it was typed; WEGA 3.1 wrote its high byte twice ([#732](https://github.com/OlliL/ZEUS-WEGA/issues/732)).

##### Known Limitations

- **include** `sys/param.h`, `sys/user.h`: a program that includes them without `sys/state.h` can stop the C compiler with "state undefined" ([#754](https://github.com/OlliL/ZEUS-WEGA/issues/754)); with `#include <sys/state.h>` in front of `sys/user.h` it compiles.

### zeus: src/zeus, the sources only ZEUS has

All programs here are new. tar, dump, restor and sysgen of WEGA are programs of their own and stay in WEGA as they were in 3.1.

#### zeus/cmd

##### New Features

- **crash** (new): looks at the tables of the running system or of a crash dump (`crash dump namelist`): processes, open files, i-nodes, buffers, terminals, mounted file systems, record locks, the stack and
  the registers of a process, any address in many formats. `?` lists the commands.
- **dump** (new): saves file systems to tape (`/dev/dumpdev`, else `/dev/rct0`; reels of 1/2 inch and cartridges are told apart). Keys: `b` blocks of a record (20), `n` and `h` a name and a comment
  for the label of the tape, `a` ends when one tape is not enough, `w` waits until the tape is rewound. At the end of a tape it goes on with the next one or with another device.
- **dumpdir** (new): only says that `/etc/restor -l` does its work.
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
- **restor** (new): reads the tapes of dump. Keys: `l` lists the names of the files of a dump (with `v` like `ls -l`), `w` asks before each file, `d` takes one of several dumps of a tape. `x` makes the files
  under their names, with the directories, owners and modes; `t` prints the label too.
- **tar** (new): archives on streamer and cartridge tapes (`/dev/tardev`, else `/dev/rct0`; blocks of 8 are the default). With `x`, a new name for the file can stand behind the `y` that answers `w`, and
  `q` stops when the named files are found; names that are not in the archive are reported, with exit status 8.
- **samkfs**, **sarestor**, **sawbz** (new, on the installation tape only): the programs that set up an empty disk of a System 8000 from the tape, without a running system: sawbz writes the layout of the
  disk to its block 0, samkfs makes the file systems, sarestor fills the root and `/usr` from the tape.
- **sysgen** (new): asks for the drives, tapes, printers and ICP protocols and for own drivers, then links the kernel;
  `-d TYPE` (11, 11P, 21, 21P, 22, 31, 31P, 32) takes the usual set without a question, `-f NAME` names the kernel.
- **voldump** (new, `/usr/pub`): script that saves the file systems `/z` and `/usr`, or one that is named, to tape with `volcopy`.
- **volcopy** (new): copies a file system between disk and tape, with labels: name of the file system, name of the volume, number of the reel are checked against those of the source and the target, and
  each copy is recorded in `/etc/log/filesave.log`. `-feet`, `-bpi`, `-reel`, `-buf`, `-a` as in the manual; `-l` makes the label of a new tape without a question. Streaming tapes (`/dev/f...`) are written by two processes.
- **wbz** (new, `/etc`): asks for the layout of a disk drive and writes it to its block 0: where root, swap, pipes and the bootstrapper lie, and the virtual disks with offset, size and name.

#### zeus/uts

##### New Features

- **boot** (`/usr/boot`, `/usr/stand/boot`): the boot program of ZEUS 3.21. An empty line starts `zeus` from the disk that the switches of the CPU board name (SMD, MD or ZD) and that its block 0 (`wbz`)
  describes; it loads the microcode of a floating point board (`fpp.u.code`) and tries the board. `NAME|FILE` names the program and another microcode. It reads from cartridge and magnetic tapes too (`ct`, `mt`).

### wega: src/wega, the sources only WEGA has

#### wega/cmd

##### Fixed Bugs

- **sa.mkfs**: the count of free blocks of a new file system is right ([#757](https://github.com/OlliL/ZEUS-WEGA/issues/757)): the first start after an installation no longer stops with "BOOT WEGA (NO SYNC!)" and need not be repeated.

#### wega/man

##### New Features

- German manual pages for the programs that are new in WEGA (clear, last, leave, learn, which, uustat, uuto, the games in section 6, ff, killall ...) and for some that never had one
  (echo, time, greek, dial, checklist, hier ...); `whatis` and `apropos` find them. 300 and 450 are shown with `man '~300'` and `man '~450'`.

##### Changed Behaviour

- The German pages of the programs that changed (uucp, cc, ed, cpio, df, xq, crypt(3) ...) describe them as they are now.

#### wega/uts

##### New Features

- **kernel**: tells the programs that the zone has summer time (`DSTFLAG` 1), so the time is right in summer also when TZ is not set; WEGA 3.1 needed TZ=MEZ-1MES for it.

##### Changed Behaviour

- **kernel**: names itself Release 3.21, Version SYS III at the start and in `uname` (WEGA 3.1: Release 3.2, Version 3.1 4/5).

## WEGA 3.1 (2026-12-22)

WEGA 3.1 restored byte-identically from the sources (tag `v3.1-wega`).
