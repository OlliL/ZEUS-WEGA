#!/bin/sh
# checkall.sh -b: the build check; CHECK_FULL='REASON' checkall.sh: with all corpora (one check for everything that is byte-identical).
# Which one when: host/HOWTO_reconstruct.md, chapter 8 (CHECK). Without -b and without a reason nothing runs (exit status 2).
#
# Works on copies of the files known to git (also changed and new ones, not the built ones) below CHECK_TMP, so that it
# proves the repository alone is enough and leaves the working tree alone:
#   1. make in src: the old compilers, the libraries, the old compilers again, cmd/, uts/; by the tools of the repository alone (selfbuild.sh, as
#      make release: the C99 tools of host/ as those of the system 3.21, the old compilers of old/ under the emulator; increment 265). The roots of
#      WEGA 3.1 and ZEUS 3.21 are only compared with, no tool and no library of a build comes from them;
#   2. make install PREFIX=CHECK_TMP/install: the WEGA build (not compared byte by byte since increment 210); every file
#      host/COVERAGE.md has as exact or partial must be there
#      (host/tools/covcheck.py; a file not listed yet is no error); then cas compiled by vc (sccvc of OLDROOT) against /bin/cas;
#      the ZEUS build (make install VARIANT=zeus) against the root of ZEUS 3.21 with its update (ZEUS_ROOT, host/tools/zeuscmp.py): every file
#      byte-identical or in host/OPEN_ZEUS (kept by hand; one in it that is identical now fails);
#   3. the corpora of compare/CORPORA (host/tools/corpus.sh, side by side; host/recon/corpusrun.py: the prepared inputs and the
#      results are kept in the store .corpus of the working tree, by keys of their contents), every candidate: the WEGA program
#      built by make shipped (the shipped cc, scc and libc; the byte-identical builds are proven by 2) and the host build;
# When 1 or 2 fails the run ends there, without 3.
# -b: only 1 and 2. Prints one line per check, the logs stay in CHECK_TMP; exit status 0 when all pass.
# A program joins by its install target (src/common/cmd/Makefile).
#
# Variants (increment 105): CHECK_PATCH=FILE checks the files git knows plus that patch (git diff of the repository, applied
# with patch -p1), CHECK_PATCH=REF the tree of a git commit (e.g. from "git stash create": the working tree with its changes,
# without new files). The tree is copied once at the start (snapshot) and every part uses that copy; the working tree is not
# read again, so it may change while the run goes on. CHECK_NAME=NAME runs in /tmp/wega_check.NAME; runs with different names
# can run at the same time (each has its own copies, OLDROOT, guest /tmp (Z8K_TMPDIR) and logs; the corpus cache is shared,
# its keys are by content). A second run in a directory that a living run uses stops with exit status 2.
#
# Environment: WEGA (the WEGA 3.1 tree), CHECK_TMP (default /tmp/wega_check, or /tmp/wega_check.NAME, a local disk),
# CHECK_ZEUS=3.21 (-b only: the ZEUS build against ZEUS 3.21 without the update, ZEUS321_ROOT, and no file may differ, host/OPEN_ZEUS is not read: the
# proof of increment 282, before the sources take the update),
# CHECK_NAME, CHECK_PATCH, MAKEJOBS (default -j<cores>), CHECK_CORPORA (how many corpora run at a time, default half the cores), CHECK_JOBS (jobs of each corpus: 2 up to 8 cores, else 4), CORPUS_NOCACHE=1 (the corpora ignore the store: make checkall-nocache),
# CORPUS_DB (the store of the corpora, default .corpus; on a case-sensitive file system), CHECK_KEEP=1 (keep CHECK_TMP after a run that passed; it is removed then, and kept after a failure or with -b).

HERE=`cd \`dirname $0\` && pwd`
REPO=`cd $HERE/../.. && pwd`
. $REPO/host/tools/paths.sh
# the full run is the exception (owner 2026-12-24): it needs its reason
if [ "$1" != -b ] && [ -z "$CHECK_FULL" ]; then
	echo "checkall: nothing run. checkall.sh -b, or CHECK_FULL='REASON' checkall.sh for all corpora: host/HOWTO_reconstruct.md, chapter 8 (CHECK)" >&2
	exit 2
fi
ZOPEN=host/OPEN_ZEUS
case "$CHECK_ZEUS" in
'') ;;
3.21)
	[ "$1" = -b ] || { echo "checkall: CHECK_ZEUS=3.21 is for -b only: the corpora compare with the update" >&2; exit 2; }
	ZEUS_ROOT=$ZEUS321_ROOT
	ZOPEN= ;;
*)	echo "checkall: CHECK_ZEUS=$CHECK_ZEUS: only 3.21" >&2; exit 2 ;;
esac
WEGA=${WEGA:-$WEGA_ROOT}
WEGA=`cd $WEGA && pwd`
# the umask of the owner's shell: z8k-emu tests/openflags.out expects a created file with mode 664
umask 002
# hosts without GNU timeout (macOS): a stand-in
. $REPO/host/tools/hostenv.sh
# the store of the corpora (CORPUS_DB) holds files whose names differ only in case (Makefile, makefile): on a case-insensitive
# file system (the default of macOS) they clash, a corpus then fails; make the store on a case-sensitive volume (an APFS image)
# macOS: without CORPUS_DB and CHECK_TMP the work volumes are made and mounted by host/tools/macvol.sh (the store on the persistent
# one, CHECK_TMP on a scratch volume of the run, which is detached and deleted after a run that passed)
if [ "`uname -s`" = Darwin ] && { [ -z "$CORPUS_DB" ] || [ -z "$CHECK_TMP" ]; }; then
	VOL=`sh $HERE/macvol.sh` || { echo "checkall: cannot prepare the work volume" >&2; exit 2; }
	[ -z "$CORPUS_DB" ] && CORPUS_DB=$VOL/corpusdb
	if [ -z "$CHECK_TMP" ]; then
		# the work directory gets a volume of its own, thrown away after a run that passed (rm -rf of it takes 10 minutes)
		SCRATCH=${CHECK_NAME:-default}
		SVOL=`sh $HERE/macvol.sh scratch $SCRATCH` || { echo "checkall: cannot prepare the scratch volume" >&2; exit 2; }
		CHECK_TMP=$SVOL/c	# short: the guest cc breaks on long paths (local ascii table overflow)
	fi
fi
STORE=${CORPUS_DB:-$REPO/.corpus}
mkdir -p $STORE
: > $STORE/.case_A
if [ -e $STORE/.case_a ]; then
	rm -f $STORE/.case_A
	echo "checkall: the store $STORE is on a case-insensitive file system: set CORPUS_DB to a directory of a case-sensitive one" >&2
	exit 2
fi
rm -f $STORE/.case_A
if [ -n "$CHECK_TMP" ]; then T=$CHECK_TMP
elif [ -n "$CHECK_NAME" ]; then T=$WORK/wega_check.$CHECK_NAME
else T=$WORK/wega_check; fi
PATCH=$CHECK_PATCH
case "$PATCH" in ''|/*) ;; *) [ -f "$PATCH" ] && PATCH=`pwd`/$PATCH ;; esac
EMU=$REPO/host/z8k-emu/z8k-emu
OLD=$T/oldroot
FAIL=0
BUILDONLY=0
[ "$1" = -b ] && BUILDONLY=1
# the parallel make: MAKEARGS reaches the directories that can build in parallel (src/Makefile); MAKEJOBS=-j1 for a serial run
NPROC=`nproc 2>/dev/null || sysctl -n hw.ncpu`
# load average: /proc/loadavg on Linux, uptime elsewhere (macOS)
loadavg() { if [ -r /proc/loadavg ]; then cut -d' ' -f1-3 /proc/loadavg; else LC_ALL=C uptime | sed 's/.*load averages*: *//'; fi; }
# the directories below the current one as "mode path" (find -printf is GNU only)
dirmodes() { if find . -maxdepth 0 -printf '' 2>/dev/null; then find . "$@" -printf '%m %P\n'; else find . "$@" -exec stat -f '%Lp %N' {} + | sed 's| \./| |'; fi; }
J=${MAKEJOBS:--j$NPROC}

# the time of every step, in $T/timing.log: seconds of the step, seconds since the start, the step (a table at the end)
now() { date +%s.%N; }
START=`now`
LAST=$START
stamp() {
	n=`now`
	awk -v a="$LAST" -v b="$n" -v s="$START" -v l="$1" 'BEGIN { printf "%8.1f %8.1f  %s\n", b - a, b - s, l }' >> $T/timing.log
	LAST=$n
}


# the snapshot, made once: the files known to git (or the tree of the git commit CHECK_PATCH), the patch CHECK_PATCH applied
snapshot() {
	rm -rf $T/snap
	mkdir -p $T/snap/WEGA
	if [ -n "$PATCH" ] && [ ! -f "$PATCH" ]; then
		(cd $REPO && git archive "$PATCH" -- src old host compare) | (cd $T/snap/WEGA && tar xf -) || return 1
	else
		(cd $REPO && git ls-files -co --exclude-standard -- src old host compare | tar cf - -T - 2>/dev/null) | (cd $T/snap/WEGA && tar xf -)
		if [ -n "$PATCH" ]; then
			patch -p1 -s -d $T/snap --batch < "$PATCH" > $T/patch.log 2>&1 || return 1
		fi
	fi
	# the list of the files of the snapshot: the corpora take their sources from it (host/recon/corpusc.py, tree_files), not
	# from what the builds add (cpy.c of cpp.y, ...)
	(cd $T/snap/WEGA && find src old host compare -type f | sort) > $T/snap/WEGA/.files
}

# a copy of the snapshot in DIR/WEGA; the emulator is not rebuilt here
copytree() {
	rm -rf $1
	mkdir -p $1
	cp -a $T/snap/WEGA $1/WEGA
	mkdir -p $1/WEGA/host/z8k-emu
	cp $EMU $1/WEGA/host/z8k-emu/z8k-emu
}

result() {
	if [ "$2" = ok ]; then
		printf '%-28s %s\n' "$1" "$3"
	else
		printf '%-28s FAIL %s\n' "$1" "$3"
		FAIL=1
	fi
}

finish() {
	stamp 'end'
	echo
	echo "time of the steps ($T/timing.log; seconds of the step, seconds since the start):"
	cat $T/timing.log
	if [ -s $T/timing_corpus.log ]; then
		echo
		echo "time of the corpora (wall; CPU seconds of the phases over all cases: prepare, original, wega, host, rest; cases):"
		cat $T/timing_corpus.log
	fi
	if [ -s $T/tmplog.log ]; then
		# temporary files of parallel guest processes (host/tools/tmpclash.py): the first clashes and the totals
		python3 $REPO/host/tools/tmpclash.py $T/tmplog.log > $T/tmpclash.txt 2>&1
		echo
		grep -m 5 '^clash\|^same' $T/tmpclash.txt
		tail -1 $T/tmpclash.txt
	fi
	rm -f $LOCK
	# a run that passed has used every entry of the store that is still made: the rest goes (host/tools/corpus_prune.py;
	# not without the store, CORPUS_NOCACHE: it uses none; not while another run's corpusrun.py runs)
	if [ $FAIL = 0 ] && [ $BUILDONLY = 0 ] && [ -z "$CORPUS_NOCACHE" ] && [ -f $T/store.stamp ]; then
		python3 $REPO/host/tools/corpus_prune.py $T/store.stamp --store $STORE
	fi
	# a run that passed leaves nothing behind (not with -b: coverage.py reads its install tree; not with CHECK_KEEP=1);
	# a run that failed keeps CHECK_TMP for the logs
	if [ $FAIL = 0 ] && [ $BUILDONLY = 0 ] && [ -z "$CHECK_KEEP" ]; then
		if [ -n "$SCRATCH" ]; then
			# no fallback to rm -rf: a volume that cannot be detached has to be looked at
			cd / && sh $HERE/macvol.sh drop $SCRATCH || { echo "checkall: the scratch volume $T could not be detached and deleted: clean it up by hand (hdiutil detach -force, rm ~/.cache/wega/scratch.$SCRATCH.sparseimage)" >&2; FAIL=1; DROPFAIL=1; }
		else rm -rf $T; fi
	fi
	[ -n "$DROPFAIL" ] && { echo "FAILED (scratch volume not removed, see above)"; exit 1; }
	[ $FAIL = 0 ] && echo ALL OK || echo "FAILED (the logs are in $T)"
	exit $FAIL
}

mkdir -p $T
# one run per directory: the lock holds the pid of the run
LOCK=$T.lock
if [ -f $LOCK ] && kill -0 `cat $LOCK` 2>/dev/null; then
	echo "checkall: $T is used by the run with pid `cat $LOCK`; give another CHECK_NAME" >&2
	exit 2
fi
echo $$ > $LOCK
trap 'rm -f $LOCK' INT TERM
echo "checkall ${CHECK_NAME:-(no name)} in $T${PATCH:+, variant $PATCH}"
# the guest /tmp of every emulator of this run (not the /tmp of the WEGA tree, which parallel runs would share)
rm -rf $T/guesttmp
mkdir -p $T/guesttmp
Z8K_TMPDIR=$T/guesttmp
export Z8K_TMPDIR
# every z8k-emu of this run logs its pids and its files below the guest /tmp (sys.c tmplog), for tmpclash.py in finish
rm -f $T/tmplog.log $T/tmpclash.txt
Z8K_TMPLOG=$T/tmplog.log
export Z8K_TMPLOG
rm -f $T/timing.log $T/timing_corpus.log
echo "machine: $NPROC cores, load `loadavg`, MAKEARGS=$J" >> $T/timing.log

# 1. everything from the sources
if snapshot; then :; else
	result 'snapshot' fail "the variant $PATCH does not apply, see $T/patch.log"
	finish
fi
# the emulator, copied once too: a rebuild in the working tree during the run does not reach it
cp $EMU $T/z8k-emu && EMU=$T/z8k-emu
copytree $T/tree
stamp '1 copy of the files of git (tree)'
rm -rf $OLD $T/bin
B=$T/tree/WEGA
if sh $HERE/selfbuild.sh tools $T $B $EMU > $T/tools.log 2>&1; then :; else
	result 'tools' fail "the tools and the root of the build, see $T/tools.log"
	finish
fi
result 'tools' ok 'the C99 tools and the root of the build, from the sources alone'
stamp '1 selfbuild.sh tools'
build() { sh $HERE/selfbuild.sh run $T "$@"; }	# a command with the tools of the build
touch $T/tree.stamp	# tree.stamp: nothing of the build and of the corpora may write into the original tree (see the end of the corpora)
# make all = stage1 lib stage2 cmds uts, one after the other so that every part is timed
: > $T/make.log
for g in stage1 lib stage2 cmds uts; do
	if if [ $g = lib ]; then sh $HERE/selfbuild.sh lib $T $B
	   else build make -C $B/src $g OLDROOT=$OLD MAKEARGS="$J"; fi >> $T/make.log 2>&1; then
		stamp "1 make $g in src"
	else
		stamp "1 make $g in src (failed)"
		result 'make in src' fail "make $g, see $T/make.log"
		finish
	fi
done
result 'make in src' ok 'stage1 lib stage2 cmds uts'

# 2. the bytes: make install into an empty root, every file there against the file of the same name in WEGA
I=$T/install
rm -rf $I
mkdir $I	# empty: every install rule makes its directories (mkdirs.sh)
if build make -C $B/src install PREFIX=$I MAKEARGS="$J" > $T/install.log 2>&1; then :; else
	result 'make install' fail "see $T/install.log"
	finish
fi
stamp '2 make install'
# the complete root of WEGA (macOS: with getty, GETTY, init, INIT, see host/tools/wegaroot.sh)
WR=`sh $HERE/wegaroot.sh` || { result 'reference' fail 'root of WEGA (wegaroot.sh)'; finish; }
# WEGA is not compared byte by byte any more (owner 2026-12-22, increment 210: ZEUS's headers and strings come in; WEGA 3.1
# byte-identical is the tag v3.1-wega): its install tree must hold what COVERAGE.md lists and the directories of WEGA, its
# programs are checked by their corpora (3.)
result 'install root' ok "`cd $I && find . -type f | wc -l | tr -d ' '` files installed ($I), not compared with WEGA"
# what must be there: every file host/COVERAGE.md has as exact or partial (a directory that failed in make install leaves
# its files out without an error of make); a file it does not list yet is no error (coverage.py takes it in after the run)
if python3 $HERE/covcheck.py $T/tree/WEGA/host/COVERAGE.md $I > $T/covcheck.txt; then
	result 'expected files' ok "`tail -1 $T/covcheck.txt | sed 's/^covcheck: //'`"
else
	result 'expected files' fail "`grep '^missing' $T/covcheck.txt | head -5 | tr '\n' ' '`(all: $T/covcheck.txt)"
fi
# the cases of the corpora that wait for a text of the terminal have an expectation (CORP-7)
if python3 $T/tree/WEGA/host/tools/casecheck.py > $T/casecheck.txt; then
	result 'terminal cases' ok "`tail -1 $T/casecheck.txt | sed 's/^casecheck: //'`"
else
	result 'terminal cases' fail "`grep '^no expect' $T/casecheck.txt | head -5 | tr '\n' ' '`(all: $T/casecheck.txt)"
fi
# the directories: the same names with the same modes (the guest's /tmp below tmp is not part of it)
(cd $WEGA && dirmodes -mindepth 1 -type d ! -path './tmp/*' | sort -k2) > $T/dirs.wega
(cd $I && dirmodes -mindepth 1 -type d | sort -k2) > $T/dirs.install
# a directory WEGA does not have must be one of ZEUS 3.21, with its mode (usr/acu, increment 210)
ZR=`sh $HERE/wegaroot.sh zeus` || ZR=
{ cat $T/dirs.wega; [ -n "$ZR" ] && (cd $ZR && dirmodes -mindepth 1 -type d ! -path './tmp/*' && dirmodes -mindepth 2 -type d \( -path './usr/games*' -o -path './usr/lib/learn*' \) | sed -e 's# usr/lib/learn# z/learn#' -e 's# usr/games# z/games#')
	# the packages of WEGA for /z (src/wega/pkg): the directories of ZEUS's learn and games; the network of 4.0
	for d in usr/include/bsd usr/include/bsd/arpa usr/include/bsd/net usr/include/bsd/netinet usr/include/bsd/sys usr/lib/net z/bin z/net; do
		echo "775 $d"
	done; } > $T/dirs.known
# the public directory of uucp has the name ZEUS's programs use, neither root has it (owner 2026-12-23)
{ grep -vxF -f $T/dirs.install $T/dirs.wega | sed 's/^/missing: /'; grep -vxF -f $T/dirs.known $T/dirs.install | sed 's/^/not in WEGA or ZEUS: /'; } |
	grep -vE '^missing: 777 [./]*usr/spool/uucp/uucppublic$|^not in WEGA or ZEUS: 777 [./]*usr/spool/uucppublic$' > $T/dirs.diff
if [ ! -s $T/dirs.diff ]; then
	result 'install directories' ok "`wc -l < $T/dirs.install` directories, names and modes as in WEGA, the new ones as in ZEUS"
else
	result 'install directories' fail "`head -6 $T/dirs.diff | tr '\n' ' '`"
fi
stamp '2 the install root of WEGA'

# ZEUS 3.21 (increments 207, 280): the ZEUS build (src/common and src/zeus, make install VARIANT=zeus) against the root of ZEUS, the
# files not yet byte-identical in host/OPEN_ZEUS (kept by hand). The objects of src/common are those of the build above; those
# whose source differs by system (#ifdef ZEUS) depend on vdef (src/vdef.sh) and are made again for ZEUS here.
IZ=$T/install.zeus
rm -rf $IZ
mkdir -p $IZ
if build make -C $B/src install VARIANT=zeus VDEF=-DZEUS PREFIX=$IZ MAKEARGS="$J" > $T/install.zeus.log 2>&1; then
	ZR=`sh $HERE/wegaroot.sh zeus` || ZR=
	if [ -z "$ZR" ]; then
		result 'ZEUS root' fail 'root of ZEUS (wegaroot.sh zeus)'
	elif if [ -n "$ZOPEN" ]; then cp $T/tree/WEGA/$ZOPEN $T/zeus.open; else : > $T/zeus.open; fi; python3 $HERE/zeuscmp.py $IZ $ZR $T/zeus.open > $T/zeuscmp.txt; then
		result 'ZEUS 3.21' ok "`tail -1 $T/zeuscmp.txt | sed 's/^zeuscmp: //'`"
	else
		result 'ZEUS 3.21' fail "`grep -v '^zeuscmp:' $T/zeuscmp.txt | head -4 | tr '\n' ' '`(all: $T/zeuscmp.txt)"
	fi
else
	result 'make install zeus' fail "see $T/install.zeus.log"
fi
stamp '2 cmp of the ZEUS build with ZEUS 3.21'


[ $BUILDONLY = 1 ] && finish
[ $FAIL = 0 ] || { echo 'corpora                      not run: 1 or 2 failed'; finish; }	# hours for a build that has to be made again anyway

# 3. the corpora; NAME LOG: one line per system and candidate ("NAME zeus [wega]: 288 of 288 inputs identical", [host] likewise; a [host]
# whose cases are all not for a native program, or run on ZEUS, has 0 of 0 and gets no line)
corpus() {
	sed -n 's/^\([^ ]*\) \([a-z]*\) \[\([a-z]*\)\]: \([0-9]*\) of \([0-9]*\) inputs identical.*/\1 \2 \3 \4 \5/p' $2 > $T/corpus_lines
	if [ ! -s $T/corpus_lines ]; then result "corpus $1" fail "see $2"; return; fi
	while read nm sy cand a b; do
		if [ "$cand" = host ] && [ "$b" -eq 0 ]; then continue; fi
		if [ "$a" = "$b" ] && [ "$b" -gt 0 ]; then result "corpus $nm $sy [$cand]" ok "$a of $b inputs identical"
		else result "corpus $nm $sy [$cand]" fail "see $2"; fi
	done < $T/corpus_lines
}
# the shipped build (make shipped in src/common/cmd): every command built from the same sources by the shipped cc (scc) and the
# libraries of src/common/lib built the same way (make shipinstall), with -DSHIPPED; a byte-identical binary cannot show anything in
# a corpus, this build tests the sources.
# The host programs (compare/NAME/corpus.py, CANDIDATES) are built beside them by the compiler of the host.
# A tree per system (increment 235): ZEUS (-DZEUS) and WEGA (-DWEGA), each built in a copy of its own and installed completely (make
# shipinstall: /etc, texts, headers and all). ship.SYSTEM.root is the root the candidates run in: the original root of the system with
# the installed tree over it (what is not made yet stays the original's).
: > $T/shipped.log
shiptree() {	# shiptree SYSTEM ORIGINAL-ROOT: log ship.SYSTEM.log, result line in ship.SYSTEM.res
	v=$1; F=`echo $v | tr a-z A-Z`; N=$T/ship.$v
	(
	copytree $N && rm -rf $N.inst && mkdir -p $N.inst && export EMU &&
	sh $HERE/selfbuild.sh shiproot $T $N.boot $N/WEGA -D$F &&	# the root its compiler reads: the libraries of this system, as make shipped makes them
	(PATH=$T/hbin:$N.boot.bin:$PATH WEGA_ROOT=$N.boot RUN=hrun; export PATH WEGA_ROOT RUN; cd $N/WEGA/src &&
	 make shipinstall VARIANT=$v VDEF=-D$F PREFIX=$N.inst MAKEARGS="$J") &&
	rm -rf $N.root && mkdir -p $N.root && (cd $2 && tar cf - --exclude='./dev/*' .) | (cd $N.root && tar xf -) &&	# (the devices: only root can make them, the emulator has its own)
	chmod -R u+rw $N.root && cp -a $N.inst/. $N.root &&
	python3 $N/WEGA/host/tools/keepmodes.py $2 $N.root &&
	python3 $N/WEGA/host/tools/keepmodes.py $ZEUS_ROOT $N.root	# WEGA too has the modes of ZEUS (owner 2026-12-23)
	) > $N.log 2>&1 && echo ok > $N.res || echo fail > $N.res
}
rm -f $T/ship.*.res
shiptree wega $WEGA & shiptree zeus $ZEUS_ROOT & wait
for v in zeus wega; do
	cat $T/ship.$v.log >> $T/shipped.log
	if [ "`cat $T/ship.$v.res`" = ok ]; then result "shipped tree $v" ok "`find $T/ship.$v.inst -type f | wc -l | tr -d ' '` files installed"
	else result "shipped tree $v" fail "see $T/ship.$v.log"
	fi
done
if [ "`cat $T/ship.zeus.res $T/ship.wega.res | tr -d '\n'`" != okok ]; then
	result corpora fail 'not run: without the trees of both systems they would compare the original with itself'
	finish
fi
SHIP_ZEUS=$T/ship.zeus.root; SHIP_WEGA=$T/ship.wega.root; export SHIP_ZEUS SHIP_WEGA
rm -rf $T/shipped; ln -s ship.wega $T/shipped	# the host programs, the runner
stamp '3 shipped trees (zeus, wega)'
# the option of the old cas for the PLZ order (-:a-H of ccv0/ccv0p, src/common/cmd/Makefile PLZ) has no place in the shipped build
if grep -q -e '-:a-H' -e ' -H ' $T/shipped.log; then result 'shipped build: no -H' fail "see $T/shipped.log"; fi
: > $T/hostbuild.log
for p in cpp ar binutils cc popt codgen gopt cparse cas ld pack plz yacc lex plzdriver chkout lint1; do
	make -C $T/shipped/WEGA/host $p >> $T/hostbuild.log 2>&1
	stamp "3 host build: $p"
done
# the own tests of the emulator (host/z8k-emu/tests: the signal model)
if TMPDIR=$T sh $T/shipped/WEGA/host/z8k-emu/tests/run.sh $EMU $WEGA $ZEUS_ROOT > $T/emutest.log 2>&1; then
	result "z8k-emu tests" ok "`grep -c '^ok' $T/emutest.log` hold"
else
	result "z8k-emu tests" fail "see $T/emutest.log"
fi
stamp '3 emulator tests'
# the corpora run side by side, each in a work directory of its own; every candidate of a program is tested against the
# same inputs (the original runs once). At most CHECK_CORPORA corpora run at a time (default: half the cores, each corpus has
# 2 jobs (4 with more than 8 cores), a corpus with JOBS in its corpus.py that many), in the order of compare/CORPORA (the slowest first): the next one starts when one is done.
CS=$T/shipped/WEGA/host/tools/corpus.sh
CORP=`grep -v '^#' $T/shipped/WEGA/compare/CORPORA`
touch $T/store.stamp	# the store: what the corpora of this run do not use is older than this (corpus_prune.py in finish)
NC=${CHECK_CORPORA:-`expr \( $NPROC + 1 \) / 2`}
# jobs of a corpus: 2 up to 8 cores, 4 above (CHECK_JOBS)
if [ $NPROC -le 8 ]; then CJ=2; else CJ=4; fi
CJ=${CHECK_JOBS:-$CJ}
echo "corpora start: load `loadavg`, $NC at a time" >> $T/timing.log
export CS T REPO STORE WEGA OLD CORPUS_OPTS CJ
echo $CORP | tr ' ' '\n' | xargs -P $NC -I{} sh -c 'CORPUS_DB=$STORE CORPUS_TMP=$T/corpus_{} CORPUS_OPTS="-k $CORPUS_OPTS" JOBS=$CJ WEGA_ROOT=$WEGA OLDROOT=$OLD sh $CS {} > $T/corpus_{}.log 2>&1'
stamp '3 all corpora (CHECK_CORPORA at a time)'
echo "corpora end: load `loadavg`" >> $T/timing.log
grep -h '^TIME ' $T/corpus_*.log | sed 's/^TIME //' | sort >> $T/timing_corpus.log
for n in $CORP; do
	corpus $n $T/corpus_$n.log
done
# the original tree (WEGA) must not be written by the build or by a corpus (a program that makes a name in a directory that the case's layer over
# the tree does not hold writes it into the tree: etc/utmp by getty, ...); its tmp is the guest's /tmp of older runs
W=`find $WEGA -newer $T/tree.stamp ! -path "$WEGA/tmp" ! -path "$WEGA/tmp/*" 2>/dev/null | head -5 | tr '\n' ' '`
if [ -n "$W" ]; then
	result 'tree not written' fail "files of $WEGA written by the corpora: $W"
else
	result 'tree not written' ok 'no file of the tree changed'
fi

finish
