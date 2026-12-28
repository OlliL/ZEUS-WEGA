#!/bin/sh
# checkall.sh -b: the build of both systems; CHECK_FULL='REASON' checkall.sh: the build, then all corpora on that very build.
# Which one when: host/HOWTO_reconstruct.md, chapters 8 (CHECK) and 13 (V33). Without -b and without a reason nothing runs (exit status 2).
#
# Works on copies of the files known to git (also changed and new ones, not the built ones) below CHECK_TMP, so that it proves the repository alone is
# enough and leaves the working tree alone. Each system is built once, nothing is compared with an original:
#   1. the C99 tools of host/ (selfbuild.sh tools, as make release), then for wega and zeus, side by side, in a tree of its own: the root of the build
#      (selfbuild.sh boot: headers, make lib), make cmds, make uts, make install into an empty root: tree/WEGA -> install, tree.zeus/WEGA -> install.zeus;
#   2. what is installed: every file and directory of host/release/expected-SYSTEM321.csv and no other (mkexpected.py names: only the names);
#      the layouts of the kernel's structures (mklayout.py), the cases of the corpora (casecheck.py), the roots the corpora run in (mkroot.py: root.wega, root.zeus);
#   3. the own tests of the emulator, then the corpora of compare/CORPORA (host/recon/corpusref.py, side by side): the programs of the build of 1 against the recorded
#      results compare/NAME/expected.txt, and the host programs of 1 against the native ones. No original is read (V33-3), nothing kept from an earlier run.
# When 1 or 2 fails the run ends there, without 3.
# -b: only 1 and 2. Prints one line per check, the logs stay in CHECK_TMP; exit status 0 when all pass.
# A program joins by its install target (src/common/cmd/Makefile).
#
# Variants (increment 105): CHECK_PATCH=FILE checks the files git knows plus that patch (git diff of the repository, applied
# with patch -p1), CHECK_PATCH=REF the tree of a git commit (e.g. from "git stash create": the working tree with its changes,
# without new files). The tree is copied once at the start (snapshot) and every part uses that copy; the working tree is not
# read again, so it may change while the run goes on. CHECK_NAME=NAME runs in /tmp/wega_check.NAME; runs with different names
# can run at the same time (each has its own copies, guest /tmp (Z8K_TMPDIR) and logs). A second run in a directory that a living run uses stops with exit status 2.
#
# Environment: CHECK_TMP (default /tmp/wega_check, or /tmp/wega_check.NAME, a local disk), CHECK_NAME, CHECK_PATCH, MAKEJOBS (of each system; default -j<half the
# cores>), CHECK_CORPORA (how many corpora run at a time, default half the cores), CHECK_JOBS (jobs of each corpus: 2 up to 8 cores, else 4), CHECK_KEEP=1 (keep
# CHECK_TMP after a run that passed; it is removed then, and kept after a failure or with -b).

HERE=`cd \`dirname $0\` && pwd`
REPO=`cd $HERE/../.. && pwd`
. $REPO/host/tools/paths.sh
# the full run is the exception (owner 2026-12-24): it needs its reason
if [ "$1" != -b ] && [ -z "$CHECK_FULL" ]; then
	echo "checkall: nothing run. checkall.sh -b, or CHECK_FULL='REASON' checkall.sh for all corpora: host/HOWTO_reconstruct.md, chapter 8 (CHECK)" >&2
	exit 2
fi
# the umask of the owner's shell: z8k-emu tests/openflags.out expects a created file with mode 664
umask 002
# hosts without GNU timeout (macOS): a stand-in
. $REPO/host/tools/hostenv.sh
# macOS: without CHECK_TMP the work directory is a scratch volume of the run (host/tools/macvol.sh: case-sensitive), detached and deleted after a run that passed
if [ "`uname -s`" = Darwin ] && [ -z "$CHECK_TMP" ]; then
	sh $HERE/macvol.sh > /dev/null || { echo "checkall: cannot prepare the work volume" >&2; exit 2; }
	SCRATCH=${CHECK_NAME:-default}	# (rm -rf of the directory takes 10 minutes)
	SVOL=`sh $HERE/macvol.sh scratch $SCRATCH` || { echo "checkall: cannot prepare the scratch volume" >&2; exit 2; }
	CHECK_TMP=$SVOL/c	# short: the guest cc breaks on long paths (local ascii table overflow)
fi
if [ -n "$CHECK_TMP" ]; then T=$CHECK_TMP
elif [ -n "$CHECK_NAME" ]; then T=$WORK/wega_check.$CHECK_NAME
else T=$WORK/wega_check; fi
PATCH=$CHECK_PATCH
case "$PATCH" in ''|/*) ;; *) [ -f "$PATCH" ] && PATCH=`pwd`/$PATCH ;; esac
EMU=$REPO/host/z8k-emu/z8k-emu
FAIL=0
BUILDONLY=0
[ "$1" = -b ] && BUILDONLY=1
# the parallel make: MAKEARGS reaches the directories that can build in parallel (src/Makefile), the two systems run side by side; MAKEJOBS=-j1 for a serial run
NPROC=`nproc 2>/dev/null || sysctl -n hw.ncpu`
# load average: /proc/loadavg on Linux, uptime elsewhere (macOS)
loadavg() { if [ -r /proc/loadavg ]; then cut -d' ' -f1-3 /proc/loadavg; else LC_ALL=C uptime | sed 's/.*load averages*: *//'; fi; }
MAKEJOBS=${MAKEJOBS:--j`expr \( $NPROC + 1 \) / 2`}
export MAKEJOBS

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
		(cd $REPO && git archive "$PATCH" -- src host compare) | (cd $T/snap/WEGA && tar xf -) || return 1
	else
		(cd $REPO && git ls-files -co --exclude-standard -- src host compare | tar cf - -T - 2>/dev/null) | (cd $T/snap/WEGA && tar xf -)
		if [ -n "$PATCH" ]; then
			patch -p1 -s -d $T/snap --batch < "$PATCH" > $T/patch.log 2>&1 || return 1
		fi
	fi
	# the list of the files of the snapshot: the corpora take their sources from it (host/recon/corpusc.py, tree_files), not
	# from what the builds add (cpy.c of cpp.y, ...)
	(cd $T/snap/WEGA && find src host compare -type f | sort) > $T/snap/WEGA/.files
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
		echo "the slowest corpora (seconds; all: $T/timing_corpus.log):"
		head -20 $T/timing_corpus.log
	fi
	if [ -s $T/tmplog.log ]; then
		# temporary files of parallel guest processes (host/tools/tmpclash.py): the first clashes and the totals
		python3 $REPO/host/tools/tmpclash.py $T/tmplog.log > $T/tmpclash.txt 2>&1
		echo
		grep -m 5 '^clash\|^same' $T/tmpclash.txt
		tail -1 $T/tmpclash.txt
	fi
	rm -f $LOCK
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
echo "machine: $NPROC cores, load `loadavg`, MAKEARGS=$MAKEJOBS" >> $T/timing.log

# 1. everything from the sources
if snapshot; then :; else
	result 'snapshot' fail "the variant $PATCH does not apply, see $T/patch.log"
	finish
fi
# the emulator, copied once too: a rebuild in the working tree during the run does not reach it
cp $EMU $T/z8k-emu && EMU=$T/z8k-emu
rm -rf $T/hbin $T/boot.wega $T/boot.zeus
copytree $T/tree
copytree $T/tree.zeus
stamp '1 copy of the files of git (two trees)'
SB=$HERE/selfbuild.sh
if sh $SB tools $T $T/tree/WEGA $EMU > $T/tools.log 2>&1; then :; else
	result 'tools' fail "the C99 tools, see $T/tools.log"
	finish
fi
result 'tools' ok 'the C99 tools of host/'
stamp '1 selfbuild.sh tools'
# buildsys SYSTEM TREE INSTALL: the whole system, once; the first part that fails is named in build.SYSTEM.res; the times in time.SYSTEM
buildsys() {
	: > $T/make.$1.log; : > $T/time.$1; rm -f $T/build.$1.res
	rm -rf $3; mkdir $3	# empty: every install rule makes its directories (mkdirs.sh)
	for g in boot cmds uts install; do
		a=`date +%s`
		case $g in
		boot)	sh $SB boot $T $1 $2 ;;
		install) sh $SB make $T $1 $2 install PREFIX=$3 ;;
		*)	sh $SB make $T $1 $2 $g ;;
		esac >> $T/make.$1.log 2>&1 || { echo $g > $T/build.$1.res; return; }
		echo "`date +%s` $a" | awk -v l="1 $1: $g" '{ printf "%8d %8s  %s\n", $1 - $2, "", l }' >> $T/time.$1
	done
	echo ok > $T/build.$1.res
}
I=$T/install
IZ=$T/install.zeus
buildsys wega $T/tree/WEGA $I & buildsys zeus $T/tree.zeus/WEGA $IZ & wait
cat $T/time.wega $T/time.zeus >> $T/timing.log
stamp '1 both systems'
for v in wega zeus; do
	g=`cat $T/build.$v.res`
	if [ "$g" = ok ]; then result "build $v" ok 'boot cmds uts install'; else result "build $v" fail "make $g, see $T/make.$v.log"; fi
done
[ $FAIL = 0 ] || finish

# 2. what is installed: the names of the lists of the release
for v in wega zeus; do
	if [ $v = wega ]; then d=$I; o=; else d=$IZ; o=--zeus; fi
	if python3 $T/tree/WEGA/host/release/mkexpected.py $o names $d > $T/names.$v.txt; then
		result "installed files $v" ok "`tail -1 $T/names.$v.txt`"
	else
		result "installed files $v" fail "`grep -v '^names:' $T/names.$v.txt | head -5 | tr '\n' ' '`(all: $T/names.$v.txt)"
	fi
done
# the memory of the machine and the user block of z8k-emu have the layout of the kernel built (V33-3)
if EMU=$EMU python3 $T/tree/WEGA/host/tools/mklayout.py check $I $IZ > $T/layout.txt 2>&1; then
	result 'kernel layouts' ok "`tail -1 $T/layout.txt | sed 's/^mklayout: //'`"
else
	result 'kernel layouts' fail "`head -3 $T/layout.txt | tr '\n' ' '`(all: $T/layout.txt)"
fi
# the cases of the corpora that wait for a text of the terminal have an expectation (CORP-7)
if python3 $T/tree/WEGA/host/tools/casecheck.py > $T/casecheck.txt; then
	result 'terminal cases' ok "`tail -1 $T/casecheck.txt | sed 's/^casecheck: //'`"
else
	result 'terminal cases' fail "`grep '^no expect' $T/casecheck.txt | head -5 | tr '\n' ' '`(all: $T/casecheck.txt)"
fi
# the roots of the corpora: the installed trees with the modes of the release lists (corpus.sh takes them as SHIP_WEGA, SHIP_ZEUS)
SHIP_WEGA=$T/root.wega; SHIP_ZEUS=$T/root.zeus; export SHIP_WEGA SHIP_ZEUS
rm -rf $SHIP_WEGA $SHIP_ZEUS
if python3 $T/tree/WEGA/host/tools/mkroot.py $I wega $SHIP_WEGA > $T/mkroot.log 2>&1 && python3 $T/tree/WEGA/host/tools/mkroot.py $IZ zeus $SHIP_ZEUS >> $T/mkroot.log 2>&1; then
	result 'roots of the corpora' ok 'root.wega, root.zeus'
else
	result 'roots of the corpora' fail "see $T/mkroot.log"
fi
touch $T/root.stamp	# nothing may write into the roots after this (see the end of the corpora)
stamp '2 the installed files'

[ $BUILDONLY = 1 ] && finish
[ $FAIL = 0 ] || { echo 'corpora                      not run: 1 or 2 failed'; finish; }	# hours for a build that has to be made again anyway

# 3. the emulator's own tests and the corpora, in the roots of 2
# the own tests of the emulator (host/z8k-emu/tests: the signal model)
if TMPDIR=$T sh $T/tree/WEGA/host/z8k-emu/tests/run.sh $EMU $SHIP_WEGA $SHIP_ZEUS > $T/emutest.log 2>&1; then
	result "z8k-emu tests" ok "`grep -c '^ok' $T/emutest.log` hold"
else
	result "z8k-emu tests" fail "see $T/emutest.log"
fi
stamp '3 emulator tests'
# the corpora run side by side, each in a work directory of its own: the programs of the build in the root of their system, against compare/NAME/expected.txt; the host
# program of 1 against the native one. At most CHECK_CORPORA at a time (default: half the cores), each with CHECK_JOBS jobs (2 up to 8 cores, 4 above; a corpus with JOBS in
# its corpus.py that many), in the order of compare/CORPORA (the slowest first): the next one starts when one is done.
CORP=`grep -v '^#' $T/tree/WEGA/compare/CORPORA`
NC=${CHECK_CORPORA:-`expr \( $NPROC + 1 \) / 2`}
if [ $NPROC -le 8 ]; then CJ=2; else CJ=4; fi
CJ=${CHECK_JOBS:-$CJ}
echo "corpora start: load `loadavg`, $NC at a time" >> $T/timing.log
export T CJ
echo $CORP | tr ' ' '\n' | xargs -P $NC -I{} sh -c 'CORPUS_TMP=$T/corpus_{} JOBS=$CJ python3 $T/tree/WEGA/host/recon/corpusref.py check {} > $T/corpus_{}.log 2>&1; echo "exit $?" >> $T/corpus_{}.log'
stamp '3 all corpora (CHECK_CORPORA at a time)'
echo "corpora end: load `loadavg`" >> $T/timing.log
for n in $CORP; do
	l=$T/corpus_$n.log
	r=`sed -n "s/^$n: \([0-9]* of [0-9]* as recorded.*\)/\1/p" $l`
	if [ "`tail -1 $l`" = 'exit 0' ] && [ -n "$r" ]; then result "corpus $n" ok "$r"; else result "corpus $n" fail "$r, see $l"; fi
	echo "$r" | sed "s/.*, \([0-9]*\) s\$/\1 $n/" >> $T/timing_corpus.log
done
sort -rn -o $T/timing_corpus.log $T/timing_corpus.log
# the roots must not be written by a corpus: what a case makes belongs into the layer over the tree (corpusrun.py, ROOT_WRITES)
W=`find $SHIP_WEGA $SHIP_ZEUS -newer $T/root.stamp 2>/dev/null | head -5 | tr '\n' ' '`
if [ -n "$W" ]; then
	result 'roots not written' fail "written by the corpora: $W"
else
	result 'roots not written' ok 'no file of the roots changed'
fi

finish
