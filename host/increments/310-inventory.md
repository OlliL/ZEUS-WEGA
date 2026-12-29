# 310: the inventory of the open issues

The issues of github.com/OlliL/ZEUS-WEGA open on 2026-12-28 (667), sorted from their text; the weight is an estimate, not a measurement, and is corrected when the issue is worked on. The state is on GitHub, not here. Made once; the plan is `310-issues.md`.

| Step | data | crash | wrong | message | dead code | all |
|---|---|---|---|---|---|---|
| 2a what makes code | 0 | 68 | 37 | 18 | 22 | 145 |
| 2b the other tools | 1 | 18 | 12 | 3 | 3 | 37 |
| 3 the libraries | 1 | 15 | 28 | 6 | 0 | 50 |
| 4 the kernels, boot | 1 | 8 | 10 | 6 | 0 | 25 |
| 5 commands that can lose data (file systems, tapes, SCCS, passwd) | 41 | 24 | 22 | 21 | 2 | 110 |
| 6a shell, make, everyday commands | 0 | 27 | 31 | 28 | 3 | 89 |
| 6b documents | 0 | 14 | 4 | 3 | 1 | 22 |
| 6c uucp, cu, mail, terminals | 1 | 10 | 20 | 12 | 0 | 43 |
| 6d spooler | 1 | 8 | 2 | 11 | 0 | 22 |
| 6e programming tools | 1 | 4 | 10 | 12 | 0 | 27 |
| 6f administration | 1 | 14 | 13 | 16 | 0 | 44 |
| 6g games, learn | 0 | 7 | 3 | 3 | 0 | 13 |
| 6h the rest | 0 | 0 | 1 | 4 | 0 | 5 |

## 2a what makes code

- **crash, endless loop, foreign memory**: cas #53 #58 #59 #60 #61 #62 #63 #496; cc #75 #590 #597 #598 #744; codgen #118 #121 #122 #136 #137 #140 #144 #146 #148 #149 #188 #503 #504 #583 #760; cparse #155 #502 #572 #584 #593 #594 #595 #705 #755; cpp #515 #578; gopt #57 #340 #342 #347 #349 #505 #506 #514 #581 #707; ld #108 #151 #784; popt #71 #76 #160 #166 #167 #168 #169 #175 #176 #177; sld #91 #152 #508 #579 #580; spopt #120
- **wrong result**: cas #52 #198 #200 #498 #600; cc #74 #555 #556 #596; codgen #134 #135 #139 #147; cparse #156 #184 #186 #706 #754 #761; cpp #67 #68; ld #107; popt #165 #668; scodgen #119 #158 #557; sld #81 #83 #84 #85 #86 #87 #92 #93 #94 #95
- **message, exit status, tidiness**: cc #69; codgen #582 #589; cparse #181 #182; gopt #348 #350; ld #79 #80 #102 #103 #106 #109; sld #82 #88 #99 #100 #499
- **dead code (goes out of the source)**: cas #197 #201; codgen #116 #125 #126 #127 #129 #131 #133 #141 #145; cparse #185; gopt #343; popt #77 #161 #162 #163 #164; sld #89 #96 #97 #98

## 2b the other tools

- **data lost or damaged**: strip #70
- **crash, endless loop, foreign memory**: as #460; gld #110 #112 #114; lex #577; lint1 #573; plz #456; plzcg #464 #465 #466; plzcg2 #468 #472; plzsys #462 #463 #469 #507; size #66; yacc #569
- **wrong result**: gld #12 #111 #113; nm #226 #228; plzcg #471; plzsys #461; strip #73 #390; uimage #388 #455 #568
- **message, exit status, tidiness**: lint2 #745; nm #227; plzsys #467
- **dead code (goes out of the source)**: as #458; plzcg #470; uimage #576

## 3 the libraries

- **data lost or damaged**: libc #771
- **crash, endless loop, foreign memory**: libPW #47 #48 #50 #779; libc #588 #769 #774; libcisam #18 #19; libcurses #602; libdm #606 #607; libmp #46 #777; libtermlib #27
- **wrong result**: libPW #49 #778 #780; libacu #604; libc #170 #174 #204 #240 #473 #586 #587 #632 #770 #772 #773; libcisam #20; libcurses #601 #603 #781; libdm #605 #608 #783; libm #51; libp #782; libscreen #21; libtermlib #45; slibc #474 #475
- **message, exit status, tidiness**: libc #731 #775; libp #457; libscreen #22 #23; slibc #776

## 4 the kernels, boot

- **data lost or damaged**: other #766
- **crash, endless loop, foreign memory**: boot #721; kernel #492 #728 #753; other #709 #712 #716 #717
- **wrong result**: kernel #56 #194 #734 #735; other #710 #715 #718; sprofil #476; wega #192 #193
- **message, exit status, tidiness**: kernel #733 #741; other #637 #711 #713 #714

## 5 commands that can lose data (file systems, tapes, SCCS, passwd)

- **data lost or damaged**: 8-bit #247; admin #622; chkin #387; cpio #217; delta #447 #452; doscopy #172 #173 #249 #253 #257 #258 #259; doscp #385 #386; dump #275 #650; frec #663 #664 #665 #666; fsdb #283; other #736 #740 #742 #765; passwd #483; restor #337 #653; rmdir #225; runacct #724; sort #495; tar #233 #642 #645 #646; volcopy #658 #659 #660 #661 #746
- **crash, endless loop, foreign memory**: checkcw #373; chkout #316; chkwhat #315; cpio #218 #221; dump #649; dumpdir #276; ff #654 #655; frec #667; fsck #511; grpck #454; icheck #288; mkfs #282; ncheck #279; passwd #482; pburn #238; prom #701; prs #448 #619; restor #651; setmnt #277; tar #644; wbz #698
- **wrong result**: 8-bit #248; admin #640; chkdiff #308; chkin #321; chkout #191; cpio #219 #220; doscopy #250 #251 #252 #255 #260; dump #648; format #246; fsdb #611; labelit #278; pburn #245; restor #336; rm #222; tar #241 #242 #643
- **message, exit status, tidiness**: SCCS #449 #450; df #616; doscopy #254 #256 #261; ff #656 #657; fsck #487; gpasswd #358; mkdir #270; mount #280; mv #231; mvdir #338; passwd #356; quot #416; restor #652; tar #232; volcopy #662; voldump #695 #726
- **dead code (goes out of the source)**: fsck #286; prom #751

## 6a shell, make, everyday commands

- **crash, endless loop, foreign memory**: at #417; banner #367; bcmp #313; csh #9 #623; cut #359; daytime #407; dc #10 #205 #206 #207; diff3prog #29; find #382; getopt #363; gets #614; head #411; last #634; login #6; make #518 #571; pr #216; sdiff #379; sed #516; sh #17; su #613; sum #214; tabs #370
- **wrong result**: awk #517; basename #330; bd #314; clist #2; cmp #269; code #365; csplit #389; date #354; dc #208 #209 #210 #211 #213; expr #375; file #229 #230; find #329 #381; getty #615; hyphen #369; leave #635; ls #5; make #319 #519; more #13 #14; nl #479; sdiff #380; sh #768; strings #414; xargs #362
- **message, exit status, tidiness**: atrun #38; bcheck #426; cal #364; checkeq #444; csplit #376; datem #289; diff3 #332; diffh #30; dirname #331; expand #453; expr #374; find #271; getty #281; head #599; look #413; make #317 #318; od #392; paste #360; reset #371; split #368; str #427; sum #215; uname #273; users #406; wc #366; what #445; whoami #410
- **dead code (goes out of the source)**: dc #212; sh #749; str #750

## 6b documents

- **crash, endless loop, foreign memory**: cw #509; deroff #477 #478; getNAME #408; man #618; nroff #500 #521 #574 #575; nroffv7 #437 #752; tbl #512; troff #678 #679
- **wrong result**: man.dbmgr #323; mm #683; nroff #708; troffv7 #438
- **message, exit status, tidiness**: makewhatis #312; man #617; mmchek #423
- **dead code (goes out of the source)**: cw #480

## 6c uucp, cu, mail, terminals

- **data lost or damaged**: uuclean #31
- **crash, endless loop, foreign memory**: ct #620; cu #397; news #442; putud #236; uucp #42 #625; uustat #628; uuxqt #40; vls #430; vnews #429
- **wrong result**: SYS #699; ct #400; cu #394 #396; getud #235; mail #484; putfile #357; putud #237; remote #401; talk #409; uuclean #377; uuclear #311; uucp #722; uusend #378; uusetty #490; uux #41; uuxqt #626 #627; vnews #566; write #274
- **message, exit status, tidiness**: LOAD #433; SEND #434; cu #395 #398; getud #234; remote #402; script #415; uucico #630 #747; uusetty #39; uustat #629; uuto #631

## 6d spooler

- **data lost or damaged**: dqueuer #641
- **crash, endless loop, foreign memory**: dqueuer #299 #303; lp #34 #35; text #36 #37; upost #28; xq #624
- **wrong result**: dqueuer #298; nq #743
- **message, exit status, tidiness**: dqueuer #300 #301 #302 #304 #306 #307 #493 #494; lp_nf #762; nq #431; xq #432

## 6e programming tools

- **data lost or damaged**: objsu #421
- **crash, endless loop, foreign memory**: adb #11; fse #266; lex #570; zmenu #425
- **wrong result**: adb #1 #520; cxref #333; error #404; fse #262 #263 #264 #265 #267; zmprint #428
- **message, exit status, tidiness**: cref #443; ctags #436; dfilter #418; error #384; flow #424; fsc #16; fse #268; lex #412; objdu #419; objhdr #420; sprof #422; xstr #372

## 6f administration

- **data lost or damaged**: monacct #723
- **crash, endless loop, foreign memory**: adduser #327; crash #669 #670 #675 #677; ex2.13preserve #485; killall #647; mkmt #694; ps #7; reserv #696; slink #702; upkeep #291 #294; vhm #703
- **wrong result**: acctcom #405; acctdusg #693; acctmerg #44; icpload #719; init #488 #489; ps #8; pstat #15; reserv #697; timex #393 (first of step 6); upkeep #292 #297; verify #239
- **message, exit status, tidiness**: crash #671 #672 #673 #674 #676; down #309; ex2.13recover #486; isrio #700; kdb #287; rmuser #325; shut #290; sysgen #720; upkeep #293 #295 #296; wtmpfix #33

## 6g games, learn

- **crash, endless loop, foreign memory**: arithmetic #686 #748; backgammon #688; hangman #689; learn #680; quiz #690; wump #685
- **wrong result**: adventure #704; backgammon #687; learn #691
- **message, exit status, tidiness**: learn #681 #692 #725

## 6h the rest

- **wrong result**: m4 #391
- **message, exit status, tidiness**: other #638 #639 #764; whois #435

## Stays as it is (proposed; label `needs-decision`, decided in step 7)

Nothing to mend, a note about the originals: #55 (an old sentence of the manual of cas), #72, #90, #104, #115, #128, #130, #132, #138, #142, #143, #157, #159, #180, #183, #199, #202, #339, #344, #346, #352 (the limit of gopt), #196 (the two bytes of u.o).

Behaviour that is meant, or that of the program it comes from:

- #224 rm without a terminal does not ask; #243 ar keeps uid and gid in one byte (the format of the archive); #272 `echo -nx`; #310 halt ends with a signal to init; #320 make: a target that is a file and has nothing behind its colon is done;
  #334 sccsdiff begins with `#!sh`; #361 tty does not check its arguments; #399 ls and the i-node number 65535; #481 `prof -v` is for the plot, which is not built; #491 newgrp asks for the password of a group as V7 does.

Open until it is run on a Mac: #585 (`make -C host release`).

Not for 3.3 but for ZEUS 4.0 (label `version:4.0`, owner 2026-12-28), left alone here: #834 (kernel: names that agree in their first 8 characters, mended in the branch `zeus40`), #758 (adb and the larger user structure of the network kernel), #759 (the search in the list of free buffers).

