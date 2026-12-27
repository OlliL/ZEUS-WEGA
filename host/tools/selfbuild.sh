#!/bin/sh
# selfbuild.sh: the build of src with nothing but the sources of the repository (increments 180, 265, 300), for checkall.sh and release.sh. The tools of
# the system are the C99 tools of host/ (hbin.sh); under the emulator runs only what a Makefile starts itself and the host has no port of.
# No file of an original root (tmp/) is read.
#
#   selfbuild.sh tools DIR TREE EMU          TREE: a copy of src and host in which nothing is built yet (host/PLZ is added when it is empty). Makes the tools in
#                                            TREE/host and DIR/hbin: the tools under the names of the system
#   selfbuild.sh boot DIR SYS TREE           SYS: wega or zeus. DIR/boot.SYS, the root the tools read while SYS is built: the headers and libraries of TREE/src, made
#                                            there (make lib), and the few programs and tables a build starts or reads (cat: adventure; yaccpar; the tables
#                                            of nroff and troff: the macros they pack)
#   selfbuild.sh run DIR SYS COMMAND [ARG ...]   COMMAND with the environment of the build (PATH, RUN, WEGA_ROOT)
#   selfbuild.sh make DIR SYS TREE [ARG ...]     make in TREE/src for SYS with that environment
# Then: make cmds uts, make install PREFIX=... . A TREE serves one system.
# Environment: MAKEJOBS (default -jNPROC). Output: the output of the makes.
HERE=`cd "\`dirname "$0"\`" && pwd`
REPO=`cd $HERE/../.. && pwd`
NPROC=`nproc 2>/dev/null || sysctl -n hw.ncpu`
J=${MAKEJOBS:--j$NPROC}
usage() { sed -n 2,17p "$0" >&2; exit 2; }
[ $# -ge 4 ] || usage
what=$1
B=`mkdir -p "$2" && cd "$2" && pwd -P` || exit 1
# nothing of the originals: whoever calls may have them in the environment
unset WEGA ZEUS_ROOT ZEUS321_ROOT OLDROOT Z8K_OVERLAY

if [ $what = tools ]; then
	T=`cd "$3" && pwd -P` || exit 1
	rm -rf $B/hbin
	# the submodule PLZ: the commit the repository pins, not its working tree
	if [ ! -f $T/host/PLZ/Makefile ]; then
		c=`cd $REPO && git ls-tree HEAD host/PLZ | awk '{print $3}'`
		mkdir -p $T/host/PLZ && (cd $REPO/host/PLZ && git archive --format=tar $c) | (cd $T/host/PLZ && tar xf -)
		[ -f $T/host/PLZ/Makefile ] || { echo "selfbuild: host/PLZ: no files of $c (git submodule update host/PLZ)" >&2; exit 1; }
	fi
	make $J -C $T/host plz && make $J -C $T/host all || { echo "selfbuild: the host tools" >&2; exit 1; }
	sh $T/host/release/hbin.sh $B/hbin "$4"
	exit
fi

sys=$3
case $sys in
wega)	V='VARIANT=wega VDEF=-DWEGA' ;;
zeus)	V='VARIANT=zeus VDEF=-DZEUS' ;;
*)	usage ;;
esac
WEGA_ROOT=$B/boot.$sys
RUN=hrun	# hbin.sh: cpp, lint1, cp and the generators of the host, the rest by wrun
PATH=$B/hbin:$PATH
export WEGA_ROOT RUN PATH
case $what in
run)
	shift 3
	exec "$@" ;;

make)
	t=`cd "$4" && pwd -P` || exit 1
	shift 4
	cd $t/src && exec make $V MAKEARGS="$J" "$@" ;;

boot)
	t=`cd "$4" && pwd -P` || exit 1
	rm -rf $WEGA_ROOT
	mkdir -p $WEGA_ROOT/usr/lib $WEGA_ROOT/bin $WEGA_ROOT/tmp $WEGA_ROOT/usr/tmp || exit 1
	C=$t/src/common
	(cd $C/head && make install PREFIX=$WEGA_ROOT) && (cd $t/src/$sys/head && make install PREFIX=$WEGA_ROOT) &&
	(cd $t/src && make $V MAKEARGS="$J" lib && make $V MAKEARGS="$J" libinstall PREFIX=$WEGA_ROOT) &&
	cp $C/cmd/yacc/yaccpar $WEGA_ROOT/usr/lib/yaccpar &&
	(cd $C/cmd && make -f Make.bin.1 cat $V && cp cat $WEGA_ROOT/bin) &&
	(cd $C/cmd/text/roff.d && make suftab $V && cp suftab $WEGA_ROOT/usr/lib/suftab) &&
	(cd $C/cmd/text/roff.d/terms.d && make install PREFIX=$WEGA_ROOT $V) &&
	(cd $C/cmd/text/roff.d/fonts.d && make install PREFIX=$WEGA_ROOT $V) ||
		{ echo "selfbuild: the root of the build ($WEGA_ROOT)" >&2; exit 1; } ;;

*)	usage ;;
esac
