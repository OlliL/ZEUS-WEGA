#!/bin/sh
# corpus.sh [-s zeus|wega] [-f CASE] [-v] [-n] [PROG ...]: the corpus of each program (compare/PROG/corpus.py) with the programs of 3.3 against the
# recorded results compare/PROG/expected.txt; the host program of the compiler chain against the native one (-n: not). Without PROG: all of
# compare/CORPORA, CORPORA at a time (default half the cores, each with JOBS jobs, default 2).
# corpus.sh record [-s SYSTEM] [-f CASE] PROG ...: writes expected.txt, only for a change that is meant (HOWTO_reconstruct.md, CORP-4).
# The work is done by host/recon/corpusref.py, whose head describes the file, the options and the environment. The roots the programs run in are
# SHIP_ZEUS and SHIP_WEGA, default tmp/root.zeus and tmp/root.wega: links to root.SYSTEM of a checkall -b, or made by host/tools/mkroot.py. A changed
# program goes there by its install target (make install PREFIX=ROOT).
# Exit status 1 when a result differs.
HERE=`cd \`dirname $0\` && pwd`
REPO=`cd $HERE/../.. && pwd`
MODE=check
[ "$1" = record ] && { MODE=record; shift; }
OPTS=
while :; do
	case "$1" in
	-s|-f) OPTS="$OPTS $1 $2"; shift 2;;
	-v|-n) OPTS="$OPTS $1"; shift;;
	*) break;;
	esac
done
[ $# = 0 ] && [ $MODE = record ] && { echo "corpus.sh: record needs the names" >&2; exit 2; }
[ $# = 0 ] && set -- `grep -v '^#' $REPO/compare/CORPORA`
[ $# = 1 ] || JOBS=${JOBS:-2}
[ -z "$JOBS" ] || export JOBS
NPROC=`nproc 2>/dev/null || sysctl -n hw.ncpu`
printf '%s\n' "$@" | xargs -P ${CORPORA:-`expr \( $NPROC + 1 \) / 2`} -I{} python3 $REPO/host/recon/corpusref.py $MODE $OPTS {} || exit 1
